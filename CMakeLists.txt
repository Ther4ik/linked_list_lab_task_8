cmake_minimum_required(VERSION 3.20)

project(LinkedListLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(LinkedListLab
    src/main.cpp
    src/myList.h
)

target_include_directories(LinkedListLab PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
