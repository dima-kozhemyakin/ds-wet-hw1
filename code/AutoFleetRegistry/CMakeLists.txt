cmake_minimum_required(VERSION 4.0)
project(AutoFleet_registry)

set(CMAKE_CXX_STANDARD 20)

add_executable(AutoFleet_registry main.cpp
        AutoFleetRegistry.h
        AVLtree.h)
