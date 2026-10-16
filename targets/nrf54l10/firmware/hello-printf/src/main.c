/*
 * BlackPillFlash test image for nRF54L10.
 *
 * Bump FW_TAG whenever a new build must be distinguishable from the image
 * already on the target; the string is also searchable in a read-back dump.
 * bpf_tick_count lets SWD confirm the image is running without a UART.
 */
#include <stdio.h>
#include <zephyr/kernel.h>

#define FW_TAG "BPF-NRF54L10-HELLO-0003"

volatile uint32_t bpf_tick_count;

int main(void)
{
	printf("\n%s built %s %s\n", FW_TAG, __DATE__, __TIME__);

	while (1) {
		printf("%s tick %u\n", FW_TAG, bpf_tick_count++);
		k_sleep(K_SECONDS(1));
	}

	return 0;
}
