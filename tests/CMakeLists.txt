add_executable( envParamsTests envParamsTests.cpp )

include(FetchContent)

FetchContent_Declare(
    gtest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

FetchContent_MakeAvailable( gtest )

target_link_libraries( envParamsTests PRIVATE GTest::gtest envParams )

include(GoogleTest)

gtest_discover_tests( envParamsTests )