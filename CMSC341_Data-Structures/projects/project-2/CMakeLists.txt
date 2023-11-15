cmake_minimum_required(VERSION 3.26)
project(Project_2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Project_2
        driver.cpp
        satnet.cpp
        satnet.h)
