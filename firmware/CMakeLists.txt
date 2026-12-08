cmake_minimum_required(VERSION 3.19)

include(pico_sdk_import.cmake)

project(PICO-Diginterface C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)

pico_sdk_init()

add_executable(PICO-Diginterface
    main.c
    usb_descriptors.c
    audio_pdm_output.c
    adc_input.c
    ptt.c
)

pico_generate_pio_header(PICO-Diginterface ${CMAKE_CURRENT_LIST_DIR}/pdm_output.pio)

target_include_directories(PICO-Diginterface PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(PICO-Diginterface
    pico_stdlib
    hardware_adc
    hardware_dma
    hardware_pio
    tinyusb_device
    tinyusb_board
)

# Patch the TinyUSB RP2040 driver bundled with the Pico SDK (TinyUSB 0.18.0).
#
# The critical fix is the DPRAM allocator. The SDK's allocator only bumps a
# pointer forward and never frees per endpoint, so every UAC2 alt-setting cycle
# (host starting/stopping audio) leaks DPRAM until the allocator's hard_assert
# trips and the ISO endpoints hang on SET_INTERFACE. The replacement uses a
# 64-block bitmap with per-endpoint free. It also brings in the newer
# state-machine transfer engine from upstream master (PR tinyusb#1802).
#
# Do not delete this patch: without it the UAC2 mic/speaker streams fail as
# soon as audio is started/stopped a few times. Revisit only once a released
# TinyUSB (> 0.18.0) contains the fix; then prefer an external TinyUSB with
# PICO_TINYUSB_PATH over copying files into the SDK.
# See: https://github.com/hathach/tinyusb/issues/3213
set(TINYUSB_PORT_DIR "${PICO_SDK_PATH}/lib/tinyusb/src/portable/raspberrypi/rp2040")

set(TINYUSB_DCD_FILE "${TINYUSB_PORT_DIR}/dcd_rp2040.c")
if(EXISTS "${TINYUSB_DCD_FILE}")
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/patches/dcd_rp2040.c"
    "${TINYUSB_DCD_FILE}"
    COPYONLY
  )
  message(STATUS "Patched tinyusb dcd_rp2040.c with master transfer engine + bitmap allocator")
endif()

set(TINYUSB_USB_C_FILE "${TINYUSB_PORT_DIR}/rp2040_usb.c")
if(EXISTS "${TINYUSB_USB_C_FILE}")
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/patches/rp2040_usb.c"
    "${TINYUSB_USB_C_FILE}"
    COPYONLY
  )
  message(STATUS "Patched tinyusb rp2040_usb.c with master transfer engine")
endif()

set(TINYUSB_USB_H_FILE "${TINYUSB_PORT_DIR}/rp2040_usb.h")
if(EXISTS "${TINYUSB_USB_H_FILE}")
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/patches/rp2040_usb.h"
    "${TINYUSB_USB_H_FILE}"
    COPYONLY
  )
  message(STATUS "Patched tinyusb rp2040_usb.h with master struct + transfer_type field")
endif()

pico_add_extra_outputs(PICO-Diginterface)
