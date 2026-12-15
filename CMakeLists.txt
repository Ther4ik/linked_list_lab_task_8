cmake_minimum_required(VERSION 3.20)

project(LinkedListLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Основная программа
add_executable(LinkedListLab
    src/main.cpp
)

target_include_directories(LinkedListLab PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Подключение GoogleTest
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
    GIT_SHALLOW TRUE
)

# Настройка для Windows и MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Исполняемый файл с тестами
enable_testing()

add_executable(LinkedListTests
    tests/myList_tests.cpp
)

target_include_directories(LinkedListTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(LinkedListTests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(LinkedListTests)