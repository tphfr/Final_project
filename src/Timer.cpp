#include "Timer.h"
#include <cmath>

// Sets the starting time in seconds.
Timer::Timer(float seconds) : remaining_(seconds > 0 ? seconds : 0) {}

// Subtracts elapsed time.
void Timer::update(float dt) {
    if (dt > 0) remaining_ -= dt;
    if (remaining_ < 0) remaining_ = 0;
}

// Reports whether time has run out.
bool Timer::isFinished() const {
    return remaining_ <= 0;
}

// Returns the remaining time in seconds.
float Timer::getRemainingSeconds() const {
    return remaining_;
}

// Returns the displayed whole minutes.
int Timer::getMinutes() const {
    return int(ceil(remaining_)) / 60;
}

// Returns the displayed seconds after the whole minutes.
int Timer::getSecondsPart() const {
    return int(ceil(remaining_)) % 60;
}
