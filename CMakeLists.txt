cmake_minimum_required(VERSION 3.0)

# toolchain
set(CMAKE_TOOLCHAIN_FILE "cmake/arm-none-eabi.cmake")

# project name
project(STM32U385 C ASM)

# select linker script
set(LINKER_SCRIPT "lnk/STM32U385.ld")

# define CPU OPTIONS
set(CPU_OPTIONS -mthumb -mcpu=cortex-m33)

# optimizations (-O0 -O1 -O2 -O3 -Os -Ofast -Og -flto)
set(CMAKE_C_FLAGS_DEBUG "-O0 -g -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-Ofast -flto")
set(CMAKE_C_FLAGS_MINSIZEREL "-Os -flto")

add_compile_options(
        ${CPU_OPTIONS}
        $<$<COMPILE_LANGUAGE:C>:-std=c11>
        -fstrict-volatile-bitfields
        -ffunction-sections

        -Wno-incompatible-pointer-types
#        -Werror
#        -Wall
#        -Wextra
#        -Wcast-align
#        -Wconversion
#        -Wsign-conversion
#        -Wshadow
#        -Wlogical-op
#        -Wsuggest-final-types
#        -Wsuggest-final-methods
#        -pedantic
)

include_directories(
        "inc/"
        "test/"
        "lib/"
)

link_directories(
        ${CMAKE_SOURCE_DIR}
)

# list of modules to build the HAL
add_executable(${PROJECT_NAME}
        ${CMAKE_SOURCE_DIR}/src/vector.S
        ${CMAKE_SOURCE_DIR}/src/startup.S
        ${CMAKE_SOURCE_DIR}/src/syscalls.S
        ${CMAKE_SOURCE_DIR}/src/sys.S
        ${CMAKE_SOURCE_DIR}/src/base.S
        ${CMAKE_SOURCE_DIR}/src/NVIC.S
        ${CMAKE_SOURCE_DIR}/src/GPIO.S

        ${CMAKE_SOURCE_DIR}/src/sys.c
        ${CMAKE_SOURCE_DIR}/src/EXTI.c
        ${CMAKE_SOURCE_DIR}/src/TIM.c
        ${CMAKE_SOURCE_DIR}/src/base.c
        ${CMAKE_SOURCE_DIR}/src/usart.c
)

# ---------------------------------------------------------------------------
# Zig application
# ---------------------------------------------------------------------------
set(ZIG_SOURCE
    ${CMAKE_SOURCE_DIR}/app/src/main.zig
)

set(ZIG_OBJECT
    ${CMAKE_CURRENT_BINARY_DIR}/app_main.o
)

# mcu library link for zig application
set(MCU_H   ${CMAKE_SOURCE_DIR}/app/build_tools/mcu.h)
set(MCU_ZIG ${CMAKE_CURRENT_BINARY_DIR}/mcu.zig)

file(GLOB MCU_HEADERS ${CMAKE_SOURCE_DIR}/inc/*.h)

add_custom_command(
    OUTPUT ${MCU_ZIG}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}
    COMMAND zig translate-c
            ${MCU_H}
            -target thumb-freestanding-eabi
            -mcpu cortex_m33
            -I${CMAKE_SOURCE_DIR}/inc
            -I${CMAKE_SOURCE_DIR}/lib
            > ${MCU_ZIG}
    DEPENDS ${MCU_H} ${MCU_HEADERS}
    COMMENT "Translating C headers to Zig"
)

#${ZIG_SOURCE}
add_custom_command(
    OUTPUT ${ZIG_OBJECT}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}
    COMMAND zig build-obj
            -target thumb-freestanding-eabi
            -mcpu cortex_m33
            -O Debug
            -fno-unwind-tables
            -femit-bin=${ZIG_OBJECT}
            --dep mcu
            -Mroot=${ZIG_SOURCE}
            -Mmcu=${MCU_ZIG}
    DEPENDS ${ZIG_SOURCE} ${MCU_ZIG}
    COMMENT "Compiling Zig: ${ZIG_SOURCE}"
    VERBATIM
)

add_library(app_interface INTERFACE)
target_sources(app_interface INTERFACE
    ${ZIG_OBJECT}
)
#target_sources(app_interface INTERFACE
#    ${CMAKE_SOURCE_DIR}/app/main.c
#)


target_link_libraries(${PROJECT_NAME}
        ${CPU_OPTIONS}
        -T${LINKER_SCRIPT}
        -nostartfiles
        -nostdlib
        app_interface
)

set_property(TARGET ${PROJECT_NAME} PROPERTY LINK_DEPENDS ${CMAKE_SOURCE_DIR}/${LINKER_SCRIPT})

include("cmake/flash.cmake")
