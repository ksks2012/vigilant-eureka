#include "Game/EnhancedBingoGame.h"
#include <iostream>

EnhancedBingoGame::EnhancedBingoGame() 
    : BingoGame(), phase2Enabled_(false) {
    // Phase 2 systems will be initialized in initializePhase2()
}

void EnhancedBingoGame::initializePhase2() {
    std::cout << "=== Initializing Phase 2 Systems ===\n";
    
    // Create core systems
    triggerSystem_ = std::make_shared<TriggerSystem>();
    itemFactory_ = std::make_shared<ItemFactory>();
    enhancedRelicManager_ = std::make_unique<EnhancedRelicManager>();
    cardManager_ = std::make_unique<CardManager>();
    
    // Load item templates
    bool templatesLoaded = itemFactory_->loadTemplates("../config/relic_cards_config.json");
    if (!templatesLoaded) {
        std::cerr << "Warning: Failed to load item templates" << std::endl;
    }
    
    // Setup connections between systems
    enhancedRelicManager_->setItemFactory(itemFactory_);
    enhancedRelicManager_->setTriggerSystem(triggerSystem_);
    cardManager_->setItemFactory(itemFactory_);
    cardManager_->setTriggerSystem(triggerSystem_);
    
    // Setup trigger events
    setupTriggerEvents();
    
    std::cout << "Phase 2 systems initialized successfully\n\n";
}

void EnhancedBingoGame::enablePhase2(bool enabled) {
    if (enabled && !phase2Enabled_) {
        initializePhase2();
    }
    phase2Enabled_ = enabled;
}

void EnhancedBingoGame::setupTriggerEvents() {
    // Register custom event handlers for game-specific events
    
    // Example: Global score multiplier event
    triggerSystem_->registerEventHandler("on_score_gained", 
        [](const TriggerContext& context, BingoGame* game) {
            double bonusMultiplier = context.getNumeric("bonus_multiplier", 1.0);
            if (bonusMultiplier > 1.0) {
                int originalScore = static_cast<int>(context.getNumeric("original_score", 0));
                int bonusScore = static_cast<int>(originalScore * (bonusMultiplier - 1.0));
                game->addScore(bonusScore);
                std::cout << "Global bonus: +" << bonusScore << " points (x" << bonusMultiplier << ")\n";
            }
        });
    
    // Example: Damage mitigation event
    triggerSystem_->registerEventHandler("on_damage_taken",
        [](const TriggerContext& context, BingoGame* game) {
            double damageAmount = context.getNumeric("damage_amount", 0);
            std::cout << "Damage taken: " << damageAmount << " points\n";
            // Additional damage processing could be added here
        });
}

// Override game actions to fire triggers
bool EnhancedBingoGame::drawNumber() {
    bool result = BingoGame::drawNumber();
    
    if (phase2Enabled_ && result) {
        TriggerContext context = createBasicContext("on_draw_number");
        context.setNumeric("number_drawn", getNumberDrawer()->getCurrentNumber());
        fireEvent("on_draw_number", context);
    }
    
    return result;
}

bool EnhancedBingoGame::processNumberMatch(int number) {
    bool result = BingoGame::processNumberMatch(number);
    
    if (phase2Enabled_ && result) {
        // Find the matched cell position (simplified)
        int cellRow = -1, cellCol = -1;
        auto board = getPlayerBoard();
        for (int r = 0; r < board->getBoardSize(); ++r) {
            for (int c = 0; c < board->getBoardSize(); ++c) {
                const auto& cell = board->getCell(r, c);
                if (cell.getNumber() == number && cell.isMatched()) {
                    cellRow = r;
                    cellCol = c;
                    break;
                }
            }
            if (cellRow != -1) break;
        }
        
        fireCellMatchedEvent(10, cellRow, cellCol); // Base score of 10
    }
    
    return result;
}

void EnhancedBingoGame::nextTurn() {
    if (phase2Enabled_) {
        fireTurnEndEvent();
    }
    
    BingoGame::nextTurn();
    
    if (phase2Enabled_) {
        fireTurnStartEvent();
    }
}

void EnhancedBingoGame::addScore(int points) {
    BingoGame::addScore(points);
    
    if (phase2Enabled_) {
        fireScoreGainedEvent(points);
    }
}

void EnhancedBingoGame::spendCoins(int amount) {
    BingoGame::spendCoins(amount);
    
    if (phase2Enabled_) {
        TriggerContext context = createBasicContext("on_coins_spent");
        context.setNumeric("amount", amount);
        context.setNumeric("remaining_coins", getPlayerCoins());
        fireEvent("on_coins_spent", context);
    }
}

void EnhancedBingoGame::gainCoins(int amount) {
    BingoGame::gainCoins(amount);
    
    if (phase2Enabled_) {
        TriggerContext context = createBasicContext("on_coins_gained");
        context.setNumeric("amount", amount);
        context.setNumeric("total_coins", getPlayerCoins());
        fireEvent("on_coins_gained", context);
    }
}

void EnhancedBingoGame::addShield(int amount) {
    BingoGame::addShield(amount);
    
    if (phase2Enabled_) {
        TriggerContext context = createBasicContext("on_shield_applied");
        context.setNumeric("shield_amount", amount);
        context.setNumeric("total_shield", getPlayerShield());
        fireEvent("on_shield_applied", context);
    }
}

// Enhanced relic management
bool EnhancedBingoGame::addEnhancedRelic(std::shared_ptr<EnhancedRelic> relic) {
    if (!phase2Enabled_ || !enhancedRelicManager_) {
        return false;
    }
    
    return enhancedRelicManager_->addEnhancedRelic(relic);
}

bool EnhancedBingoGame::removeEnhancedRelic(size_t index) {
    if (!phase2Enabled_ || !enhancedRelicManager_) {
        return false;
    }
    
    if (index >= enhancedRelicManager_->getEnhancedRelics().size()) {
        return false;
    }
    
    enhancedRelicManager_->removeEnhancedRelic(index);
    return true;
}

// Card management
bool EnhancedBingoGame::addCardToHand(std::shared_ptr<GameCard> card) {
    if (!phase2Enabled_ || !cardManager_) {
        return false;
    }
    
    return cardManager_->addCardToHand(card);
}

bool EnhancedBingoGame::useCard(size_t handIndex) {
    if (!phase2Enabled_ || !cardManager_) {
        return false;
    }
    
    return cardManager_->useCard(handIndex, this);
}

void EnhancedBingoGame::drawCardFromDeck() {
    if (!phase2Enabled_ || !cardManager_) {
        return;
    }
    
    auto card = cardManager_->drawCard();
    if (card) {
        if (!cardManager_->addCardToHand(card)) {
            std::cout << "Hand is full! Card discarded: " << card->getName() << std::endl;
            cardManager_->discardCard(card);
        }
    }
}

// Shop system
void EnhancedBingoGame::showEnhancedShop() {
    if (!phase2Enabled_) {
        std::cout << "Phase 2 features not enabled\n";
        return;
    }
    
    std::cout << "\n=== ENHANCED SHOP ===\n";
    
    // Generate enhanced relics
    auto shopRelics = generateEnhancedRelicShop(3);
    std::cout << "\n--- Enhanced Relics ---\n";
    for (size_t i = 0; i < shopRelics.size(); ++i) {
        const auto& relic = shopRelics[i];
        std::cout << (i + 1) << ". " << relic->getName() 
                  << " - " << relic->getEffectDescription()
                  << " (Cost: " << relic->getCost() << " coins)\n";
    }
    
    // Generate cards
    auto shopCards = generateCardShop(3);
    std::cout << "\n--- Cards ---\n";
    for (size_t i = 0; i < shopCards.size(); ++i) {
        const auto& card = shopCards[i];
        std::cout << (i + 1) << ". " << card->getName() 
                  << " - " << card->getEffectDescription()
                  << " (Cost: " << card->getCost() << " coins)\n";
    }
    
    std::cout << "\nPlayer Coins: " << getPlayerCoins() << "\n\n";
}

std::vector<std::shared_ptr<EnhancedRelic>> EnhancedBingoGame::generateEnhancedRelicShop(int count) {
    if (!phase2Enabled_ || !enhancedRelicManager_) {
        return {};
    }
    
    return enhancedRelicManager_->generateEnhancedShopRelics(count);
}

std::vector<std::shared_ptr<GameCard>> EnhancedBingoGame::generateCardShop(int count) {
    if (!phase2Enabled_ || !cardManager_) {
        return {};
    }
    
    return cardManager_->generateShopCards(count);
}

// Trigger event helpers
void EnhancedBingoGame::fireEvent(const std::string& eventType, const TriggerContext& context) {
    if (phase2Enabled_ && triggerSystem_) {
        triggerSystem_->fireEvent(eventType, context, this);
    }
}

TriggerContext EnhancedBingoGame::createBasicContext(const std::string& eventType) const {
    TriggerContext context;
    context.eventType = eventType;
    context.setNumeric("current_turn", getTurnManager() ? getTurnManager()->getCurrentTurn() : 0);
    context.setNumeric("current_score", getCurrentScore());
    context.setNumeric("player_coins", getPlayerCoins());
    context.setNumeric("player_shield", getPlayerShield());
    return context;
}

void EnhancedBingoGame::fireCellMatchedEvent(int score, int cellRow, int cellCol) {
    TriggerContext context = createBasicContext("on_cell_matched");
    context.setNumeric("base_score", score);
    context.setNumeric("cell_row", cellRow);
    context.setNumeric("cell_col", cellCol);
    fireEvent("on_cell_matched", context);
}

void EnhancedBingoGame::fireLineCompletedEvent(float multiplier, const std::string& lineType) {
    TriggerContext context = createBasicContext("on_line_completed");
    context.setNumeric("multiplier", multiplier);
    context.setString("line_type", lineType);
    fireEvent("on_line_completed", context);
}

void EnhancedBingoGame::fireTurnStartEvent() {
    TriggerContext context = createBasicContext("on_turn_start");
    fireEvent("on_turn_start", context);
}

void EnhancedBingoGame::fireTurnEndEvent() {
    TriggerContext context = createBasicContext("on_turn_end");
    fireEvent("on_turn_end", context);
}

void EnhancedBingoGame::fireScoreGainedEvent(int points) {
    TriggerContext context = createBasicContext("on_score_gained");
    context.setNumeric("points_gained", points);
    context.setNumeric("original_score", points);
    fireEvent("on_score_gained", context);
}

// Enhanced save/load
bool EnhancedBingoGame::saveEnhancedGame(const std::string& filename) {
    // This would extend the base save system to include Phase 2 data
    // For now, just call the base save method
    return saveGame(filename);
}

bool EnhancedBingoGame::loadEnhancedGame(const std::string& filename) {
    // This would extend the base load system to restore Phase 2 data
    // For now, just call the base load method
    return loadGame(filename);
}

// Utility
void EnhancedBingoGame::printPhase2Status() const {
    std::cout << "\n=== Phase 2 Status ===\n";
    std::cout << "Phase 2 Enabled: " << (phase2Enabled_ ? "Yes" : "No") << "\n";
    
    if (!phase2Enabled_) {
        std::cout << "Phase 2 features are disabled\n\n";
        return;
    }
    
    if (triggerSystem_) {
        std::cout << "Trigger System: Active (" << triggerSystem_->getRegisteredItemCount() << " items)\n";
    }
    
    if (enhancedRelicManager_) {
        std::cout << "Enhanced Relics: " << enhancedRelicManager_->getEnhancedRelics().size() << "\n";
        std::cout << "Legacy Relics: " << enhancedRelicManager_->getLegacyRelics().size() << "\n";
    }
    
    if (cardManager_) {
        std::cout << "Cards in Hand: " << cardManager_->getHandSize() << "/" << cardManager_->getMaxHandSize() << "\n";
        std::cout << "Cards in Deck: " << cardManager_->getDeckSize() << "\n";
        std::cout << "Cards in Discard: " << cardManager_->getDiscardPileSize() << "\n";
    }
    
    if (itemFactory_) {
        auto availableRelics = itemFactory_->getAvailableRelics();
        auto availableCards = itemFactory_->getAvailableCards();
        std::cout << "Available Relic Templates: " << availableRelics.size() << "\n";
        std::cout << "Available Card Templates: " << availableCards.size() << "\n";
    }
    
    std::cout << "\n";
}

void EnhancedBingoGame::printAllItems() const {
    if (!phase2Enabled_) {
        // Fall back to legacy system
        if (getRelicManager()) {
            getRelicManager()->printRelics();
        }
        return;
    }
    
    if (enhancedRelicManager_) {
        enhancedRelicManager_->printAllRelics();
    }
    
    if (cardManager_) {
        cardManager_->printHand();
        cardManager_->printDeck();
    }
    
    if (triggerSystem_) {
        triggerSystem_->printRegisteredItems();
    }
}
