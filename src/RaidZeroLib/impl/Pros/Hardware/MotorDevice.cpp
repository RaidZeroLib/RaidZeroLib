#include "RaidZeroLib/impl/Pros/Hardware/MotorDevice.hpp"

#include <algorithm>
#include <cmath>

#include "pros/motors.h"
#include "pros/rtos.h"

namespace rz {

namespace {

pros::motor_gearset_e_t toGearset(MotorDevice::Cartridge cartridge) {
    switch (cartridge) {
        case MotorDevice::Cartridge::Red:
            return pros::E_MOTOR_GEAR_RED;
        case MotorDevice::Cartridge::Green:
            return pros::E_MOTOR_GEAR_GREEN;
        case MotorDevice::Cartridge::Blue:
            return pros::E_MOTOR_GEAR_BLUE;
    }
    return pros::E_MOTOR_GEAR_GREEN;
}

constexpr double MAX_MILLIVOLTS = 12000.0;

// A motor normally updates every 10 ms. VEXos takes about a second to report one missing, and until then repeats its
// last readings, so a motor that is quickly unplugged and plugged back in would otherwise go unnoticed.
constexpr std::uint32_t UPDATE_TIMEOUT_MILLISECONDS = 100;
// VEXos resets a motor shortly after it is plugged back in, which stops it and zeroes its encoder. It also skips a
// command that matches the last one, so a voltage sent before the reset would never be sent again.
constexpr std::uint32_t RESET_MILLISECONDS = 250;

// The way a V5 motor's output shaft turns for a positive command when it is not reversed in PROS.
constexpr Direction V5_POSITIVE = Direction::Clockwise;

double sign(MotorDevice::Config config) { return config.positive == V5_POSITIVE ? 1.0 : -1.0; }

}  // namespace

MotorDevice::MotorDevice(std::uint8_t port, Config config) : Device(port, "MotorDevice"), config(config) {}

void MotorDevice::setVoltage(Voltage voltage) {
    command = voltage;
    if (deviceConnected()) {
        sendCommand();
    }
}

void MotorDevice::sendCommand() {
    const double millivolts =
        std::clamp(sign(config) * command.in(au::milli(au::volts)), -MAX_MILLIVOLTS, MAX_MILLIVOLTS);
    pros::c::motor_move_voltage(static_cast<std::int8_t>(port()), static_cast<std::int32_t>(std::lround(millivolts)));
}

bool MotorDevice::checkConnection() {
    std::uint32_t timestamp = lastTimestamp;
    pros::c::motor_get_raw_position(static_cast<std::int8_t>(port()), &timestamp);

    const std::uint32_t now = pros::c::millis();
    if (timestamp != lastTimestamp) {
        lastTimestamp = timestamp;
        lastUpdate = now;
    }
    if (now - lastUpdate > UPDATE_TIMEOUT_MILLISECONDS) {
        lastMissing = now;
    }
    return !lastMissing || now - *lastMissing >= RESET_MILLISECONDS;
}

bool MotorDevice::poll() {
    if (!checkConnection()) {
        return false;
    }
    const auto motorPort = static_cast<std::int8_t>(port());
    const double degrees = pros::c::motor_get_position(motorPort);
    const double rpm = pros::c::motor_get_actual_velocity(motorPort);
    if (std::isinf(degrees) || std::isinf(rpm)) {
        return false;
    }
    position = au::degrees(sign(config) * degrees);
    speed = (au::revolutions / au::minute)(sign(config) * rpm);
    return true;
}

void MotorDevice::onConnect() {
    const auto motorPort = static_cast<std::int8_t>(port());
    pros::c::motor_set_gearing(motorPort, toGearset(config.cartridge));
    pros::c::motor_set_encoder_units(motorPort, pros::E_MOTOR_ENCODER_DEGREES);
    sendCommand();
}

}  // namespace rz
