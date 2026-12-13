cmake_minimum_required(VERSION 3.18)
project(practica3 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ortools CONFIG REQUIRED)

add_executable(practica3 
    main.cpp
    lineal.cpp
    Grafo_lineal.cpp
)
target_link_libraries(practica3 PRIVATE ortools::ortools)