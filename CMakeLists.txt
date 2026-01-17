cmake_minimum_required(VERSION 3.20.0)

project(bc_solver LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "-O3")
set(CMAKE_CXX_STANDARD 17)


add_executable(bc_solver bc_solver.cpp cli.cpp)

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(bc_solver PUBLIC OpenMP::OpenMP_CXX)
    message(STATUS "OpenMP support enabled for C++")
endif()
