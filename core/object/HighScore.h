#ifndef HIGH_SCORE_H
#define HIGH_SCORE_H

#include <stdexcept>
#include <string>

// custom exception for high score file problems
class FileError : public std::runtime_error {
public:
    explicit FileError(const std::string& message)
        : std::runtime_error(message) {}
};

class HighScore {
private:
    std::string file_path;
    int high_score;

public:
    explicit HighScore(const std::string& path);

    void load();             // throws FileError
    void save() const;       // throws FileError
    bool submit(int score);  // true if it is a new high score
    int get_high_score() const;
};

#endif