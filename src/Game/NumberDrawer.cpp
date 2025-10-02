#include "Game/NumberDrawer.h"
#include <algorithm>
#include <chrono>

NumberDrawer::NumberDrawer() 
    : currentNumber_(0), hasDrawn_(false) {
    
    // Initialize random generator with current time
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    randomGenerator_.seed(static_cast<unsigned int>(seed));
    
    reset();
}

int NumberDrawer::drawNumber() {
    if (availableNumbers_.empty()) {
        return -1; // No more numbers available
    }
    
    // Generate random index
    std::uniform_int_distribution<int> dist(0, static_cast<int>(availableNumbers_.size() - 1));
    int index = dist(randomGenerator_);
    
    // Draw the number
    currentNumber_ = availableNumbers_[index];
    hasDrawn_ = true;
    
    // Move number from available to drawn
    drawnNumbers_.push_back(currentNumber_);
    availableNumbers_.erase(availableNumbers_.begin() + index);
    
    return currentNumber_;
}

void NumberDrawer::reset() {
    availableNumbers_.clear();
    drawnNumbers_.clear();
    
    // Fill with numbers 1-75
    for (int i = 1; i <= 75; ++i) {
        availableNumbers_.push_back(i);
    }
    
    currentNumber_ = 0;
    hasDrawn_ = false;
}

std::vector<int> NumberDrawer::getLastDrawnNumbers(int count) const {
    std::vector<int> result;
    int start = std::max(0, static_cast<int>(drawnNumbers_.size()) - count);
    
    for (int i = start; i < static_cast<int>(drawnNumbers_.size()); ++i) {
        result.push_back(drawnNumbers_[i]);
    }
    
    return result;
}

char NumberDrawer::getColumnLetter(int number) const {
    if (number >= 1 && number <= 15) return 'B';
    if (number >= 16 && number <= 30) return 'I';
    if (number >= 31 && number <= 45) return 'N';
    if (number >= 46 && number <= 60) return 'G';
    if (number >= 61 && number <= 75) return 'O';
    return '?'; // Invalid
}

std::string NumberDrawer::getNumberString(int number) const {
    return std::string(1, getColumnLetter(number)) + "-" + std::to_string(number);
}

std::string NumberDrawer::getCurrentNumberString() const {
    if (!hasDrawn_) {
        return "No number drawn";
    }
    return getNumberString(currentNumber_);
}

void NumberDrawer::removeNumber(int number) {
    auto it = std::find(availableNumbers_.begin(), availableNumbers_.end(), number);
    if (it != availableNumbers_.end()) {
        availableNumbers_.erase(it);
    }
}

void NumberDrawer::addNumber(int number) {
    // Check if number is not already available and is valid
    if (number >= 1 && number <= 75) {
        auto it = std::find(availableNumbers_.begin(), availableNumbers_.end(), number);
        if (it == availableNumbers_.end()) {
            availableNumbers_.push_back(number);
        }
    }
}

// Save/Load system support methods
void NumberDrawer::setDrawnNumbers(const std::vector<int>& drawnNumbers) {
    drawnNumbers_ = drawnNumbers;
}

void NumberDrawer::setCurrentNumber(int number, bool hasDrawn) {
    currentNumber_ = number;
    hasDrawn_ = hasDrawn;
}

void NumberDrawer::rebuildAvailableNumbers() {
    // Start with all numbers 1-75
    availableNumbers_.clear();
    for (int i = 1; i <= 75; ++i) {
        availableNumbers_.push_back(i);
    }
    
    // Remove all drawn numbers from available list
    for (int drawnNumber : drawnNumbers_) {
        auto it = std::find(availableNumbers_.begin(), availableNumbers_.end(), drawnNumber);
        if (it != availableNumbers_.end()) {
            availableNumbers_.erase(it);
        }
    }
}
