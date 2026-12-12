cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(gb-emulator)

find_package(SDL2 REQUIRED)

add_executable(gb-emulator 
  src/main.c 
  src/gameboy.c
  src/bus.c 
  src/cpu.c 
  src/interrupt.c
  src/timer.c
  src/desktop_window.c
  src/desktop_events.c
  src/ops/ld.c 
  src/ops/alu.c
  src/ops/bit.c
  src/ops/pfx.c
  src/ops/misc.c
  src/ops/ctrl.c
  src/ops/itrpt.c
)

target_link_libraries(gb-emulator SDL2::SDL2)
