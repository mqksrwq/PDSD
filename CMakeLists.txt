cmake_minimum_required(VERSION 4.1)
project(PDSD)

set(CMAKE_CXX_STANDARD 26)

add_executable(Lab4 Lab4/Set_Cont_List_Boyarkin.cpp
        Lab4/SetLab4_Boyarkin.h
        Lab4/SetLab4_Boyarkin.cpp)

add_executable(Lab5 Lab5/Lab5_Boyarkin.cpp
        Lab5/SetLab5_Boyarkin.cpp
        Lab5/SetLab5_Boyarkin.h)
add_executable(Lab3 Lab3/MyList.cpp Lab3/MyList.h
        Lab3/Node.h)
add_executable(Lab1-2 Lab1-2/Node.cpp Lab1-2/Node.h)
add_executable(Lab6
        Lab6/main.cpp
        Lab6/Table.cpp)
