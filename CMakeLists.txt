cmake_minimum_required(VERSION 3.20.0)
include(FetchContent)

project(bc_solver LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "-O3")


add_executable(bc_solver bc_solver.cpp cli.cpp)

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    # Link the OpenMP library to your target
    target_link_libraries(bc_solver PUBLIC OpenMP::OpenMP_CXX)
    message(STATUS "OpenMP support enabled for C++")
endif()
