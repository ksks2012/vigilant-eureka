#include "Game/EnhancedBingoGame.h"
#include <iostream>
#include <memory>

void demonstratePhase2Features() {
    std::cout << "=== PHASE 2 RELIC/CARD SYSTEM DEMONSTRATION ===\n\n";
    
    // Create enhanced game
    auto game = std::make_unique<EnhancedBingoGame>();
    
    // Initialize base game
    // Initialize Phase 2
    
    // Enable Phase 2 features
    std::cout << "1. Enabling Phase 2 features...\n";
    game->enablePhase2(true);
    
    // Show Phase 2 status
    game->printPhase2Status();
    
    // Demonstrate enhanced relics
    std::cout << "2. Creating enhanced relics from JSON templates...\n";
    auto itemFactory = game->getItemFactory();
    
    if (itemFactory) {
        // Create different types of enhanced relics
        auto goldenMultiplier = itemFactory->createRelic("golden_multiplier");
        auto luckyCharm = itemFactory->createRelic("lucky_charm");
        auto burningRelic = itemFactory->createRelic("burning_relic");
        auto comboMaster = itemFactory->createRelic("combo_master");
        
        if (goldenMultiplier) {
            game->addEnhancedRelic(goldenMultiplier);
            std::cout << "Added: " << goldenMultiplier->getName() << "\n";
        }
        
        if (luckyCharm) {
            game->addEnhancedRelic(luckyCharm);
            std::cout << "Added: " << luckyCharm->getName() << "\n";
        }
        
        if (burningRelic) {
            game->addEnhancedRelic(burningRelic);
            std::cout << "Added: " << burningRelic->getName() << "\n";
        }
        
        if (comboMaster) {
            game->addEnhancedRelic(comboMaster);
            std::cout << "Added: " << comboMaster->getName() << "\n";
        }
    }
    
    std::cout << "\n3. Creating cards from JSON templates...\n";
    if (itemFactory) {
        auto instantLine = itemFactory->createCard("instant_line");
        auto doubleDraw = itemFactory->createCard("double_draw");
        auto scoreBurst = itemFactory->createCard("score_burst");
        
        if (instantLine) {
            game->addCardToHand(instantLine);
            std::cout << "Added to hand: " << instantLine->getName() << "\n";
        }
        
        if (doubleDraw) {
            game->addCardToHand(doubleDraw);
            std::cout << "Added to hand: " << doubleDraw->getName() << "\n";
        }
        
        if (scoreBurst) {
            game->addCardToHand(scoreBurst);
            std::cout << "Added to hand: " << scoreBurst->getName() << "\n";
        }
    }
    
    // Show all items
    std::cout << "\n4. Current items status:\n";
    game->printAllItems();
    
    // Demonstrate trigger system
    std::cout << "5. Testing trigger system with game events...\n";
    
    std::cout << "\n--- Simulating turn start ---\n";
    auto triggerSystem = game->getTriggerSystem();
    if (triggerSystem) {
        TriggerContext context;
        context.eventType = "on_turn_start";
        context.setNumeric("current_turn", 1);
        game->fireEvent("on_turn_start", context);
    }
    
    std::cout << "\n--- Simulating cell match ---\n";
    if (triggerSystem) {
        TriggerContext context;
        context.eventType = "on_cell_matched";
        context.setNumeric("base_score", 15);
        context.setNumeric("cell_row", 1);
        context.setNumeric("cell_col", 2);
        game->fireEvent("on_cell_matched", context);
    }
    
    std::cout << "\n--- Simulating line completion ---\n";
    if (triggerSystem) {
        TriggerContext context;
        context.eventType = "on_line_completed";
        context.setNumeric("multiplier", 1.0);
        context.setString("line_type", "horizontal");
        game->fireEvent("on_line_completed", context);
    }
    
    // Demonstrate card usage
    std::cout << "\n6. Testing card usage...\n";
    auto cardManager = game->getCardManager();
    if (cardManager && cardManager->getHandSize() > 0) {
        std::cout << "Using first card in hand...\n";
        bool cardUsed = game->useCard(0);
        std::cout << "Card used successfully: " << (cardUsed ? "Yes" : "No") << "\n";
        
        // Show hand after card usage
        cardManager->printHand();
    }
    
    // Demonstrate enhanced shop
    std::cout << "\n7. Enhanced shop demonstration...\n";
    game->setPlayerCoins(500); // Give player coins for shopping
    game->showEnhancedShop();
    
    // Final status
    std::cout << "8. Final Phase 2 status:\n";
    game->printPhase2Status();
    
    std::cout << "\n=== PHASE 2 DEMONSTRATION COMPLETE ===\n";
}

int main() {
    try {
        demonstratePhase2Features();
    } catch (const std::exception& e) {
        std::cerr << "Error during Phase 2 demonstration: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
