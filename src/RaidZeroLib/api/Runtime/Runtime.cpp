#include "RaidZeroLib/api/Runtime/Runtime.hpp"

#include <cassert>
#include <stdexcept>

namespace rz {

namespace {

// A platform may only wake up on whole milliseconds. A tick that is a millisecond short could miss the sleep deadline
// which makes it last a whole tick longer. To fix this we allow a sleep to end 2ms (1ms * 2) early.
constexpr Duration SLEEP_TOLERANCE = au::milli(au::seconds)(2.0);

}  // namespace

void TickAwaiter::await_suspend(std::coroutine_handle<> waiting) {
    handle = waiting;
    Runtime::current().enqueue(*this);
}

void SleepAwaiter::await_suspend(std::coroutine_handle<> waiting) {
    handle = waiting;
    Runtime::current().addTimer(*this);
}

Runtime::Runtime(Platform& platform, Config config) : platform(platform), config(config), dt_(config.period) {
    if (current_ != nullptr) {
        throw std::logic_error("only one rz::Runtime can exist at a time");
    }
    current_ = this;
    ++globalTickId_;
}

Runtime::~Runtime() { current_ = nullptr; }

Runtime& Runtime::current() {
    assert(current_ != nullptr && "no rz::Runtime exists");
    return *current_;
}

void Runtime::enqueue(TickAwaiter& awaiter) noexcept {
    stages[static_cast<std::size_t>(awaiter.stage)].push_back(awaiter);
}

void Runtime::addTimer(SleepAwaiter& awaiter) noexcept {
    awaiter.deadline = now_ + awaiter.duration;
    timers.push_back(awaiter);
}

void Runtime::loop() {
    running = true;
    stopRequested = false;

    Time next = platform.now();
    for (;;) {
        tick();
        if (stopRequested) {
            break;
        }

        next += config.period;
        const Time currentTime = platform.now();
        if (currentTime > next + config.period) {
            next = currentTime;  // fell more than a period behind: skip ahead instead of bursting ticks
        }
        platform.sleepUntil(next);
    }

    // The task given to run() has finished, and corral finishes every child task first, so nothing can
    // still be waiting on this runtime.
    assert(timers.empty());
    for ([[maybe_unused]] const auto& stage : stages) {
        assert(stage.empty());
    }
    running = false;
}

void Runtime::tick() {
    const Time tickStart = platform.now();
    dt_ = firstTickOfRun ? config.period : tickStart - now_;
    firstTickOfRun = false;
    now_ = tickStart;
    ++tickCount_;
    ++globalTickId_;
    if (config.watchdog != nullptr) {
        config.watchdog->tickStarted();
    }

    resumeStage(TickStage::TickStarted);
    resumeStage(TickStage::SensorsUpdated);
    resumeExpiredTimers();
    resumeStage(TickStage::EstimatorsUpdated);
    resumeStage(TickStage::ComponentsUpdated);
}

void Runtime::resumeStage(TickStage stage) {
    auto& waiting = stages[static_cast<std::size_t>(stage)];

    // Take every current waiter; anything that waits again while they run lands in `waiting`
    // and so resumes next tick.
    corral::detail::IntrusiveList<TickAwaiter> ready(std::move(waiting));

    while (!ready.empty()) {
        // Unlink before resuming: the resumed coroutine may cancel other waiters still in `ready`.
        TickAwaiter& awaiter = ready.front();
        ready.pop_front();
        if (config.watchdog != nullptr) {
            config.watchdog->resuming(awaiter.location);
        }
        awaiter.handle.resume();
    }
}

void Runtime::resumeExpiredTimers() {
    corral::detail::IntrusiveList<SleepAwaiter> expired;
    for (auto it = timers.begin(); it != timers.end();) {
        SleepAwaiter& awaiter = *it++;  // advance first: push_back moves it out of `timers`
        if (awaiter.deadline <= now_ + SLEEP_TOLERANCE) {
            expired.push_back(awaiter);
        }
    }

    while (!expired.empty()) {
        SleepAwaiter& awaiter = expired.front();
        expired.pop_front();
        if (config.watchdog != nullptr) {
            config.watchdog->resuming(awaiter.location);
        }
        awaiter.handle.resume();
    }
}

}  // namespace rz
