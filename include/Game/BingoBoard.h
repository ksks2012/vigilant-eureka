#pragma once

#include "BingoCell.h"
#include <vector>
#include <array>
#include <string>

struct LineInfo {
    std::vector<std::pair<int, int>> positions; // Row, col pairs
    std::string name;
    float multiplier;
    int scoreBonus;
};

class BingoBoard {
private:
    static constexpr int BOARD_SIZE = 5;
    std::array<std::array<BingoCell, BOARD_SIZE>, BOARD_SIZE> board_;
    std::vector<LineInfo> completedLines_;
    int totalScore_;
    int baseScorePerCell_;
    
    // Line checking helpers
    bool checkLine(const std::vector<std::pair<int, int>>& positions) const;
    std::vector<LineInfo> getAllPossibleLines() const;
    
public:
    BingoBoard();
    
    // Board management
    void generateRandomBoard();
    void generateBoard(const std::vector<std::vector<int>>& numbers);
    void reset();
    
    // Cell access
    BingoCell& getCell(int row, int col);
    const BingoCell& getCell(int row, int col) const;
    int getBoardSize() const { return BOARD_SIZE; }
    
    // Number matching
    bool matchNumber(int number);
    std::vector<std::pair<int, int>> getMatchedPositions(int number) const;
    
    // Line detection and scoring
    std::vector<LineInfo> checkForNewLines();
    void updateCompletedLines();
    int calculateScore() const;
    float calculateMultiplier() const;
    
    // Getters
    int getTotalScore() const { return totalScore_; }
    const std::vector<LineInfo>& getCompletedLines() const { return completedLines_; }
    
    // Game state
    bool isBingo() const; // All cells matched
    int getMatchedCount() const;
    std::vector<std::pair<int, int>> getEmptyCells() const;
    
    // Utility
    void printBoard() const; // For debugging
    std::string getBoardString() const;
};
