cmake_minimum_required(VERSION 4.0)
project(OMNIx64 C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)
if (WIN32)
    add_compile_definitions(PLATFORM_WINDOWS)
elseif(UNIX)
    add_compile_definitions(PLATFORM_LINUX)
endif()

add_library(example_obj SHARED example/object.c example/object.h)
add_executable(example example/main.c)
add_dependencies(example example_obj)

# Example file for prototype
configure_file(example/flat.bin "${CMAKE_CURRENT_BINARY_DIR}/flat.bin" COPYONLY)
if (WIN32)
    add_executable(prototype src-win/main.c)
elseif (UNIX)
    add_executable(prototype src-linux/main.c)
endif()
