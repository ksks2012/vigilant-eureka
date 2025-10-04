#include "Game/BingoGame.h"
#include "Game/NumberDrawer.h"
#include <iostream>

int main() {
    std::cout << "Testing floor board and number pool inheritance...\n";
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    std::cout << "\n=== FLOOR " << game.getCurrentFloor() << " INITIAL STATE ===\n";
    std::cout << "Available numbers: " << game.getRemainingNumbersCount() << "/75\n";
    std::cout << "Drawn numbers: " << game.getDrawnNumbersCount() << "\n";
    
    // Simulate gameplay through stages
    int totalDraws = 0;
    int stageCount = 1;
    
    while (game.getGameState() == GameState::PLAYING && totalDraws < 50) {
        // Draw a few numbers per stage simulation
        for (int i = 0; i < 5 && game.getGameState() == GameState::PLAYING; i++) {
            if (game.drawNumber()) {
                totalDraws++;
            } else {
                break; // No more numbers
            }
        }
        
        if (game.getGameState() != GameState::PLAYING) {
            break;
        }
        
        // Print current state
        std::cout << "\n--- After Stage " << stageCount << " (Drew " << totalDraws << " total) ---\n";
        std::cout << "Floor: " << game.getCurrentFloor() << "\n";
        std::cout << "Score: " << game.getCurrentScore() << "\n";
        std::cout << "Available numbers: " << game.getRemainingNumbersCount() << "/75\n";
        std::cout << "Drawn numbers: " << game.getDrawnNumbersCount() << "\n";
        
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
        std::cout << "Matched cells on board: " << matchedCells << "/24\n";
        
        stageCount++;
        
        // Prevent infinite loop
        if (stageCount > 10) break;
    }
    
    std::cout << "\nTest completed!\n";
    std::cout << "Final state - Floor: " << game.getCurrentFloor() 
              << ", Score: " << game.getCurrentScore() << "\n";
    
    return 0;
}
