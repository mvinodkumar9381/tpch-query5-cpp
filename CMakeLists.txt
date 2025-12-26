
cmake_minimum_required(VERSION 3.10)
project(tpch_query5)
set(CMAKE_CXX_STANDARD 11)
include_directories(include)
add_executable(tpch_query5 query5.cpp src/utils.cpp)
