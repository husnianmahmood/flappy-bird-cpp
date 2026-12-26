#include "ScoreManager.h"

void ScoreManager::add_points(int points) {
    score += points;
}

int ScoreManager::get_score() const {
    return score;
}

void ScoreManager::reset() {
    score = 0;
}