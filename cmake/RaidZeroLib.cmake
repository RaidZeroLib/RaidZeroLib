# The library without a platform: the API and the simulation, for any platform and for the tests
find_package(v5-cmake REQUIRED)
find_package(Au REQUIRED)
find_package(corral REQUIRED)

v5_library(RaidZeroLib
    SOURCES src/RaidZeroLib/api src/RaidZeroLib/impl/Simulation
    HEADERS include/RaidZeroLib/api.hpp include/RaidZeroLib/api
        include/RaidZeroLib/simulation.hpp include/RaidZeroLib/impl/Simulation
    CXX_STANDARD 23
    LIBRARIES Au::au corral::corral)
