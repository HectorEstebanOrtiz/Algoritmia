cmake_minimum_required(VERSION 3.20)
project(practica3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# OR-Tools precompilado que esta en la carpeta ./ortools
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/ortools")
find_package(ortools CONFIG REQUIRED)

add_executable(p3 main.cpp pricing.cpp lineal.cpp)
target_link_libraries(p3 PRIVATE ortools::ortools)
