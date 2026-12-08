#ifndef BOMB_H
#define BOMB_H
#include "Constants.h"
#include "BombInfo.h"
#include "Module.h"
#include "Timer.h"

// Owns the countdown, facts, and modules for one round.
class Bomb {
public:
    // Creates a bomb with the selected time and strike limit.
    Bomb(float seconds = DEFAULT_TIMER_SECONDS, int maxStrikes = MAX_STRIKES);
    // Deletes the owned modules.
    ~Bomb();
    // Advances the countdown and collects module strikes.
    void update(float dt);
    // Passes the click to the module in the selected slot.
    void handleClick(Vector2 mouse);
    // Reports whether all modules are solved.
    bool isDefused() const;
    // Reports whether a loss condition was reached.
    bool isExploded() const;
    // Returns the countdown.
    const Timer& getTimer() const;
    // Returns the fixed facts.
    const BombInfo& getInfo() const;
    // Returns the number of strikes.
    int getStrikes() const;
    // Returns the configured strike limit.
    int getMaxStrikes() const;
    // Returns the number of module slots.
    int getModuleCount() const;
    // Returns the module in a slot, or a null pointer for an invalid slot.
    const Module* getModule(int i) const;
    // Returns the screen rectangle of a module slot.
    Rectangle getModuleArea(int i) const;
private:
    // Prevents copying the owned module pointers.
    Bomb(const Bomb&);
    // Prevents assignment of the owned module pointers.
    Bomb& operator=(const Bomb&);
    Timer timer_;
    BombInfo info_;
    int strikes_;
    int maxStrikes_;
    Module* modules_[MODULE_COUNT];
};
#endif
