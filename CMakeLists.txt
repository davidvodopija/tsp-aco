cmake_minimum_required(VERSION 3.10)
project(TspAcoSolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(tsp_solver ${SOURCES})

if(MSVC)
    target_compile_options(tsp_solver PRIVATE /W4 /O2)
else()
    target_compile_options(tsp_solver PRIVATE -Wall -Wextra -O3 -march=native)
endif()