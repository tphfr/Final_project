#ifndef TIMER_H
#define TIMER_H

// Counts down to zero.
class Timer {
public:
    // Sets the starting time in seconds.
    Timer(float seconds);
    // Subtracts elapsed time.
    void update(float dt);
    // Reports whether time has run out.
    bool isFinished() const;
    // Returns the remaining time in seconds.
    float getRemainingSeconds() const;
    // Returns the whole minutes remaining.
    int getMinutes() const;
    // Returns the seconds after the whole minutes.
    int getSecondsPart() const;
private:
    float remaining_;
};
#endif
