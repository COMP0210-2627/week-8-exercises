
add_executable(mandelbrot main.cpp)
target_link_libraries(mandelbrot PUBLIC Imaging OpenMP::OpenMP_CXX MPI::MPI_CXX)
