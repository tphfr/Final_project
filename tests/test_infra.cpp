#include "ScoreBoard.h"
#include "Settings.h"
#include <fstream>
#include "Timer.h"
#include "SerialNumber.h"
#include <cstdio>

// Prints a test result and returns the number of failures.
int check(bool passed, const char* label) {
    printf("%s %s\n", passed ? "PASS" : "FAIL", label);
    return passed ? 0 : 1;
}

// Checks countdown arithmetic and expiration.
bool testTimer() {
    Timer timer(65.5f);
    timer.update(0.5f);
    if (timer.getMinutes() != 1 || timer.getSecondsPart() != 5) return false;
    if (timer.isFinished() || timer.getRemainingSeconds() != 65) return false;
    timer.update(70);
    return timer.isFinished() && timer.getRemainingSeconds() == 0;
}

// Checks the format of 1000 generated serials and their query methods.
bool testSerial() {
    SerialNumber serial;
    for (int i = 0; i < 1000; i++) {
        serial.generate();
        const std::string& text = serial.getText();
        if (text.size() != 6) return false;
        for (int j = 0; j < 6; j++) {
            char c = text[j];
            if (j == 0 || j == 1 || j == 3) {
                if (c < 'A' || c > 'Z') return false;
            } else if (c < '0' || c > '9') return false;
        }
        if (serial.getFirstLetter() != text[0]) return false;
        if (serial.lastDigitIsOdd() != ((text[5] - '0') % 2 == 1)) return false;
        if (serial.containsVowel() != (text.find_first_of("AEIOU") != std::string::npos)) return false;
    }
    return true;
}

// Checks sorting, capacity, round-trip persistence, and corrupt input.
bool testScores(const char* path) {
    ScoreBoard board(path);
    board.load();
    if (board.getCount() != 0) return false;
    board.addEntry("First", 12.5f);
    board.addEntry("Best", 20);
    for (int i = 0; i < 10; i++) board.addEntry("Other", 1);
    if (board.getCount() != 10 || board.getName(0) != "Best") return false;
    if (board.getName(1) != "First" || board.getSeconds(1) != 12.5f) return false;
    board.save();
    ScoreBoard loaded(path);
    loaded.load();
    if (loaded.getCount() != 10 || loaded.getSeconds(1) != 12.5f) return false;
    std::ofstream file(path);
    file << "broken\nInvalid\t24x\nValid\t10.5\nBad\tnan\n";
    file.close();
    loaded.load();
    return loaded.getCount() == 1 && loaded.getName(0) == "Valid"
        && loaded.getSeconds(0) == 10.5f;
}

// Checks missing, valid, malformed, and out-of-range settings.
bool testSettings(const char* path) {
    Settings missing(path);
    if (missing.getTimerSeconds() != 300 || missing.getMaxStrikes() != 3) return false;
    std::ifstream defaults(path);
    std::string line;
    if (!std::getline(defaults, line) || line != "timer_seconds=300") return false;
    defaults.close();
    std::ofstream file(path);
    file << "max_strikes=9\ntimer_seconds=30\n";
    file.close();
    Settings valid(path);
    if (valid.getTimerSeconds() != 30 || valid.getMaxStrikes() != 9) return false;
    file.open(path);
    file << "max_strikes=2\ntimer_seconds=29\n";
    file.close();
    Settings invalid(path);
    if (invalid.getTimerSeconds() != 300 || invalid.getMaxStrikes() != 3) return false;
    file.open(path);
    file << "timer_seconds=90x\nmax_strikes=0\n";
    file.close();
    Settings malformed(path);
    return malformed.getTimerSeconds() == 300 && malformed.getMaxStrikes() == 3;
}

// Runs the console checks.
int main() {
    const char* scorePath = "tests/.infra-test-scores.tmp";
    const char* settingsPath = "tests/.infra-test-settings.tmp";
    remove(scorePath);
    remove(settingsPath);
    int failures = check(testTimer(), "Timer");
    failures += check(testSerial(), "SerialNumber");
    failures += check(testScores(scorePath), "ScoreBoard");
    failures += check(testSettings(settingsPath), "Settings");
    remove(scorePath);
    remove(settingsPath);
    return failures;
}
