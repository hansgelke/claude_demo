# SPDX-License-Identifier: Apache-2.0
#
# claude_demo - Zephyr demo application for the Raspberry Pi Pico 2 (RP2350)

cmake_minimum_required(VERSION 3.20.0)

# Target board: Raspberry Pi Pico 2, RP2350A, Cortex-M33 core 0.
# Zephyr >= 4.5 calls it rpi_pico2/rp2350a/m33_0,
# Zephyr 4.1 ... 4.4 call it  rpi_pico2/rp2350a/m33
# Can be overridden with: west build -b <board>
if(NOT DEFINED BOARD AND NOT DEFINED ENV{BOARD})
  set(BOARD rpi_pico2/rp2350a/m33_0)
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(claude_demo LANGUAGES C)

# For now everything lives in main.c.
# Later tasks are added here as separate files, e.g.:
#   target_sources(app PRIVATE src/tasks/blinking_led.c)
#   target_include_directories(app PRIVATE src)
target_sources(app PRIVATE
    src/main.c
)
