#include "Module.h"

// Allows deletion through a Module pointer.
Module::~Module() {}

// Returns and clears the pending strike.
bool Module::takeStrike() {
    bool pending = strikePending_;
    strikePending_ = false;
    return pending;
}

// Records a pending strike.
void Module::addStrike() {
    strikePending_ = true;
}
