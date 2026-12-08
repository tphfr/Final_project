#ifndef SCORE_BOARD_H
#define SCORE_BOARD_H
#include "Constants.h"
#include <string>

// Stores the highest remaining times in descending order.
class ScoreBoard {
public:
    // Creates an empty scoreboard for the selected file.
    ScoreBoard(const char* path = SCORES_PATH);
    // Reads valid entries from disk.
    void load();
    // Writes the current entries to disk.
    void save() const;
    // Inserts a score if it fits among the best entries.
    void addEntry(const std::string& name, float secondsLeft);
    // Returns the number of saved entries in memory.
    int getCount() const;
    // Returns the name at the given rank.
    std::string getName(int i) const;
    // Returns the remaining time at the given rank.
    float getSeconds(int i) const;
private:
    std::string path_;
    std::string names_[SCORE_LIMIT];
    float seconds_[SCORE_LIMIT];
    int count_;
};
#endif
