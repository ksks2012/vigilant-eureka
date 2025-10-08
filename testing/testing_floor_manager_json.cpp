#include <iostream>
#include "Game/FloorManager.h"

void testFloorManagerJsonLoading() {
    std::cout << "=== FLOOR MANAGER JSON LOADING TEST ===" << std::endl;
    
    FloorManager floorManager;
    
    // Test loading floors configuration
    std::cout << "\n1. Loading floors configuration..." << std::endl;
    bool configLoaded = floorManager.loadFloorsConfig("config/floors_config.json");
    
    if (configLoaded) {
        std::cout << "✅ Floors configuration loaded successfully!" << std::endl;
        
        // Test basic floor data access
        std::cout << "\n2. Testing floor data access..." << std::endl;
        
        bool floorStarted = floorManager.startFloor(1);
        if (floorStarted) {
            std::cout << "✅ Floor 1 started successfully!" << std::endl;
            
            const auto* currentFloor = floorManager.getCurrentFloor();
            const auto* currentStage = floorManager.getCurrentStage();
            
            if (currentFloor && currentStage) {
                std::cout << "Floor: " << currentFloor->name << std::endl;
                std::cout << "Stage: " << currentStage->name << std::endl;
                std::cout << "Description: " << currentStage->description << std::endl;
                std::cout << "Score requirement: " << currentStage->victoryConditions.scoreRequirement << std::endl;
                std::cout << "Turn limit: " << currentStage->victoryConditions.turnsLimit << std::endl;
                std::cout << "Rewards - Score bonus: " << currentStage->rewards.scoreBonus << std::endl;
                std::cout << "Rewards - Health bonus: " << currentStage->rewards.healthBonus << std::endl;
                std::cout << "Rewards - Relics/Enhancers count: " << currentStage->rewards.relics.size() << std::endl;
                
                // Test stage advancement
                std::cout << "\n3. Testing stage advancement..." << std::endl;
                bool stageCompleted = floorManager.completeCurrentStage();
                if (stageCompleted) {
                    std::cout << "✅ Stage completion successful!" << std::endl;
                }
                
                bool advanced = floorManager.advanceToNextStage();
                if (advanced) {
                    std::cout << "✅ Advanced to next stage!" << std::endl;
                    std::cout << "Progress: " << floorManager.getProgressString() << std::endl;
                } else {
                    std::cout << "❌ Failed to advance to next stage" << std::endl;
                }
            } else {
                std::cout << "❌ Failed to get current floor/stage data" << std::endl;
            }
        } else {
            std::cout << "❌ Failed to start floor 1" << std::endl;
        }
    } else {
        std::cout << "❌ Failed to load floors configuration!" << std::endl;
    }
    
    std::cout << "\n=== FLOOR MANAGER TEST COMPLETE ===" << std::endl;
}

int main() {
    testFloorManagerJsonLoading();
    return 0;
}
