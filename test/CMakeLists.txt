# The platform-independent library and its tests, built for the host
cmake_minimum_required(VERSION 4.0)
project(RaidZeroLibTests CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(GTest REQUIRED)

set(WARNING_FLAGS -Wall -Wextra -Werror -Wshadow=local -Wnull-dereference)
set(SANITIZER_FLAGS -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
set(COVERAGE_FLAGS --coverage)

cmake_path(GET PROJECT_SOURCE_DIR PARENT_PATH root)
file(GLOB_RECURSE RZ_SOURCES CONFIGURE_DEPENDS ${root}/src/RaidZeroLib/api/*.cpp ${root}/src/RaidZeroLib/impl/Simulation/*.cpp)
add_library(rz_api STATIC ${RZ_SOURCES})
target_include_directories(rz_api PUBLIC ${root}/include)
target_compile_options(rz_api PUBLIC ${WARNING_FLAGS} -g -O0 ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
target_link_options(rz_api PUBLIC ${SANITIZER_FLAGS} ${COVERAGE_FLAGS})
# Lists the compiler's own include folders in compile_commands.json so editors find gtest and the standard library.
# GCC ignores -isystem for folders it already searches, so the build is unchanged.
foreach(directory IN LISTS CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES)
    target_compile_options(rz_api PUBLIC "SHELL:-isystem ${directory}")
endforeach()

file(GLOB_RECURSE RZ_TEST_SOURCES CONFIGURE_DEPENDS *.cpp)
add_executable(rz_tests ${RZ_TEST_SOURCES})
target_link_libraries(rz_tests PRIVATE rz_api GTest::gtest_main)
