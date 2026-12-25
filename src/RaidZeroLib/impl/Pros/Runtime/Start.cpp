#include "RaidZeroLib/impl/Pros/Runtime/Start.hpp"

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <format>
#include <source_location>
#include <string_view>
#include <utility>

#include "RaidZeroLib/api/Logging/Log.hpp"
#include "RaidZeroLib/api/Runtime/Runtime.hpp"
#include "RaidZeroLib/api/Runtime/Watchdog.hpp"
#include "RaidZeroLib/impl/Pros/Runtime/ProsPlatform.hpp"
#include "pros/motors.hpp"
#include "pros/rtos.hpp"

namespace rz {

namespace {

constexpr std::uint32_t WATCHDOG_POLL_MILLISECONDS = 20;
// Above the runtime task so it still runs while the runtime is stuck; below the PROS system daemon
// (TASK_PRIORITY_MAX - 2) so it never delays device I/O or competition handling.
constexpr std::uint32_t WATCHDOG_PRIORITY = TASK_PRIORITY_MAX - 3;

// How long to wait for the error message to be sent before exiting.
constexpr std::uint32_t EXIT_DELAY_MILLISECONDS = 1000;

void stopMotors() {
    for (const pros::Motor& motor : pros::Motor::get_all_devices()) {
        motor.move_voltage(0);
    }
}

/// @brief Stops the motors, logs why, and ends the program.
[[noreturn]] void endProgram(std::string_view reason) {
    // The runtime no longer ticks once it has failed, so the watchdog gets here too. Only report the first reason.
    static std::atomic_flag ending;
    if (ending.test_and_set()) {
        for (;;) {
            pros::Task::current().suspend();
        }
    }

    pros::Task::current().set_priority(WATCHDOG_PRIORITY);
    stopMotors();
    Log::error("{}", reason);

    // We wait here to ensure that the logs reach the host.
    // We don't call pros::delay() to prevent yielding to another task which can then write to the motors again.
    const std::uint32_t start = pros::millis();
    while (pros::millis() - start < EXIT_DELAY_MILLISECONDS) {
    }
    std::exit(1);
}

}  // namespace

void start(RobotConfig config) {
    static bool started = false;
    if (started) {
        Log::error("rz::start called more than once; ignoring");
        return;
    }
    started = true;

    // Shared by the runtime task and the watchdog task, for the whole program.
    static ProsPlatform platform;
    static Watchdog watchdog{config.watchdogTimeout};
    static Runtime runtime{platform, {.watchdog = &watchdog}};
    static RobotConfig robotConfig;
    robotConfig = std::move(config);
    const Duration watchdogTimeout = robotConfig.watchdogTimeout;

    pros::Task{[] {
                   try {
                       runtime.run(robot(std::move(robotConfig)));
                   } catch (const std::exception& error) {
                       endProgram(std::format("RaidZeroLib stopped: {}", error.what()));
                   } catch (...) {
                       endProgram("RaidZeroLib stopped: unknown error");
                   }
               },
               "RaidZeroLib runtime"};

    if (watchdogTimeout <= Duration{}) {
        return;
    }
    pros::Task{[watchdogTimeout] {
                   std::uint32_t wake = pros::millis();
                   for (;;) {
                       pros::Task::delay_until(&wake, WATCHDOG_POLL_MILLISECONDS);
                       if (watchdog.stalled(platform.now())) {
                           const std::source_location where = watchdog.lastResumed();
                           endProgram(std::format(
                               "RaidZeroLib stalled: no tick for {:.0f} ms. Something is blocking the loop "
                               "(a busy wait, pros::delay, or a loop without co_await) after resuming the "
                               "coroutine waiting at {}:{}",
                               watchdogTimeout.in(au::milli(au::seconds)), where.file_name(), where.line()));
                       }
                   }
               },
               WATCHDOG_PRIORITY, TASK_STACK_DEPTH_DEFAULT, "RaidZeroLib watchdog"};
}

}  // namespace rz
