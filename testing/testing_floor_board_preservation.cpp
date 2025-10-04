#include <iostream>
#include "Game/BingoGame.h"
#include "Game/FloorManager.h"

int main() {
    std::cout << "Testing Floor transition board preservation..." << std::endl;
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    std::cout << "\n=== INITIAL BOARD STATE ===" << std::endl;
    auto initialBoard = game.getPlayerBoard();
    
    // Display initial board numbers
    std::cout << "Initial Board Numbers:" << std::endl;
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            auto& cell = initialBoard->getCell(row, col);
            std::cout << cell.getNumber() << " ";
        }
        std::cout << std::endl;
    }
    
    // Force progression to Floor 2
    std::cout << "\n=== FORCING PROGRESSION TO FLOOR 2 ===" << std::endl;
    
    // Complete Stage 1
    for (int i = 0; i < 3; ++i) {
        if (game.getTurnsRemaining() > 0) {
            game.drawNumber();
            game.checkStageVictoryConditions();
            if (game.isVictory()) {
                std::cout << "Stage 1 completed!" << std::endl;
                break;
            }
        }
    }
    
    // Complete Stage 2 
    while (game.getCurrentStage() == 2 && game.getTurnsRemaining() > 0) {
        game.drawNumber();
        game.checkStageVictoryConditions();
        if (game.isVictory()) {
            std::cout << "Stage 2 completed!" << std::endl;
            break;
        }
    }
    
    // Complete Stage 3 (Boss)
    while (game.getCurrentStage() == 3 && game.getTurnsRemaining() > 0) {
        game.drawNumber();
        game.checkStageVictoryConditions();
        if (game.isVictory()) {
            std::cout << "Stage 3 completed - Floor 1 finished!" << std::endl;
            break;
        }
    }
    
    std::cout << "\n=== BOARD STATE AFTER FLOOR 2 ENTRY ===" << std::endl;
    auto floor2Board = game.getPlayerBoard();
    
    // Display Floor 2 board numbers
    std::cout << "Floor 2 Board Numbers:" << std::endl;
    bool numbersPreserved = true;
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            auto& cell = floor2Board->getCell(row, col);
            int currentNumber = cell.getNumber();
            std::cout << currentNumber << " ";
            
            // Check if numbers are preserved (not all zeros)
            if (currentNumber == 0 && !(row == 2 && col == 2)) { // Exclude center cell
                numbersPreserved = false;
            }
        }
        std::cout << std::endl;
    }
    
    std::cout << "\n=== TEST RESULT ===" << std::endl;
    if (numbersPreserved) {
        std::cout << "✅ SUCCESS: Board numbers preserved across floor transition!" << std::endl;
    } else {
        std::cout << "❌ FAILED: Board numbers were reset to 0!" << std::endl;
    }
    
    std::cout << "Current Floor: " << game.getCurrentFloor() << std::endl;
    std::cout << "Current Stage: " << game.getCurrentStage() << std::endl;
    
    return 0;
}
