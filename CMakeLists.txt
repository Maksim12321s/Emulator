cmake_minimum_required(VERSION 3.16)
project(teragraf_emu LANGUAGES CXX)

# Стандарт C++ как у Spike
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# compile_commands.json для IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

set(SPIKE_PREFIX "" CACHE PATH "~/riscv/")
if(NOT SPIKE_PREFIX)
  find_program(SPIKE_EXECUTABLE spike)
  if(SPIKE_EXECUTABLE)
    get_filename_component(_spike_bin_dir "${SPIKE_EXECUTABLE}" DIRECTORY)
    get_filename_component(SPIKE_PREFIX "${_spike_bin_dir}" DIRECTORY)
  endif()
endif()

find_path(SPIKE_INCLUDE_DIR riscv/abstract_device.h
          HINTS "${SPIKE_PREFIX}/include" NO_DEFAULT_PATH)
if(NOT SPIKE_INCLUDE_DIR)
  message(FATAL_ERROR "Не найдены заголовки Spike. Укажи -DSPIKE_PREFIX=<каталог установки Spike>")
endif()
message(STATUS "Spike: ${SPIKE_PREFIX}")

# --- Плагин SPE для Spike ---
# MODULE = библиотека, которую загружают через dlopen (--extlib); -fPIC ставится сам
add_library(lnh64 MODULE spike_plugin/lnh64_device.cc)
target_include_directories(lnh64 PRIVATE "${SPIKE_INCLUDE_DIR}" spike_plugin)
target_compile_options(lnh64 PRIVATE -Wall -Wextra)