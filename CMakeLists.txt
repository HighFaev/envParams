cmake_minimum_required( VERSION 3.21 )

project( envParams LANGUAGES CXX )

add_library( envParams )
add_library( envParams::envParams ALIAS envParams )

target_compile_features( envParams PUBLIC cxx_std_20 )

target_include_directories(envParams PUBLIC headers)

target_sources(envParams PRIVATE src/envParams.cpp)

#tests
option( ENVPARAMS_TESTS_ENABLED "Build envParams tests" ${PROJECT_IS_TOP_LEVEL} )

if( ENVPARAMS_TESTS_ENABLED )
    enable_testing()
    add_subdirectory( tests )
endif()