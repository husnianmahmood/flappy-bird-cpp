#pragma once

class ScoreManager {
private:
    int score = 0;

public:
    void add_points(int points);
    int get_score() const;
    void reset();
};