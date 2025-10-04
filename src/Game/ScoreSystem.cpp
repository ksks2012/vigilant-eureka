#include "Game/ScoreSystem.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>

ScoreSystem::ScoreSystem() {
    // Initialize with some default high scores
    highScores_.push_back({"Player", 5000, 10, 3, "2024-01-01"});
    highScores_.push_back({"Champion", 4500, 9, 3, "2024-01-01"});
    highScores_.push_back({"Master", 4000, 8, 2, "2024-01-01"});
}

void ScoreSystem::addScore(const ScoreEntry& entry) {
    highScores_.push_back(entry);
    
    // Sort by score (descending)
    std::sort(highScores_.begin(), highScores_.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });
    
    // Keep only top scores
    if (highScores_.size() > MAX_HIGH_SCORES) {
        highScores_.resize(MAX_HIGH_SCORES);
    }
}

bool ScoreSystem::isHighScore(int score) const {
    if (highScores_.size() < MAX_HIGH_SCORES) {
        return true; // Always high score if list not full
    }
    
    return score > highScores_.back().score;
}

bool ScoreSystem::loadFromFile(const std::string& /*filename*/) {
    // TODO: Implement file loading
    // For MVP, just return false (use default scores)
    return false;
}

bool ScoreSystem::saveToFile(const std::string& /*filename*/) const {
    // TODO: Implement file saving
    // For MVP, just return true (no actual saving)
    return true;
}

void ScoreSystem::printHighScores() const {
    std::cout << "=== HIGH SCORES ===\n";
    std::cout << std::left << std::setw(4) << "Rank" 
              << std::setw(12) << "Player" 
              << std::setw(8) << "Score"
              << std::setw(8) << "Rooms"
              << std::setw(6) << "Floor"
              << "Date\n";
    std::cout << "----------------------------------------\n";
    
    for (size_t i = 0; i < highScores_.size(); ++i) {
        const auto& entry = highScores_[i];
        std::cout << std::left << std::setw(4) << (i + 1)
                  << std::setw(12) << entry.playerName
                  << std::setw(8) << entry.score
                  << std::setw(8) << entry.roomsCleared
                  << std::setw(6) << entry.floor
                  << entry.date << "\n";
    }
}

std::string ScoreSystem::getHighScoresString() const {
    std::ostringstream oss;
    oss << "=== HIGH SCORES ===\n";
    
    for (size_t i = 0; i < highScores_.size(); ++i) {
        const auto& entry = highScores_[i];
        oss << (i + 1) << ". " << entry.playerName 
            << " - " << entry.score << " pts"
            << " (Floor " << entry.floor << ")\n";
    }
    
    return oss.str();
}
