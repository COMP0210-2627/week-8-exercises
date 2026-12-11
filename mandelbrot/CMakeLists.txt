cmake_minimum_required(VERSION 3.13)
project(mandelbrot)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(CMAKE_CXX_FLAGS "-g")

find_package(OpenMP REQUIRED)
find_package(MPI REQUIRED)

add_subdirectory(imaging)
add_subdirectory(source)
