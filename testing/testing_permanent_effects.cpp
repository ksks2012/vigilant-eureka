#include <iostream>
#include "Game/TurnManager.h"
#include "Game/BingoGame.h"

void testPermanentEffects() {
    std::cout << "=== PERMANENT EFFECTS TEST ===" << std::endl;
    
    // Create minimal game instance for testing
    BingoGame game;
    
    // Create TurnManager and load JSON configs
    auto turnManager = std::make_unique<TurnManager>();
    bool configLoaded = turnManager->loadEffectConfigurations("config/turn_effects.json");
    
    if (!configLoaded) {
        std::cout << "Failed to load config, cannot test permanent effects" << std::endl;
        return;
    }
    
    std::cout << "\n1. Adding permanent relic blessing effect:" << std::endl;
    std::map<std::string, double> relicParams = {{"score_multiplier", 2.0}};
    turnManager->addEffect("relic_blessing", relicParams, "legendary_relic");
    
    std::cout << "\n2. Adding temporary burn effect for comparison:" << std::endl;
    std::map<std::string, double> burnParams = {{"damage_per_turn", 5}};
    turnManager->addEffect("burn", burnParams, "test_source");
    
    std::cout << "\n3. Initial effects status:" << std::endl;
    turnManager->printActiveEffects();
    
    // Simulate many turns to test permanence
    std::cout << "\n4. Simulating 10 turns to test permanence:" << std::endl;
    for (int turn = 1; turn <= 10; ++turn) {
        std::cout << "\n--- Turn " << turn << " ---" << std::endl;
        std::cout << "Before turn: " << turnManager->getActiveEffectCount() << " effects active" << std::endl;
        
        turnManager->startTurn(&game);
        turnManager->endTurn(&game);
        
        std::cout << "After turn: " << turnManager->getActiveEffectCount() << " effects active" << std::endl;
        
        // Show remaining effects every few turns
        if (turn % 3 == 0 || turn >= 8) {
            std::cout << "Current effects:" << std::endl;
            turnManager->printActiveEffects();
        }
    }
    
    std::cout << "\n5. Final verification - permanent effects should still be active:" << std::endl;
    auto remainingEffects = turnManager->getActiveEffects();
    for (const auto& effect : remainingEffects) {
        std::cout << "Effect: " << effect.name << " (duration: " << effect.duration 
                  << ", turns remaining: " << effect.turnsRemaining 
                  << ", permanent: " << (effect.isPermanent() ? "YES" : "NO") << ")" << std::endl;
    }
    
    std::cout << "\n=== PERMANENT EFFECTS TEST COMPLETE ===" << std::endl;
}

int main() {
    testPermanentEffects();
    return 0;
}
