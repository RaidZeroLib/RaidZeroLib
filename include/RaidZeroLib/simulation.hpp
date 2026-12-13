#pragma once

// The whole API with its simulated hardware and runtime, which run anywhere, a computer included: for tests and trying
// code without a robot.

#include "RaidZeroLib/api.hpp"
#include "RaidZeroLib/impl/Simulation/Hardware/SimulationController.hpp"
#include "RaidZeroLib/impl/Simulation/Hardware/SimulationMotor.hpp"
#include "RaidZeroLib/impl/Simulation/Hardware/SimulationSensor.hpp"
#include "RaidZeroLib/impl/Simulation/Runtime/SimulationPlatform.hpp"
