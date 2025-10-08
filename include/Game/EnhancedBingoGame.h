#pragma once

#include "BingoGame.h"
#include "Items/TriggerSystem.h"
#include "Items/EnhancedRelicManager.h"
#include "Items/CardManager.h"
#include <memory>

/**
 * Enhanced BingoGame with Phase 2 features
 * Integrates trigger system, enhanced relics, and cards
 */
class EnhancedBingoGame : public BingoGame {
private:
    // Phase 2 systems
    std::shared_ptr<TriggerSystem> triggerSystem_;
    std::shared_ptr<ItemFactory> itemFactory_;
    std::unique_ptr<EnhancedRelicManager> enhancedRelicManager_;
    std::unique_ptr<CardManager> cardManager_;
    
    // Enhanced game state
    bool phase2Enabled_;
    
public:
    EnhancedBingoGame();
    ~EnhancedBingoGame() = default;
    
    // Phase 2 initialization
    void initializePhase2();
    void enablePhase2(bool enabled = true);
    bool isPhase2Enabled() const { return phase2Enabled_; }
    
    // Enhanced system getters
    TriggerSystem* getTriggerSystem() const { return triggerSystem_.get(); }
    ItemFactory* getItemFactory() const { return itemFactory_.get(); }
    EnhancedRelicManager* getEnhancedRelicManager() const { return enhancedRelicManager_.get(); }
    CardManager* getCardManager() const { return cardManager_.get(); }
    
    // Enhanced game actions that fire triggers (shadows base class methods)
    bool drawNumber();
    bool processNumberMatch(int number);
    void nextTurn();
    void addScore(int points);
    void spendCoins(int amount);
    void gainCoins(int amount);
    void addShield(int amount);
    
    // Enhanced relic management
    bool addEnhancedRelic(std::shared_ptr<EnhancedRelic> relic);
    bool removeEnhancedRelic(size_t index);
    
    // Card management
    bool addCardToHand(std::shared_ptr<GameCard> card);
    bool useCard(size_t handIndex);
    void drawCardFromDeck();
    
    // Shop system for Phase 2 items
    void showEnhancedShop();
    std::vector<std::shared_ptr<EnhancedRelic>> generateEnhancedRelicShop(int count = 3);
    std::vector<std::shared_ptr<GameCard>> generateCardShop(int count = 3);
    
    // Trigger event helpers
    void fireEvent(const std::string& eventType, const TriggerContext& context);
    TriggerContext createBasicContext(const std::string& eventType) const;
    
    // Enhanced save/load
    bool saveEnhancedGame(const std::string& filename = "enhanced_save.json");
    bool loadEnhancedGame(const std::string& filename = "enhanced_save.json");
    
    // Utility
    void printPhase2Status() const;
    void printAllItems() const;
    
private:
    void setupTriggerEvents();
    void fireCellMatchedEvent(int score, int cellRow, int cellCol);
    void fireLineCompletedEvent(float multiplier, const std::string& lineType);
    void fireTurnStartEvent();
    void fireTurnEndEvent();
    void fireScoreGainedEvent(int points);
};
