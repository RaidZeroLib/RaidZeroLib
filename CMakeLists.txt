cmake_minimum_required(VERSION 4.0)
project(RaidZeroLib C CXX)

add_compile_options(-Wall -Wextra -Werror -Wshadow=local -Wnull-dereference)

include(cmake/RaidZeroLib.cmake)

if(V5_TOOLCHAIN)
    include(cmake/RaidZeroLib-pros.cmake)
    v5_program(
        example
        SOURCES src/main.cpp
        PLATFORM pros::kernel
        LIBRARIES RaidZeroLib-pros
    )
endif()

option(BUILD_TESTING "Build host tests" OFF)
include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)
    set(SANITIZER_FLAGS -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    set(COVERAGE_FLAGS --coverage)
    v5_test(RaidZeroLib-test SOURCES test/RaidZeroLib LIBRARIES RaidZeroLib GTest::gtest_main)
    v5_compile_options(RaidZeroLib -g -O0 ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
    v5_compile_options(RaidZeroLib-test -g -O0 ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
    v5_link_options(RaidZeroLib-test ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
endif()
