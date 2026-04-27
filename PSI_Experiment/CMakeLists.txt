cmake_minimum_required(VERSION 3.10)
project(PSI_Benchmark)
set(CMAKE_CXX_STANDARD 17)

find_library(PBC_LIB pbc REQUIRED)
find_library(GMP_LIB gmp REQUIRED)

add_executable(psi_bench src/main.cpp)
target_link_libraries(psi_bench ${PBC_LIB} ${GMP_LIB})

