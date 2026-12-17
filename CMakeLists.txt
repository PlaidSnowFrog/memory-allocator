cmake_minimum_required(VERSION 3.16)

project(MyApp
    VERSION 0.1.0
    LANGUAGES CXX)

# C++ standard, without compiler extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a Release build unless specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(my_alloc main.cpp)