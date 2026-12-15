cmake_minimum_required(VERSION 3.20)
project(practica3 LANGUAGES CXX)

# C++17: es lo que exige OR-Tools y lo soporta lab000
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# OR-Tools precompilado: una carpeta por sistema operativo
#   ortools/windows -> version para Visual Studio
#   ortools/linux   -> version para Linux (la extrae ejecutar3.sh)
# Si se usa vcpkg, su OR-Tools tiene prioridad (va antes en CMAKE_PREFIX_PATH)
if(WIN32)
    list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/ortools/windows")
else()
    list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/ortools/linux")
endif()
find_package(ortools CONFIG REQUIRED)

add_executable(p3 main.cpp pricing.cpp lineal.cpp)
target_link_libraries(p3 PRIVATE ortools::ortools)
