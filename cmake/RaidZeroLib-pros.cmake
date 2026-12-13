# The hardware and runtime on PROS
find_package(v5-cmake REQUIRED)
find_package(rz-pros REQUIRED)
find_package(RaidZeroLib REQUIRED)

v5_library(RaidZeroLib-pros
    SOURCES src/RaidZeroLib/impl/Pros
    HEADERS include/RaidZeroLib/pros.hpp include/RaidZeroLib/impl/Pros
    CXX_STANDARD 23
    PLATFORM pros::kernel LIBRARIES RaidZeroLib)
