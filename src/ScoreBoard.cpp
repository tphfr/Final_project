#include "ScoreBoard.h"
#include <cmath>
#include <cstdlib>
#include <fstream>

// Creates an empty scoreboard for the selected file.
ScoreBoard::ScoreBoard(const char* path) : path_(path), count_(0) {}

// Reads valid tab-separated entries from disk.
void ScoreBoard::load() {
    count_ = 0;
    std::ifstream file(path_.c_str());
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.find('\t') == std::string::npos) continue;
        std::string name = line.substr(0, line.find('\t'));
        const char* value = line.c_str() + name.size() + 1;
        char* end;
        float secondsLeft = strtof(value, &end);
        if (end != value && end == line.c_str() + line.size()) addEntry(name, secondsLeft);
    }
}

// Writes the current entries to disk.
void ScoreBoard::save() const {
    std::ofstream file(path_.c_str());
    file.precision(9);
    for (int i = 0; i < count_; i++) file << names_[i] << '\t' << seconds_[i] << '\n';
}

// Inserts a score if it fits among the best entries.
void ScoreBoard::addEntry(const std::string& name, float secondsLeft) {
    if (name.empty() || name.find_first_of("\t\r\n") != std::string::npos) return;
    if (!std::isfinite(secondsLeft) || secondsLeft < 0) return;
    int position = 0;
    while (position < count_ && seconds_[position] >= secondsLeft) position++;
    if (position == SCORE_LIMIT) return;
    if (count_ < SCORE_LIMIT) count_++;
    for (int i = count_ - 1; i > position; i--) {
        names_[i] = names_[i - 1];
        seconds_[i] = seconds_[i - 1];
    }
    names_[position] = name;
    seconds_[position] = secondsLeft;
}

// Returns the number of entries in memory.
int ScoreBoard::getCount() const {
    return count_;
}

// Returns the name at the given rank.
std::string ScoreBoard::getName(int i) const {
    if (i < 0 || i >= count_) return "";
    return names_[i];
}

// Returns the remaining time at the given rank.
float ScoreBoard::getSeconds(int i) const {
    if (i < 0 || i >= count_) return 0;
    return seconds_[i];
}
