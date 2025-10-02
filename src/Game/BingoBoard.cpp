#include "Game/BingoBoard.h"
#include "Config/GameConfig.h"
#include <random>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>

BingoBoard::BingoBoard() 
    : totalScore_(0) {
    auto& config = GameConfig::getInstance();
    baseScorePerCell_ = config.getBaseScorePerCell();
    generateRandomBoard();
}

void BingoBoard::generateRandomBoard() {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    auto& config = GameConfig::getInstance();
    std::array<std::vector<int>, 5> columns;
    char columnNames[5] = {'B', 'I', 'N', 'G', 'O'};
    
    // Initialize each column with its configurable range
    for (int col = 0; col < 5; ++col) {
        int start = config.getBingoRangeMin(columnNames[col]);
        int end = config.getBingoRangeMax(columnNames[col]);
        for (int num = start; num <= end; ++num) {
            columns[col].push_back(num);
        }
        
        // Shuffle and take first BOARD_SIZE numbers
        std::shuffle(columns[col].begin(), columns[col].end(), gen);
        columns[col].resize(BOARD_SIZE);
    }
    
    // Fill the board
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            int number = columns[col][row];
            board_[row][col] = BingoCell(number);
        }
    }
    
    // Set center cell as FREE
    board_[2][2] = BingoCell(0, CellType::FREE);
}

void BingoBoard::generateBoard(const std::vector<std::vector<int>>& numbers) {
    if (numbers.size() != BOARD_SIZE || numbers[0].size() != BOARD_SIZE) {
        generateRandomBoard(); // Fallback to random
        return;
    }
    
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (row == 2 && col == 2) {
                board_[row][col] = BingoCell(0, CellType::FREE);
            } else {
                board_[row][col] = BingoCell(numbers[row][col]);
            }
        }
    }
}

void BingoBoard::reset() {
    for (auto& row : board_) {
        for (auto& cell : row) {
            cell.reset();
        }
    }
    completedLines_.clear();
    totalScore_ = 0;
}

BingoCell& BingoBoard::getCell(int row, int col) {
    return board_[row][col];
}

const BingoCell& BingoBoard::getCell(int row, int col) const {
    return board_[row][col];
}

bool BingoBoard::matchNumber(int number) {
    bool matched = false;
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (board_[row][col].matchNumber(number)) {
                matched = true;
            }
        }
    }
    
    if (matched) {
        updateCompletedLines();
        totalScore_ = calculateScore();
    }
    
    return matched;
}

std::vector<std::pair<int, int>> BingoBoard::getMatchedPositions(int number) const {
    std::vector<std::pair<int, int>> positions;
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (board_[row][col].getNumber() == number && board_[row][col].isMatched()) {
                positions.push_back({row, col});
            }
        }
    }
    return positions;
}

std::vector<LineInfo> BingoBoard::getAllPossibleLines() const {
    std::vector<LineInfo> lines;
    
    // Horizontal lines
    for (int row = 0; row < BOARD_SIZE; ++row) {
        LineInfo line;
        line.name = "Row " + std::to_string(row + 1);
        line.multiplier = 2.0f;
        line.scoreBonus = 50;
        for (int col = 0; col < BOARD_SIZE; ++col) {
            line.positions.push_back({row, col});
        }
        lines.push_back(line);
    }
    
    // Vertical lines
    for (int col = 0; col < BOARD_SIZE; ++col) {
        LineInfo line;
        line.name = "Column " + std::to_string(col + 1);
        line.multiplier = 2.0f;
        line.scoreBonus = 50;
        for (int row = 0; row < BOARD_SIZE; ++row) {
            line.positions.push_back({row, col});
        }
        lines.push_back(line);
    }
    
    // Diagonal lines
    LineInfo diag1;
    diag1.name = "Diagonal (Top-Left to Bottom-Right)";
    diag1.multiplier = 3.0f;
    diag1.scoreBonus = 100;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        diag1.positions.push_back({i, i});
    }
    lines.push_back(diag1);
    
    LineInfo diag2;
    diag2.name = "Diagonal (Top-Right to Bottom-Left)";
    diag2.multiplier = 3.0f;
    diag2.scoreBonus = 100;
    for (int i = 0; i < BOARD_SIZE; ++i) {
        diag2.positions.push_back({i, BOARD_SIZE - 1 - i});
    }
    lines.push_back(diag2);
    
    // Four corners
    LineInfo corners;
    corners.name = "Four Corners";
    corners.multiplier = 4.0f;
    corners.scoreBonus = 200;
    corners.positions = {{0, 0}, {0, 4}, {4, 0}, {4, 4}};
    lines.push_back(corners);
    
    return lines;
}

bool BingoBoard::checkLine(const std::vector<std::pair<int, int>>& positions) const {
    for (const auto& pos : positions) {
        if (!board_[pos.first][pos.second].isMatched()) {
            return false;
        }
    }
    return true;
}

std::vector<LineInfo> BingoBoard::checkForNewLines() {
    std::vector<LineInfo> newLines;
    std::vector<LineInfo> allLines = getAllPossibleLines();
    
    for (const auto& line : allLines) {
        // Check if this line is already completed
        bool alreadyCompleted = false;
        for (const auto& completedLine : completedLines_) {
            if (completedLine.positions == line.positions) {
                alreadyCompleted = true;
                break;
            }
        }
        
        if (!alreadyCompleted && checkLine(line.positions)) {
            newLines.push_back(line);
        }
    }
    
    return newLines;
}

void BingoBoard::updateCompletedLines() {
    std::vector<LineInfo> newLines = checkForNewLines();
    completedLines_.insert(completedLines_.end(), newLines.begin(), newLines.end());
}

int BingoBoard::calculateScore() const {
    int baseScore = getMatchedCount() * baseScorePerCell_;
    float multiplier = calculateMultiplier();
    int lineBonus = 0;
    
    for (const auto& line : completedLines_) {
        lineBonus += line.scoreBonus;
    }
    
    return static_cast<int>(baseScore * multiplier) + lineBonus;
}

float BingoBoard::calculateMultiplier() const {
    float multiplier = 1.0f;
    for (const auto& line : completedLines_) {
        multiplier *= line.multiplier;
    }
    return multiplier;
}

bool BingoBoard::isBingo() const {
    return getMatchedCount() == BOARD_SIZE * BOARD_SIZE;
}

int BingoBoard::getMatchedCount() const {
    int count = 0;
    for (const auto& row : board_) {
        for (const auto& cell : row) {
            if (cell.isMatched()) {
                count++;
            }
        }
    }
    return count;
}

std::vector<std::pair<int, int>> BingoBoard::getEmptyCells() const {
    std::vector<std::pair<int, int>> empty;
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (!board_[row][col].isMatched()) {
                empty.push_back({row, col});
            }
        }
    }
    return empty;
}

void BingoBoard::printBoard() const {
    std::cout << "B  I  N  G  O\n";
    std::cout << "-------------\n";
    
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            const auto& cell = board_[row][col];
            if (cell.getType() == CellType::FREE) {
                std::cout << "XX ";
            } else if (cell.isMatched()) {
                std::cout << "[" << std::setw(2) << cell.getNumber() << "] ";
            } else {
                std::cout << std::setw(2) << cell.getNumber() << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "Score: " << totalScore_ << "\n";
}

std::string BingoBoard::getBoardString() const {
    std::stringstream ss;
    ss << "B  I  N  G  O\n";
    ss << "-------------\n";
    
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            const auto& cell = board_[row][col];
            if (cell.getType() == CellType::FREE) {
                ss << "XX ";
            } else if (cell.isMatched()) {
                ss << "[" << cell.getNumber() << "] ";
            } else {
                ss << cell.getNumber() << " ";
            }
        }
        ss << "\n";
    }
    ss << "Score: " << totalScore_;
    
    return ss.str();
}
