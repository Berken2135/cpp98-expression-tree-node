cmake_minimum_required(VERSION 4.0)
project(lab03)

set(CMAKE_CXX_STANDARD 98)

add_executable(lab03 main.cpp
        CNode.cpp
        CNode.h
        CTree.cpp
        CTree.h
)
