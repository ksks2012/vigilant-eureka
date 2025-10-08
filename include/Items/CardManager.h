#pragma once

#include "Items/TriggerSystem.h"
#include <vector>
#include <memory>
#include <string>
#include <map>

/**
 * Card Manager for handling game cards
 * Cards are consumable items with limited uses
 */
class CardManager {
private:
    static const size_t MAX_HAND_SIZE = 7;
    static const size_t MAX_DECK_SIZE = 30;
    
    std::vector<std::shared_ptr<GameCard>> hand_;
    std::vector<std::shared_ptr<GameCard>> deck_;
    std::vector<std::shared_ptr<GameCard>> discardPile_;
    std::shared_ptr<ItemFactory> itemFactory_;
    std::shared_ptr<TriggerSystem> triggerSystem_;
    
public:
    CardManager();
    ~CardManager() = default;
    
    // Initialization
    void setItemFactory(std::shared_ptr<ItemFactory> factory);
    void setTriggerSystem(std::shared_ptr<TriggerSystem> triggerSystem);
    
    // Hand management
    bool addCardToHand(std::shared_ptr<GameCard> card);
    void removeCardFromHand(size_t index);
    const std::vector<std::shared_ptr<GameCard>>& getHand() const { return hand_; }
    size_t getHandSize() const { return hand_.size(); }
    size_t getMaxHandSize() const { return MAX_HAND_SIZE; }
    bool isHandFull() const { return hand_.size() >= MAX_HAND_SIZE; }
    
    // Deck management
    bool addCardToDeck(std::shared_ptr<GameCard> card);
    void shuffleDeck();
    std::shared_ptr<GameCard> drawCard();
    size_t getDeckSize() const { return deck_.size(); }
    
    // Card usage
    bool useCard(size_t handIndex, BingoGame* game);
    bool canUseCard(size_t handIndex) const;
    
    // Discard pile
    void discardCard(std::shared_ptr<GameCard> card);
    void reshuffleDiscardIntoDeck();
    size_t getDiscardPileSize() const { return discardPile_.size(); }
    
    // Card creation and shop
    std::shared_ptr<GameCard> createCard(const std::string& templateId);
    std::vector<std::shared_ptr<GameCard>> generateShopCards(int count = 3);
    
    // Utility
    void printHand() const;
    void printDeck() const;
    void clearAll();
    
    // JSON serialization
    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json& json);
};
