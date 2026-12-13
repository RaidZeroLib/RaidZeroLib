#pragma once
#include "au/au.hh"
#include "au/io.hh"
#include "au/units/degrees.hh"
#include "au/units/inches.hh"
#include "au/units/meters.hh"
#include "au/units/minutes.hh"
#include "au/units/radians.hh"
#include "au/units/revolutions.hh"
#include "au/units/seconds.hh"
#include "au/units/volts.hh"

namespace rz {

/// @name Quantity types used across the library. Any au quantity of the same dimension converts implicitly,
/// e.g. `au::inches(24.0)` → `Length`, `au::milli(au::seconds)(500.0)` → `Duration`.
/// @{
using Length = au::QuantityD<au::Meters>;
using Area = au::QuantityD<au::Squared<au::Meters>>;
using Curvature = au::QuantityD<au::Inverse<au::Meters>>;
using LinearVelocity = au::QuantityD<au::UnitQuotientT<au::Meters, au::Seconds>>;
using Angle = au::QuantityD<au::Radians>;
using AngularVelocity = au::QuantityD<au::UnitQuotientT<au::Radians, au::Seconds>>;
using Voltage = au::QuantityD<au::Volts>;
using Duration = au::QuantityD<au::Seconds>;
using Time = au::QuantityPointD<au::Seconds>;
/// @}

}  // namespace rz
