#pragma once

#include <memory>

enum class CellType {
    NUMBER,    // Regular number cell
    FREE,      // Free center cell
    UPGRADE    // Upgraded cell (double, wildcard)
};

enum class CellState {
    EMPTY,     // Not matched
    MATCHED,   // Number has been called
    ACTIVATED  // Effect is active
};

class BingoCell {
private:
    int number_;                     // BINGO number (1-75)
    CellType type_;                  // Cell type
    CellState state_;                // Current state
    bool isHighlighted_;             // For UI highlighting
    int baseScore_;                  // Base score when matched

public:
    BingoCell();
    BingoCell(int number, CellType type = CellType::NUMBER);
    
    // Getters
    int getNumber() const { return number_; }
    CellType getType() const { return type_; }
    CellState getState() const { return state_; }
    bool isMatched() const { return state_ == CellState::MATCHED || state_ == CellState::ACTIVATED; }
    bool isHighlighted() const { return isHighlighted_; }
    int getBaseScore() const { return baseScore_; }
    
    // Setters
    void setNumber(int number) { number_ = number; }
    void setType(CellType type) { type_ = type; }
    void setState(CellState state) { state_ = state; }
    void setHighlight(bool highlight) { isHighlighted_ = highlight; }
    void setBaseScore(int score) { baseScore_ = score; }
    
    // Actions
    bool matchNumber(int drawnNumber);
    void activateEffect();
    void reset();
    
    // Utility
    char getColumnLetter() const; // B, I, N, G, O
    bool isValidNumber() const;   // Check if number is in valid range for column
};
