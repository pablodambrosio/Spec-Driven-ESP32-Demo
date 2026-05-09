# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD waveshare_rp2350_zero CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(pwm-driver C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(pwm-driver
        src/main.c
        src/display.c
        src/encoder.c)

set(U8G2_CSRC_DIR ${CMAKE_CURRENT_LIST_DIR}/lib/u8g2/csrc)

target_sources(pwm-driver PRIVATE
        ${U8G2_CSRC_DIR}/u8g2_bitmap.c
        ${U8G2_CSRC_DIR}/u8g2_box.c
        ${U8G2_CSRC_DIR}/u8g2_buffer.c
        ${U8G2_CSRC_DIR}/u8g2_cleardisplay.c
        ${U8G2_CSRC_DIR}/u8g2_d_memory.c
        ${U8G2_CSRC_DIR}/u8g2_d_setup.c
        ${U8G2_CSRC_DIR}/u8g2_font.c
        ${U8G2_CSRC_DIR}/u8g2_fonts.c
        ${U8G2_CSRC_DIR}/u8g2_hvline.c
        ${U8G2_CSRC_DIR}/u8g2_intersection.c
        ${U8G2_CSRC_DIR}/u8g2_kerning.c
        ${U8G2_CSRC_DIR}/u8g2_ll_hvline.c
        ${U8G2_CSRC_DIR}/u8g2_setup.c
        ${U8G2_CSRC_DIR}/u8x8_8x8.c
        ${U8G2_CSRC_DIR}/u8x8_byte.c
        ${U8G2_CSRC_DIR}/u8x8_cad.c
        ${U8G2_CSRC_DIR}/u8x8_d_ssd1306_128x64_noname.c
        ${U8G2_CSRC_DIR}/u8x8_debounce.c
        ${U8G2_CSRC_DIR}/u8x8_display.c
        ${U8G2_CSRC_DIR}/u8x8_fonts.c
        ${U8G2_CSRC_DIR}/u8x8_gpio.c
        ${U8G2_CSRC_DIR}/u8x8_setup.c
        ${U8G2_CSRC_DIR}/u8x8_string.c
        ${U8G2_CSRC_DIR}/u8x8_u16toa.c
        ${U8G2_CSRC_DIR}/u8x8_u8toa.c)

pico_set_program_name(pwm-driver "pwm-driver")
pico_set_program_version(pwm-driver "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(pwm-driver 0)
pico_enable_stdio_usb(pwm-driver 1)

# Add the standard library to the build
target_link_libraries(pwm-driver
        pico_stdlib
        pico_multicore
        pico_stdio_usb
        hardware_i2c)

# Add the standard include files to the build
target_include_directories(pwm-driver PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${U8G2_CSRC_DIR}
)

pico_add_extra_outputs(pwm-driver)

