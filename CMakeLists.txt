cmake_minimum_required(VERSION 4.0)
project(RaidZeroLib C CXX)

add_compile_options(-Wall -Wextra -Werror -Wshadow=local -Wnull-dereference)

include(cmake/RaidZeroLib.cmake)

if(RZ_BUILD STREQUAL "v5")
    include(cmake/RaidZeroLib-pros.cmake)
    v5_program(
        example
        SOURCES src/main.cpp
        PLATFORM pros::kernel
        LIBRARIES RaidZeroLib-pros
    )
elseif(RZ_BUILD STREQUAL "test")
    find_package(GTest REQUIRED)
    set(SANITIZER_FLAGS -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    set(COVERAGE_FLAGS --coverage)
    target_compile_options(RaidZeroLib PUBLIC -g -O0 ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
    target_link_options(RaidZeroLib PUBLIC ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
    v5_test(RaidZeroLib-test SOURCES test/RaidZeroLib LIBRARIES RaidZeroLib GTest::gtest_main)
elseif(RZ_BUILD)
    message(FATAL_ERROR "Unrecognized RZ_BUILD \"${RZ_BUILD}\": use v5 or test, or leave it unset to package the "
        "library.")
endif()
