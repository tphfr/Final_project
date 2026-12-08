#include "Bomb.h"
#include "WireModule.h"
#include "SwitchModule.h"
#include "SequenceModule.h"

// Creates the three placeholder modules.
Bomb::Bomb(float seconds, int maxStrikes)
    : timer_(seconds), strikes_(0), maxStrikes_(maxStrikes) {
    modules_[0] = new WireModule(info_);
    modules_[1] = new SwitchModule(info_);
    modules_[2] = new SequenceModule(info_);
}

// Deletes the owned modules.
Bomb::~Bomb() {
    for (int i = 0; i < MODULE_COUNT; i++) delete modules_[i];
}

// Advances the countdown and collects module strikes.
void Bomb::update(float dt) {
    timer_.update(dt);
    for (int i = 0; i < MODULE_COUNT; i++) {
        modules_[i]->update(dt);
        if (modules_[i]->takeStrike()) strikes_++;
    }
}

// Passes the click to the module in the selected slot.
void Bomb::handleClick(Vector2 mouse) {
    for (int i = 0; i < MODULE_COUNT; i++) {
        Rectangle area = getModuleArea(i);
        if (CheckCollisionPointRec(mouse, area)) modules_[i]->handleClick(mouse, area);
    }
}

// Reports whether all modules are solved.
bool Bomb::isDefused() const {
    for (int i = 0; i < MODULE_COUNT; i++) {
        if (!modules_[i]->isSolved()) return false;
    }
    return true;
}

// Reports whether a loss condition was reached.
bool Bomb::isExploded() const {
    return timer_.isFinished() || strikes_ >= maxStrikes_;
}

// Returns the countdown.
const Timer& Bomb::getTimer() const {
    return timer_;
}

// Returns the fixed facts.
const BombInfo& Bomb::getInfo() const {
    return info_;
}

// Returns the number of strikes.
int Bomb::getStrikes() const {
    return strikes_;
}

// Returns the configured strike limit.
int Bomb::getMaxStrikes() const {
    return maxStrikes_;
}

// Returns the number of module slots.
int Bomb::getModuleCount() const {
    return MODULE_COUNT;
}

// Returns the module in a slot, or a null pointer for an invalid slot.
const Module* Bomb::getModule(int i) const {
    if (i < 0 || i >= MODULE_COUNT) return 0;
    return modules_[i];
}

// Returns the screen rectangle of a module slot.
Rectangle Bomb::getModuleArea(int i) const {
    float width = (WINDOW_WIDTH - (MODULE_COUNT + 1) * MODULE_GAP) / MODULE_COUNT;
    Rectangle area = {MODULE_GAP + i * (width + MODULE_GAP), MODULE_TOP,
                      width, WINDOW_HEIGHT - MODULE_TOP - MODULE_GAP};
    return area;
}
