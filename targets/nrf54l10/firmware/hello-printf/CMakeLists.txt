cmake_minimum_required(VERSION 3.20.0)

# Console pins of the test board differ from the nRF54L15 DK defaults.
list(APPEND EXTRA_DTC_OVERLAY_FILE ${CMAKE_CURRENT_LIST_DIR}/board-uart.overlay)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_printf)

target_sources(app PRIVATE src/main.c)
