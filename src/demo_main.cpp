#include <iostream>
#include <memory>
#include "Game/BingoGame.h"

void demonstrateGame() {
    std::cout << "=== SIMPLIFIED BINGO GAME DEMONSTRATION ===\n\n";
    
    // Create and initialize game
    auto game = std::make_shared<BingoGame>();
    game->initialize();
    game->startNewGame();
    
    std::cout << "1. Initial Game State:\n";
    std::cout << game->getGameStateString() << "\n\n";
    
    // Show starting enhancers
    std::cout << "2. Starting Enhancers:\n";
    game->getEnhancerManager()->printEnhancers();
    std::cout << "\n";
    
    // Add more enhancers to demonstrate
    std::cout << "3. Adding more enhancers:\n";
    auto multiplierMirror = game->getEnhancerManager()->createEnhancer("MultiplierMirror");
    auto wildCard = game->getEnhancerManager()->createEnhancer("WildCard");
    
    if (multiplierMirror) {
        game->addEnhancer(multiplierMirror);
        std::cout << "Added: " << multiplierMirror->getName() << "\n";
    }
    if (wildCard) {
        game->addEnhancer(wildCard);
        std::cout << "Added: " << wildCard->getName() << "\n";
    }
    std::cout << "\n";
    
    game->getEnhancerManager()->printEnhancers();
    std::cout << "\n";
    
    // Draw some numbers and show the progression
    std::cout << "4. Drawing numbers and showing game progression:\n\n";
    
    for (int turn = 1; turn <= 5; ++turn) {
        std::cout << "--- Turn " << turn << " ---\n";
        
        if (game->getTurnsRemaining() > 0) {
            game->drawNumber();
            
            auto numberDrawer = game->getNumberDrawer();
            if (numberDrawer->hasCurrentNumber()) {
                std::cout << "Drew: " << numberDrawer->getCurrentNumberString() << "\n";
            }
            
            std::cout << "Score: " << game->getCurrentScore() << "\n";
            std::cout << "Matched cells: " << game->getPlayerBoard()->getMatchedCount() << "/25\n";
            
            // Show any completed lines
            auto completedLines = game->getPlayerBoard()->getCompletedLines();
            if (!completedLines.empty()) {
                std::cout << "Completed lines: " << completedLines.size() << "\n";
                for (const auto& line : completedLines) {
                    std::cout << "  - " << line.name << " (x" << line.multiplier << ", +" << line.scoreBonus << " pts)\n";
                }
            }
            
            std::cout << "\n";
        } else {
            std::cout << "No turns remaining!\n";
            break;
        }
    }
    
    // Show final board state
    std::cout << "5. Final Board State:\n";
    std::cout << game->getPlayerBoard()->getBoardString() << "\n\n";
    
    // Demonstrate enhancer effects
    std::cout << "6. Demonstrating Enhancer System:\n";
    auto enhancerManager = game->getEnhancerManager();
    
    // Show different enhancer types
    std::vector<std::string> enhancerNames = {
        "GoldCoin", "DoubleCell", "LineGem", "ScoreBomb"
    };
    
    for (const auto& enhancerName : enhancerNames) {
        auto enhancer = enhancerManager->createEnhancer(enhancerName);
        if (enhancer) {
            std::cout << "Enhancer: " << enhancer->getName() << "\n";
            std::cout << "  Type: " << static_cast<int>(enhancer->getType()) << "\n";
            std::cout << "  Rarity: " << static_cast<int>(enhancer->getRarity()) << "\n";
            std::cout << "  Effect: " << enhancer->getEffectDescription() << "\n";
            std::cout << "  Description: " << enhancer->getDescription() << "\n";
            std::cout << "  Cost: " << enhancer->getCost() << "\n\n";
        }
    }
    
    // Show scoring system
    std::cout << "7. Simplified Scoring System:\n";
    std::cout << "Current Score: " << game->getCurrentScore() << "\n";
    std::cout << "Base Score per Cell: 10 points (enhanced by enhancers)\n";
    std::cout << "Line completions provide multipliers and bonuses\n";
    std::cout << "Enhancers can boost all aspects of scoring!\n\n";
    
    // Show enhancer capacity
    std::cout << "8. Enhancer Management:\n";
    std::cout << "Current Enhancers: " << enhancerManager->getEnhancerCount() << "/5\n";
    std::cout << "Total Value: " << enhancerManager->getTotalValue() << " cost\n";
    std::cout << "Can add more: " << (enhancerManager->canAddEnhancer() ? "Yes" : "No") << "\n\n";
    
    std::cout << "=== SIMPLIFIED BINGO DEMONSTRATION COMPLETE ===\n";
    std::cout << "This simplified version demonstrates:\n";
    std::cout << "✓ 5x5 Bingo board with random number generation\n";
    std::cout << "✓ Number drawing system (B-I-N-G-O columns)\n";
    std::cout << "✓ Line detection and scoring\n";
    std::cout << "✓ Balatro-style enhancer system (10 enhancer types)\n";
    std::cout << "✓ Enhanced scoring through multiple enhancers (max 5)\n";
    std::cout << "✓ Board item placement\n";
    std::cout << "✓ Room system with different types\n";
    std::cout << "✓ Turn-based gameplay\n";
    std::cout << "✓ Score-based challenge system (simplified from combat)\n";
    std::cout << "✓ Game state management\n\n";
    
    std::cout << "This simplified design focuses on:\n";
    std::cout << "- Core bingo mechanics with enhanced scoring\n";
    std::cout << "- Balatro-inspired enhancer system\n";
    std::cout << "- Strategic enhancer collection and management\n";
    std::cout << "- Simplified progression without complex combat\n";
    std::cout << "- Engaging score-based challenges\n";
}

int main() {
    demonstrateGame();
    return 0;
}
