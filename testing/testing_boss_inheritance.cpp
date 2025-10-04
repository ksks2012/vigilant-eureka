#include "Game/BingoGame.h"
#include "Game/NumberDrawer.h"
#include <iostream>

int main() {
    std::cout << "Testing board persistence through BOSS stages...\n";
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    // Force advance to stage 2 to accumulate some state
    std::cout << "\n=== FORCING STAGE COMPLETION FOR TESTING ===\n";
    
    // Add enough score to complete stage 1
    game.addScore(100);  // This should trigger stage advancement
    
    std::cout << "Score after boost: " << game.getCurrentScore() << "\n";
    std::cout << "Available numbers: " << game.getRemainingNumbersCount() << "/75\n";
    
    // Draw some numbers to create state
    for (int i = 0; i < 8; i++) {
        if (game.drawNumber()) {
            std::cout << "Drew number " << (i+1) << ", Available: " 
                      << game.getRemainingNumbersCount() << "/75\n";
        }
    }
    
    // Check board state
    auto* board = game.getPlayerBoard();
    int matchedCells = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (r == 2 && c == 2) continue; // Skip free space
            if (board->getCell(r, c).isMatched()) {
                matchedCells++;
            }
        }
    }
    std::cout << "Matched cells: " << matchedCells << "/24\n";
    
    // Add more score to trigger more stage transitions
    game.addScore(400);  // Should trigger stage 2 completion
    std::cout << "After second boost, Score: " << game.getCurrentScore() << "\n";
    
    // Draw more numbers
    for (int i = 0; i < 5; i++) {
        if (game.drawNumber()) {
            std::cout << "Additional draw " << (i+1) << ", Available: " 
                      << game.getRemainingNumbersCount() << "/75\n";
        }
    }
    
    // Final state check
    matchedCells = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (r == 2 && c == 2) continue;
            if (board->getCell(r, c).isMatched()) {
                matchedCells++;
            }
        }
    }
    
    std::cout << "\n=== FINAL TEST RESULTS ===\n";
    std::cout << "Final Score: " << game.getCurrentScore() << "\n";
    std::cout << "Final Floor: " << game.getCurrentFloor() << "\n";
    std::cout << "Available numbers: " << game.getRemainingNumbersCount() << "/75\n";
    std::cout << "Drawn numbers: " << game.getDrawnNumbersCount() << "\n";
    std::cout << "Matched cells: " << matchedCells << "/24\n";
    
    return 0;
}
