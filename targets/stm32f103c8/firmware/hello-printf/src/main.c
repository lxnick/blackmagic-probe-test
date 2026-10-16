/*
 * BlackPillFlash test image for STM32F103C8 (Blue Pill).
 *
 * Runs from HSI 8 MHz so it does not depend on the board crystal.
 * Console: USART1 PA9 (TX) / PA10 (RX), 115200 8N1. LED: PC13 (active low).
 * Bump FW_TAG whenever a new build must be distinguishable from the image
 * already on the target. bpf_tick_count lets SWD confirm the image runs.
 */
#include <stdint.h>
#include <stdio.h>

#define FW_TAG "BPF-STM32F103C8-HELLO-0001"

#define REG(addr) (*(volatile uint32_t *)(addr))

#define RCC_APB2ENR REG(0x40021018)
#define GPIOA_CRH   REG(0x40010804)
#define GPIOC_CRH   REG(0x40011004)
#define GPIOC_ODR   REG(0x4001100C)
#define USART1_SR   REG(0x40013800)
#define USART1_DR   REG(0x40013804)
#define USART1_BRR  REG(0x40013808)
#define USART1_CR1  REG(0x4001380C)
#define SYST_CSR    REG(0xE000E010)
#define SYST_RVR    REG(0xE000E014)
#define SYST_CVR    REG(0xE000E018)

#define HCLK_HZ 8000000u

volatile uint32_t bpf_tick_count;
static volatile uint32_t ms_ticks;

void SysTick_Handler(void)
{
	ms_ticks++;
}

static void uart_putc(char c)
{
	while (!(USART1_SR & (1u << 7))) { /* TXE */
	}
	USART1_DR = (uint8_t)c;
}

int _write(int fd, const char *buf, int len)
{
	(void)fd;
	for (int i = 0; i < len; i++) {
		if (buf[i] == '\n') {
			uart_putc('\r');
		}
		uart_putc(buf[i]);
	}
	return len;
}

static void hw_init(void)
{
	/* IOPA, IOPC, USART1 clocks. */
	RCC_APB2ENR |= (1u << 2) | (1u << 4) | (1u << 14);

	/* PA9: AF push-pull 2 MHz (0xA); PA10: input with pull-up/down (0x8). */
	GPIOA_CRH = (GPIOA_CRH & ~0xFF0u) | (0xAu << 4) | (0x8u << 8);
	REG(0x4001080C) |= (1u << 10); /* GPIOA_ODR: pull-up on PA10 */

	/* PC13: general-purpose push-pull 2 MHz, LED off (high). */
	GPIOC_CRH = (GPIOC_CRH & ~(0xFu << 20)) | (0x2u << 20);
	GPIOC_ODR |= (1u << 13);

	USART1_BRR = (HCLK_HZ + 115200u / 2) / 115200u;
	USART1_CR1 = (1u << 13) | (1u << 3) | (1u << 2); /* UE, TE, RE */

	SYST_RVR = HCLK_HZ / 1000u - 1u;
	SYST_CVR = 0;
	SYST_CSR = 7; /* processor clock, interrupt, enable */
}

int main(void)
{
	uint32_t next = 0;

	hw_init();
	setvbuf(stdout, NULL, _IONBF, 0);
	printf("\n%s built %s %s\n", FW_TAG, __DATE__, __TIME__);

	for (;;) {
		if ((int32_t)(ms_ticks - next) >= 0) {
			next += 1000u;
			GPIOC_ODR ^= (1u << 13);
			printf("%s tick %lu\n", FW_TAG, (unsigned long)bpf_tick_count++);
		}
		__asm volatile("wfi");
	}
}
