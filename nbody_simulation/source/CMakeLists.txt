add_executable(NBodySim simulation.cpp)
target_include_directories(NBodySim PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(NBodySim PUBLIC OpenMP::OpenMP_CXX MPI::MPI_CXX)