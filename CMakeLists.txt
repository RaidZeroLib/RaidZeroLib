# The example program in src/main.cpp with the whole library, built for V5. The host tests build from test/.
cmake_minimum_required(VERSION 4.0)
project(RaidZeroLib C CXX)

find_package(rz-pros REQUIRED)
v5_project()
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Werror -Wshadow=local -Wnull-dereference)
