cmake_minimum_required(VERSION 4.0)
project(OMNIx64 C)

set(CMAKE_C_STANDARD 23)

add_library(example_obj SHARED example/object.c example/object.h)
add_executable(example example/main.c)
