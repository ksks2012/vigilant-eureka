#include "Game/BingoGame.h"
#include "Game/FloorManager.h"
#include <iostream>

int main() {
    std::cout << "Testing Floor transition and display issues...\n";
    
    BingoGame game;
    game.initialize();
    game.startNewGame();
    
    auto* floorManager = game.getFloorManager();
    
    std::cout << "\n=== INITIAL FLOOR INFORMATION ===\n";
    std::cout << "Current Floor ID: " << game.getCurrentFloor() << "\n";
    std::cout << "FloorManager Floor ID: " << floorManager->getCurrentFloorId() << "\n";
    std::cout << "FloorManager Stage ID: " << floorManager->getCurrentStageId() << "\n";
    
    if (floorManager->getCurrentFloor()) {
        std::cout << "Floor Name: " << floorManager->getCurrentFloor()->name << "\n";
    }
    if (floorManager->getCurrentStage()) {
        std::cout << "Stage Name: " << floorManager->getCurrentStage()->name << "\n";
    }
    
    // Force complete Floor 1 by adding massive score
    std::cout << "\n=== FORCING FLOOR 1 COMPLETION ===\n";
    game.addScore(2000); // Should be enough to complete all stages
    
    // Try to trigger multiple stage completions
    for (int i = 0; i < 10; i++) {
        if (game.drawNumber()) {
            std::cout << "Draw " << (i+1) << " - Floor: " << game.getCurrentFloor() 
                      << ", FM Floor: " << floorManager->getCurrentFloorId()
                      << ", FM Stage: " << floorManager->getCurrentStageId() << "\n";
            
            if (floorManager->getCurrentFloor()) {
                std::cout << "  Current Floor Name: " << floorManager->getCurrentFloor()->name << "\n";
            }
            if (floorManager->getCurrentStage()) {
                std::cout << "  Current Stage Name: " << floorManager->getCurrentStage()->name << "\n";
            }
            
            // Check if we've moved to Floor 2
            if (game.getCurrentFloor() >= 2) {
                std::cout << "  *** REACHED FLOOR 2! ***\n";
                break;
            }
        } else {
            std::cout << "No more numbers to draw\n";
            break;
        }
    }
    
    std::cout << "\n=== FINAL STATE CHECK ===\n";
    std::cout << "BingoGame Current Floor: " << game.getCurrentFloor() << "\n";
    std::cout << "FloorManager Floor ID: " << floorManager->getCurrentFloorId() << "\n";
    std::cout << "FloorManager Stage ID: " << floorManager->getCurrentStageId() << "\n";
    
    if (floorManager->getCurrentFloor()) {
        std::cout << "Final Floor Name: " << floorManager->getCurrentFloor()->name << "\n";
    }
    if (floorManager->getCurrentStage()) {
        std::cout << "Final Stage Name: " << floorManager->getCurrentStage()->name << "\n";
    }
    
    // Test display format suggestion
    std::cout << "\n=== SUGGESTED DISPLAY FORMAT ===\n";
    std::cout << "Format: " << floorManager->getCurrentFloorId() << "-" << floorManager->getCurrentStageId() << "\n";
    if (floorManager->getCurrentFloor() && floorManager->getCurrentStage()) {
        std::cout << "Full: Floor " << floorManager->getCurrentFloorId() << "-" << floorManager->getCurrentStageId() 
                  << " (" << floorManager->getCurrentFloor()->name << " - " << floorManager->getCurrentStage()->name << ")\n";
    }
    
    return 0;
}
