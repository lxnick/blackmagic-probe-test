# Source this file from Git Bash to enter the NCS v3.3.4 toolchain environment.
# Mirrors C:\ncs\toolchains\936afb6332\environment.json (same block as
# BLE-6axis-Imu/firmware/nrf54l15/README.md).
TC="/c/ncs/toolchains/936afb6332"
export PATH="$TC:$TC/mingw64/bin:$TC/bin:$TC/opt/bin:$TC/opt/bin/Scripts:$TC/opt/nanopb/generator-bin:$TC/nrfutil/bin:$TC/opt/zephyr-sdk/arm-zephyr-eabi/bin:$TC/opt/zephyr-sdk/riscv64-zephyr-elf/bin:$PATH"
export PYTHONPATH="$TC/opt/bin:$TC/opt/bin/Lib:$TC/opt/bin/Lib/site-packages"
export NRFUTIL_HOME="$TC/nrfutil/home"
export ZEPHYR_TOOLCHAIN_VARIANT="zephyr"
export ZEPHYR_SDK_INSTALL_DIR="$TC/opt/zephyr-sdk"
export ZEPHYR_BASE="/c/ncs/v3.3.4/zephyr"
