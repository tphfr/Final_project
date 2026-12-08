#ifndef SETTINGS_H
#define SETTINGS_H
#include "Constants.h"
#include <string>

// Loads validated settings for new games.
class Settings {
public:
    // Loads the selected settings file.
    Settings(const char* path = SETTINGS_PATH);
    // Returns the starting time.
    int getTimerSeconds() const;
    // Returns the allowed number of strikes.
    int getMaxStrikes() const;
private:
    // Parses and validates the two settings.
    bool readFile(const char* path);
    int timerSeconds_;
    int maxStrikes_;
};
#endif
