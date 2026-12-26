#include "HighScore.h"

#include <fstream>

HighScore::HighScore(const std::string& path)
    : file_path(path), high_score(0) {}

void HighScore::load() {
    std::ifstream file(file_path);
    if (!file) {
        throw FileError("High score file not found: " + file_path);
    }

    int value = 0;
    if (!(file >> value) || value < 0) {
        throw FileError("Bad data in high score file: " + file_path);
    }

    // anything after the number (e.g. "12abc") is also bad data
    char extra;
    if (file >> extra) {
        throw FileError("Bad data in high score file: " + file_path);
    }

    high_score = value;
}

void HighScore::save() const {
    std::ofstream file(file_path);
    if (!file) {
        throw FileError("Cannot open file for saving: " + file_path);
    }

    file << high_score << std::endl;
    if (!file) {
        throw FileError("Cannot write high score: " + file_path);
    }
}

bool HighScore::submit(int score) {
    if (score <= high_score) {
        return false;
    }
    high_score = score;
    return true;
}

int HighScore::get_high_score() const {
    return high_score;
}