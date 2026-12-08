#ifndef BOMB_INFO_H
#define BOMB_INFO_H
#include "Colors.h"
#include "SerialNumber.h"

// Stores the fixed facts for one bomb.
class BombInfo {
public:
    // Randomizes the bomb facts.
    BombInfo();
    // Returns the serial.
    const SerialNumber& getSerial() const;
    // Returns the timer light color.
    GameColor getLightColor() const;
    // Checks the serial's last digit.
    bool lastDigitIsOdd() const;
    // Checks the serial for a vowel.
    bool containsVowel() const;
private:
    SerialNumber serial_;
    GameColor lightColor_;
};
#endif
