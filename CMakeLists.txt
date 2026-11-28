cmake_minimum_required(VERSION 3.10)
project(lab1 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(lab1 main.c variants.c calc.c input.c)

if(MSVC)
    target_compile_options(lab1 PRIVATE /utf-8 /D_CRT_SECURE_NO_WARNINGS)
else()
    target_link_libraries(lab1 m)
endif()
