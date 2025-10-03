#include "Game/BingoGame.h"
#include "Game/NumberDrawer.h"
#include <iostream>

int main() {
    std::cout << "Testing Number Pool Status with enhancer effects...\n";
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    // Simulate enhancer effects by manually modifying number pool
    auto* drawer = game.getNumberDrawer();
    
    std::cout << "\n=== INITIAL STATE ===\n";
    std::cout << game.getNumberPoolStatus();
    
    // Test removing a number (like an enhancer effect)
    drawer->removeNumber(50);
    std::cout << "\n=== AFTER SIMULATING 'NumberEraser' ENHANCER (removed 50) ===\n";
    std::cout << game.getNumberPoolStatus();
    
    // Test adding a duplicate number (like NumberDuplicator enhancer)
    drawer->addNumber(25);
    drawer->addNumber(25); // Try to add duplicate
    std::cout << "\n=== AFTER SIMULATING 'NumberDuplicator' ENHANCER (tried to add 25 twice) ===\n";
    std::cout << game.getNumberPoolStatus();
    
    // Draw some numbers to test the warning system
    std::cout << "\n=== DRAWING MANY NUMBERS TO TEST LOW POOL WARNING ===\n";
    for (int i = 0; i < 65; i++) {  // Draw most numbers
        if (drawer->getRemainingCount() > 0) {
            game.drawNumber();
        }
    }
    std::cout << game.getNumberPoolStatus();
    
    // Try to exhaust the pool
    std::cout << "\n=== EXHAUSTING THE POOL ===\n";
    while (drawer->getRemainingCount() > 0) {
        game.drawNumber();
    }
    std::cout << game.getNumberPoolStatus();
    
    std::cout << "\nEnhancer effects test completed!\n";
    return 0;
}
