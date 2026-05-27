cmake_minimum_required(VERSION 3.16)
project(automotive_rtos_event_manager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(automotive_rtos_event_manager
    src/main.cpp
)

target_compile_options(automotive_rtos_event_manager PRIVATE -Wall -Wextra -pedantic)