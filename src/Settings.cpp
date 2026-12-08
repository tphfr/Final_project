#include "Settings.h"
#include <cstdlib>
#include <fstream>

// Loads settings or writes both defaults when loading fails.
Settings::Settings(const char* path) {
    if (readFile(path)) return;
    timerSeconds_ = DEFAULT_TIMER_SECONDS;
    maxStrikes_ = MAX_STRIKES;
    std::ofstream file(path);
    file << "timer_seconds=" << timerSeconds_ << '\n';
    file << "max_strikes=" << maxStrikes_ << '\n';
}

// Parses and validates the two settings.
bool Settings::readFile(const char* path) {
    std::ifstream file(path);
    std::string line;
    int timer = 0;
    int strikes = 0;
    while (std::getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;
        if (line.find('=') == std::string::npos) return false;
        std::string key = line.substr(0, line.find('='));
        const char* value = line.c_str() + key.size() + 1;
        char* end;
        long number = strtol(value, &end, 10);
        if (end == value || *end != '\0') return false;
        if (key == "timer_seconds" && timer == 0 && number >= 30 && number <= 3600) {
            timer = int(number);
        } else if (key == "max_strikes" && strikes == 0 && number >= 1 && number <= 9) {
            strikes = int(number);
        } else {
            return false;
        }
    }
    if (timer == 0 || strikes == 0) return false;
    timerSeconds_ = timer;
    maxStrikes_ = strikes;
    return true;
}

// Returns the starting time.
int Settings::getTimerSeconds() const {
    return timerSeconds_;
}

// Returns the allowed number of strikes.
int Settings::getMaxStrikes() const {
    return maxStrikes_;
}
