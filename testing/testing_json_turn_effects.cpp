#include "Game/BingoGame.h"
#include "Game/TurnManager.h"
#include <iostream>

void demonstrateJsonTurnEffects() {
    std::cout << "=== JSON-DRIVEN TURN EFFECTS DEMONSTRATION ===\n\n";
    
    // Create a simple TurnManager without full game initialization to avoid FloorManager issues
    TurnManager turnManager;
    BingoGame game;
    // Don't call initialize() to avoid FloorManager loading issues
    
    auto* turnManagerPtr = &turnManager;
    
    // Load JSON configuration
    std::cout << "1. Loading turn effect configurations from JSON:\n";
    bool configLoaded = turnManagerPtr->loadEffectConfigurations("config/turn_effects.json");
    if (!configLoaded) {
        std::cout << "Failed to load configuration, falling back to hardcoded effects\n";
        // Use the old static methods as fallback
        auto burnEffect = TurnManager::createBurnEffect(15, 3);
        turnManagerPtr->addEffect(burnEffect, &game);
        
        auto shieldEffect = TurnManager::createShieldEffect(30, 2);
        turnManagerPtr->addEffect(shieldEffect, &game);
        
        return;
    }
    
    std::cout << "Configuration loaded successfully!\n\n";
    
    std::cout << "2. Adding JSON-configured effects:\n";
    
    // Add burn effect with custom parameters
    std::map<std::string, double> burnParams = {{"damage_per_turn", 12}};
    turnManagerPtr->addEffect("burn", burnParams, "test_source");
    
    // Add shield effect
    std::map<std::string, double> shieldParams = {{"shield_amount", 40}};
    turnManagerPtr->addEffect("shield", shieldParams, "test_source");
    
    // Add blessing effect
    std::map<std::string, double> blessingParams = {{"score_multiplier", 2.0}};
    turnManagerPtr->addEffect("blessing", blessingParams, "test_source");
    
    // Add poison effect (stackable)
    std::map<std::string, double> poisonParams = {{"coin_loss_per_turn", 10}};
    turnManagerPtr->addEffect("poison", poisonParams, "test_source");
    turnManagerPtr->addEffect("poison", poisonParams, "test_source"); // Should stack
    
    std::cout << "\n3. Current effects status:\n";
    turnManagerPtr->printActiveEffects();
    std::cout << "\nSummary: " << turnManagerPtr->getEffectsSummary() << "\n\n";
    
    // Simulate turns to show effects in action
    std::cout << "4. Simulating turns to demonstrate JSON effects:\n";
    for (int i = 0; i < 6; ++i) {
        std::cout << "\n--- Turn " << (i + 1) << " ---\n";
        std::cout << "Player status before: Health=" << game.getPlayerShield() 
                  << ", Coins=" << game.getPlayerCoins() << std::endl;
        
        // Start turn to trigger turn start effects
        turnManagerPtr->startTurn(&game);
        
        std::cout << "Player status after effects: Health=" << game.getPlayerShield() 
                  << ", Coins=" << game.getPlayerCoins() << std::endl;
        
        // Draw a number for this turn (simulate game action)
        if (game.getTurnsRemaining() > 0) {
            bool drew = game.drawNumber();
            if (drew) {
                auto* numberDrawer = game.getNumberDrawer();
                if (numberDrawer->hasCurrentNumber()) {
                    std::cout << "Drew: " << numberDrawer->getCurrentNumberString() << "\n";
                }
            }
        } else {
            std::cout << "No turns remaining!\n";
        }
        
        // End turn to trigger turn end effects and process expiration
        turnManagerPtr->endTurn(&game);
        
        std::cout << "Active effects remaining: " << turnManagerPtr->getActiveEffectCount() << std::endl;
    }
    
    std::cout << "\n5. Testing effect removal:\n";
    turnManagerPtr->removeEffectsFromSource("test_source");
    std::cout << "Remaining effects: " << turnManagerPtr->getActiveEffectCount() << std::endl;
    
    std::cout << "\n6. JSON serialization test:\n";
    nlohmann::json serialized = turnManagerPtr->toJson();
    std::cout << "Serialized TurnManager: " << serialized.dump(2) << std::endl;
    
    std::cout << "\n=== JSON TURN EFFECTS DEMONSTRATION COMPLETE ===\n";
}

int main() {
    demonstrateJsonTurnEffects();
    return 0;
}
