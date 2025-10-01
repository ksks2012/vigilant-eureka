#include "Game/BingoCell.h"

BingoCell::BingoCell() 
    : number_(0), type_(CellType::NUMBER), state_(CellState::EMPTY), 
      isHighlighted_(false), baseScore_(10) {
}

BingoCell::BingoCell(int number, CellType type)
    : number_(number), type_(type), state_(CellState::EMPTY),
      isHighlighted_(false), baseScore_(10) {
    
    // Free center cell is always matched
    if (type == CellType::FREE) {
        state_ = CellState::MATCHED;
    }
}

bool BingoCell::matchNumber(int drawnNumber) {
    if (state_ == CellState::MATCHED) {
        return false; // Already matched
    }
    
    if (type_ == CellType::FREE) {
        return true; // Free cell is always matched
    }
    
    if (number_ == drawnNumber || type_ == CellType::UPGRADE) {
        state_ = CellState::MATCHED;
        activateEffect();
        return true;
    }
    
    return false;
}

void BingoCell::activateEffect() {
    if (state_ == CellState::MATCHED) {
        // Cell effect will be triggered by the game logic
        state_ = CellState::ACTIVATED;
    }
}

void BingoCell::reset() {
    if (type_ != CellType::FREE) {
        state_ = CellState::EMPTY;
    }
    isHighlighted_ = false;
}

char BingoCell::getColumnLetter() const {
    if (number_ >= 1 && number_ <= 15) return 'B';
    if (number_ >= 16 && number_ <= 30) return 'I';
    if (number_ >= 31 && number_ <= 45) return 'N';
    if (number_ >= 46 && number_ <= 60) return 'G';
    if (number_ >= 61 && number_ <= 75) return 'O';
    return '?'; // Invalid
}

bool BingoCell::isValidNumber() const {
    return number_ >= 1 && number_ <= 75;
}
