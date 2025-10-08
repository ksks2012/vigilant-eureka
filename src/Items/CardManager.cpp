#include "Items/CardManager.h"
#include "Game/BingoGame.h"
#include <iostream>
#include <algorithm>
#include <random>

CardManager::CardManager() {
    hand_.reserve(MAX_HAND_SIZE);
    deck_.reserve(MAX_DECK_SIZE);
}

void CardManager::setItemFactory(std::shared_ptr<ItemFactory> factory) {
    itemFactory_ = factory;
}

void CardManager::setTriggerSystem(std::shared_ptr<TriggerSystem> triggerSystem) {
    triggerSystem_ = triggerSystem;
}

bool CardManager::addCardToHand(std::shared_ptr<GameCard> card) {
    if (!card || isHandFull()) {
        return false;
    }
    
    hand_.push_back(card);
    
    // Register card with trigger system
    if (triggerSystem_) {
        triggerSystem_->registerItem(card);
    }
    
    std::cout << "Added card to hand: " << card->getName() << std::endl;
    return true;
}

void CardManager::removeCardFromHand(size_t index) {
    if (index >= hand_.size()) {
        return;
    }
    
    auto card = hand_[index];
    
    // Unregister from trigger system
    if (triggerSystem_) {
        triggerSystem_->unregisterItem(card);
    }
    
    std::cout << "Removed card from hand: " << card->getName() << std::endl;
    hand_.erase(hand_.begin() + index);
}

bool CardManager::addCardToDeck(std::shared_ptr<GameCard> card) {
    if (!card || deck_.size() >= MAX_DECK_SIZE) {
        return false;
    }
    
    deck_.push_back(card);
    return true;
}

void CardManager::shuffleDeck() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(deck_.begin(), deck_.end(), g);
    std::cout << "Deck shuffled (" << deck_.size() << " cards)" << std::endl;
}

std::shared_ptr<GameCard> CardManager::drawCard() {
    if (deck_.empty()) {
        // Try to reshuffle discard pile
        if (!discardPile_.empty()) {
            std::cout << "Deck empty, reshuffling discard pile..." << std::endl;
            reshuffleDiscardIntoDeck();
        }
        
        if (deck_.empty()) {
            std::cout << "No cards available to draw" << std::endl;
            return nullptr;
        }
    }
    
    auto card = deck_.back();
    deck_.pop_back();
    
    std::cout << "Drew card: " << card->getName() << std::endl;
    return card;
}

bool CardManager::useCard(size_t handIndex, BingoGame* game) {
    if (!canUseCard(handIndex) || !game) {
        return false;
    }
    
    auto card = hand_[handIndex];
    
    // Create trigger context for card usage
    TriggerContext context;
    context.eventType = "on_use";
    context.setString("card_id", card->getId());
    context.setString("card_name", card->getName());
    
    // Execute the card's trigger
    card->executeTrigger("on_use", context, game);
    
    // Remove card from hand if it's consumed
    if (card->isConsumed()) {
        discardCard(card);
        removeCardFromHand(handIndex);
    }
    
    return true;
}

bool CardManager::canUseCard(size_t handIndex) const {
    if (handIndex >= hand_.size()) {
        return false;
    }
    
    return hand_[handIndex]->canUse();
}

void CardManager::discardCard(std::shared_ptr<GameCard> card) {
    if (card) {
        discardPile_.push_back(card);
        std::cout << "Discarded card: " << card->getName() << std::endl;
    }
}

void CardManager::reshuffleDiscardIntoDeck() {
    for (auto& card : discardPile_) {
        // Reset card uses when reshuffling
        card->resetUses();
        deck_.push_back(card);
    }
    
    discardPile_.clear();
    shuffleDeck();
    
    std::cout << "Reshuffled " << deck_.size() << " cards from discard pile into deck" << std::endl;
}

std::shared_ptr<GameCard> CardManager::createCard(const std::string& templateId) {
    if (!itemFactory_) {
        std::cerr << "No item factory available for card creation" << std::endl;
        return nullptr;
    }
    
    return itemFactory_->createCard(templateId);
}

std::vector<std::shared_ptr<GameCard>> CardManager::generateShopCards(int count) {
    std::vector<std::shared_ptr<GameCard>> shopCards;
    
    if (!itemFactory_) {
        return shopCards;
    }
    
    auto availableCards = itemFactory_->getAvailableCards();
    if (availableCards.empty()) {
        return shopCards;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int i = 0; i < count && !availableCards.empty(); ++i) {
        std::uniform_int_distribution<> dist(0, availableCards.size() - 1);
        int index = dist(gen);
        
        auto card = createCard(availableCards[index]);
        if (card) {
            shopCards.push_back(card);
        }
        
        // Remove selected card to avoid duplicates (optional)
        // availableCards.erase(availableCards.begin() + index);
    }
    
    return shopCards;
}

void CardManager::printHand() const {
    std::cout << "\n=== Hand (" << hand_.size() << "/" << MAX_HAND_SIZE << ") ===\n";
    
    if (hand_.empty()) {
        std::cout << "No cards in hand.\n";
        return;
    }
    
    for (size_t i = 0; i < hand_.size(); ++i) {
        const auto& card = hand_[i];
        std::string status = card->canUse() ? "" : " [CONSUMED]";
        std::cout << (i + 1) << ". " << card->getName() 
                  << " - " << card->getEffectDescription() 
                  << status << "\n";
    }
    std::cout << "\n";
}

void CardManager::printDeck() const {
    std::cout << "\n=== Deck Status ===\n";
    std::cout << "Deck: " << deck_.size() << " cards\n";
    std::cout << "Discard: " << discardPile_.size() << " cards\n";
    std::cout << "Hand: " << hand_.size() << "/" << MAX_HAND_SIZE << " cards\n\n";
}

void CardManager::clearAll() {
    // Unregister all cards from trigger system
    if (triggerSystem_) {
        for (auto& card : hand_) {
            triggerSystem_->unregisterItem(card);
        }
    }
    
    hand_.clear();
    deck_.clear();
    discardPile_.clear();
    
    std::cout << "All cards cleared from hand, deck, and discard pile\n";
}

nlohmann::json CardManager::toJson() const {
    nlohmann::json json;
    
    // Serialize hand
    json["hand"] = nlohmann::json::array();
    for (const auto& card : hand_) {
        json["hand"].push_back(card->toJson());
    }
    
    // Serialize deck
    json["deck"] = nlohmann::json::array();
    for (const auto& card : deck_) {
        json["deck"].push_back(card->toJson());
    }
    
    // Serialize discard pile
    json["discard_pile"] = nlohmann::json::array();
    for (const auto& card : discardPile_) {
        json["discard_pile"].push_back(card->toJson());
    }
    
    return json;
}

void CardManager::fromJson(const nlohmann::json& json) {
    clearAll();
    
    if (!itemFactory_) {
        std::cerr << "Cannot deserialize cards: no item factory available" << std::endl;
        return;
    }
    
    // Deserialize hand
    if (json.contains("hand")) {
        for (const auto& cardJson : json["hand"]) {
            if (cardJson.contains("id")) {
                std::string cardId = cardJson["id"];
                auto card = createCard(cardId);
                if (card) {
                    // Restore card state from JSON
                    // This would require additional implementation in GameCard
                    addCardToHand(card);
                }
            }
        }
    }
    
    // Deserialize deck
    if (json.contains("deck")) {
        for (const auto& cardJson : json["deck"]) {
            if (cardJson.contains("id")) {
                std::string cardId = cardJson["id"];
                auto card = createCard(cardId);
                if (card) {
                    addCardToDeck(card);
                }
            }
        }
    }
    
    // Deserialize discard pile
    if (json.contains("discard_pile")) {
        for (const auto& cardJson : json["discard_pile"]) {
            if (cardJson.contains("id")) {
                std::string cardId = cardJson["id"];
                auto card = createCard(cardId);
                if (card) {
                    discardCard(card);
                }
            }
        }
    }
}
