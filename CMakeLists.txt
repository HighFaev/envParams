cmake_minimum_required( VERSION 3.11 )

add_library(env)

target_compile_features( env PRIVATE cxx_std_20 )

target_include_directories(env PUBLIC headers)

target_sources(env PRIVATE src/envParams.cpp)