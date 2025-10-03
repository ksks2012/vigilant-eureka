#include "Game/BingoGame.h"
#include <iostream>

int main() {
    std::cout << "Testing Number Pool Status functionality...\n";
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    // Test initial state
    std::cout << "\n=== INITIAL STATE ===\n";
    std::cout << game.getNumberPoolStatus();
    
    // Draw a few numbers
    std::cout << "\n=== AFTER DRAWING 5 NUMBERS ===\n";
    for (int i = 0; i < 5; i++) {
        game.drawNumber();
    }
    std::cout << game.getNumberPoolStatus();
    
    // Draw more numbers
    std::cout << "\n=== AFTER DRAWING 10 MORE NUMBERS ===\n";
    for (int i = 0; i < 10; i++) {
        game.drawNumber();
    }
    std::cout << game.getNumberPoolStatus();
    
    std::cout << "\nTest completed successfully!\n";
    return 0;
}
