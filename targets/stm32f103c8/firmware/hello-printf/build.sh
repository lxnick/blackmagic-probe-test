#!/bin/sh
# Build hello-printf for STM32F103C8 with the Arm GNU Toolchain on PATH.
set -e
cd "$(dirname "$0")"
mkdir -p build
arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -O2 -g3 -Wall -Wextra \
	-ffunction-sections -fdata-sections \
	--specs=nano.specs --specs=nosys.specs \
	-T stm32f103c8.ld -Wl,--gc-sections -Wl,-Map=build/hello-printf.map \
	src/startup.c src/main.c -o build/hello-printf.elf
arm-none-eabi-size build/hello-printf.elf
