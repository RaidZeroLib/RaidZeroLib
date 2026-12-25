#include "RaidZeroLib/impl/Pros/Runtime/ProsPlatform.hpp"

#include <cmath>
#include <cstdint>

#include "pros/misc.h"
#include "pros/rtos.hpp"

namespace rz {

Time ProsPlatform::now() const { return Time{} + au::micro(au::seconds)(static_cast<double>(pros::micros())); }

void ProsPlatform::sleepUntil(Time time) {
    for (Time current = now(); current < time; current = now()) {
        pros::delay(static_cast<std::uint32_t>(std::ceil((time - current).in(au::Milli<au::Seconds>{}))));
    }
}

CompetitionMode ProsPlatform::competitionMode() const {
    if (pros::c::competition_is_disabled()) {
        return CompetitionMode::Disabled;
    }
    return pros::c::competition_is_autonomous() ? CompetitionMode::Autonomous : CompetitionMode::Driver;
}

}  // namespace rz
