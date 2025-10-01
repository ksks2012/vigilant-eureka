#pragma once

#include <vector>
#include <string>

struct ScoreEntry {
    std::string playerName;
    int score;
    int roomsCleared;
    int floor;
    std::string date;
};

class ScoreSystem {
private:
    std::vector<ScoreEntry> highScores_;
    static constexpr int MAX_HIGH_SCORES = 10;
    
public:
    ScoreSystem();
    
    // High score management
    void addScore(const ScoreEntry& entry);
    bool isHighScore(int score) const;
    const std::vector<ScoreEntry>& getHighScores() const { return highScores_; }
    
    // Persistence (for future implementation)
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    
    // Display
    void printHighScores() const;
    std::string getHighScoresString() const;
};
