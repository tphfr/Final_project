#include "BombInfo.h"
#include <cstdlib>

// Randomizes the bomb facts.
BombInfo::BombInfo() : lightColor_(GameColor(rand() % 5)) {}

// Returns the serial.
const SerialNumber& BombInfo::getSerial() const {
    return serial_;
}

// Returns the timer light color.
GameColor BombInfo::getLightColor() const {
    return lightColor_;
}

// Checks the serial's last digit.
bool BombInfo::lastDigitIsOdd() const {
    return serial_.lastDigitIsOdd();
}

// Checks the serial for a vowel.
bool BombInfo::containsVowel() const {
    return serial_.containsVowel();
}
