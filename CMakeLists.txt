cmake_minimum_required(VERSION 4.3)
project(Containers)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(Vector)

add_executable(Containers
        Vector/Vector.cpp
        Vector/Vector.hpp)
