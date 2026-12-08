#ifndef SERIAL_NUMBER_H
#define SERIAL_NUMBER_H
#include <string>

// Stores a serial number in LLDLDD format.
class SerialNumber {
public:
    // Sets an initial serial.
    SerialNumber();
    // Generates a new serial.
    void generate();
    // Returns the serial text.
    const std::string& getText() const;
    // Checks whether the last digit is odd.
    bool lastDigitIsOdd() const;
    // Checks for an uppercase vowel.
    bool containsVowel() const;
    // Returns the first letter.
    char getFirstLetter() const;
private:
    std::string text_;
};
#endif
