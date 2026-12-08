#include "SerialNumber.h"
#include <cstdlib>

// Sets an initial serial.
SerialNumber::SerialNumber() {
    generate();
}

// Generates a new serial.
void SerialNumber::generate() {
    text_ = "";
    for (int i = 0; i < 6; i++) {
        if (i == 0 || i == 1 || i == 3) text_ += char('A' + rand() % 26);
        else text_ += char('0' + rand() % 10);
    }
}

// Returns the serial text.
const std::string& SerialNumber::getText() const {
    return text_;
}

// Checks whether the last digit is odd.
bool SerialNumber::lastDigitIsOdd() const {
    return (text_[5] - '0') % 2 == 1;
}

// Checks for an uppercase vowel.
bool SerialNumber::containsVowel() const {
    return text_.find_first_of("AEIOU") != std::string::npos;
}

// Returns the first letter.
char SerialNumber::getFirstLetter() const {
    return text_[0];
}
