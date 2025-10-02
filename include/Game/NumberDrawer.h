#pragma once

#include <vector>
#include <random>
#include <string>

class NumberDrawer {
private:
    std::vector<int> availableNumbers_;  // Numbers that haven't been drawn
    std::vector<int> drawnNumbers_;      // Numbers that have been drawn
    std::mt19937 randomGenerator_;
    int currentNumber_;
    bool hasDrawn_;
    
public:
    NumberDrawer();
    
    // Drawing operations
    int drawNumber();
    int getCurrentNumber() const { return currentNumber_; }
    bool hasCurrentNumber() const { return hasDrawn_; }
    
    // Game state
    void reset();
    bool isEmpty() const { return availableNumbers_.empty(); }
    int getRemainingCount() const { return static_cast<int>(availableNumbers_.size()); }
    int getDrawnCount() const { return static_cast<int>(drawnNumbers_.size()); }
    
    // History
    const std::vector<int>& getDrawnNumbers() const { return drawnNumbers_; }
    std::vector<int> getLastDrawnNumbers(int count) const;
    
    // Utility
    std::string getCurrentNumberString() const; // e.g., "B-12"
    char getColumnLetter(int number) const;
    std::string getNumberString(int number) const;
    
    // Special mechanics (for future use)
    void removeNumber(int number); // Remove specific number from available
    void addNumber(int number);    // Add number back to available (for power-ups)
    
    // Save/Load system support
    void setDrawnNumbers(const std::vector<int>& drawnNumbers);
    void setCurrentNumber(int number, bool hasDrawn);
    void rebuildAvailableNumbers(); // Rebuild available numbers based on drawn history
};
