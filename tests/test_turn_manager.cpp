#include "../lib/catch2/catch.hpp"
#include "../include/Game/TurnManager.h"
#include "../include/Game/BingoGame.h"
#include <memory>

/**
 * Unit tests for TurnManager class
 * Tests both basic functionality and JSON-driven effects
 */

// Test wrapper class to work with BingoGame
class TestGameWrapper {
private:
    std::unique_ptr<BingoGame> game_;

public:
    TestGameWrapper() : game_(std::make_unique<BingoGame>()) {
        game_->initialize();
        game_->setPlayerCoins(100);
        game_->setPlayerShield(50);
        game_->setCurrentScore(0);
    }
    
    BingoGame* getGame() { return game_.get(); }
    
    // Helper methods for testing
    int getCoins() const { return game_->getPlayerCoins(); }
    int getShield() const { return game_->getPlayerShield(); }
    int getScore() const { return game_->getCurrentScore(); }
};

TEST_CASE("TurnManager Basic Functionality", "[TurnManager]") {
    auto turnManager = std::make_unique<TurnManager>();
    
    SECTION("Initial state") {
        REQUIRE(turnManager->getCurrentTurn() == 0);
        REQUIRE(turnManager->getActiveEffectCount() == 0);
        REQUIRE_FALSE(turnManager->isTurnInProgress());
    }
    
    SECTION("Turn lifecycle") {
        TestGameWrapper gameWrapper;
        BingoGame* game = gameWrapper.getGame();
        
        turnManager->startTurn(game);
        REQUIRE(turnManager->getCurrentTurn() == 1);
        REQUIRE(turnManager->isTurnInProgress());
        
        turnManager->endTurn(game);
        REQUIRE_FALSE(turnManager->isTurnInProgress());
    }
    
    SECTION("Reset functionality") {
        TestGameWrapper gameWrapper;
        BingoGame* game = gameWrapper.getGame();
        turnManager->startTurn(game);
        turnManager->endTurn(game);
        
        turnManager->reset();
        REQUIRE(turnManager->getCurrentTurn() == 0);
        REQUIRE(turnManager->getActiveEffectCount() == 0);
    }
}

TEST_CASE("TurnManager Static Effect Creation", "[TurnManager][Effects]") {
    SECTION("Create burn effect") {
        auto burnEffect = TurnManager::createBurnEffect(10, 3);
        REQUIRE(burnEffect.name == "Burn");
        REQUIRE(burnEffect.duration == 3);
        REQUIRE(burnEffect.turnsRemaining == 3);
        REQUIRE_FALSE(burnEffect.stackable);
    }
    
    SECTION("Create shield effect") {
        auto shieldEffect = TurnManager::createShieldEffect(25, 5);
        REQUIRE(shieldEffect.name == "Shield Boost");
        REQUIRE(shieldEffect.duration == 5);
        REQUIRE(shieldEffect.turnsRemaining == 5);
        REQUIRE_FALSE(shieldEffect.stackable);
    }
    
    SECTION("Create blessing effect") {
        auto blessingEffect = TurnManager::createBlessingEffect(1.5f, 3);
        REQUIRE(blessingEffect.name == "Blessing");
        REQUIRE(blessingEffect.duration == 3);
        REQUIRE(blessingEffect.turnsRemaining == 3);
        REQUIRE_FALSE(blessingEffect.stackable);
    }
    
    SECTION("Create freeze effect") {
        auto freezeEffect = TurnManager::createFreezeEffect(2);
        REQUIRE(freezeEffect.name == "Freeze");
        REQUIRE(freezeEffect.duration == 2);
        REQUIRE(freezeEffect.turnsRemaining == 2);
        REQUIRE_FALSE(freezeEffect.stackable);
    }
    
    SECTION("Create extra turn effect") {
        auto extraTurnEffect = TurnManager::createExtraTurnEffect(2);
        REQUIRE(extraTurnEffect.name == "Extra Turns");
        REQUIRE(extraTurnEffect.duration == -1);
        REQUIRE(extraTurnEffect.turnsRemaining == -1);
        REQUIRE_FALSE(extraTurnEffect.stackable);
    }
}

TEST_CASE("TurnManager Effect Management", "[TurnManager][Effects]") {
    auto turnManager = std::make_unique<TurnManager>();
    TestGameWrapper gameWrapper;
    BingoGame* game = gameWrapper.getGame();
    (void)game; // Suppress unused variable warning
    
    SECTION("Add and remove effects") {
        auto burnEffect = TurnManager::createBurnEffect(10, 3);
        turnManager->addEffect(burnEffect);
        
        REQUIRE(turnManager->getActiveEffectCount() == 1);
        REQUIRE(turnManager->hasEffect("Burn"));
        
        turnManager->removeEffect("Burn");
        REQUIRE(turnManager->getActiveEffectCount() == 0);
        REQUIRE_FALSE(turnManager->hasEffect("Burn"));
    }
    
    SECTION("Effect source tracking") {
        auto burnEffect = TurnManager::createBurnEffect(10, 3);
        burnEffect.sourceEnhancerId = "test_source";
        turnManager->addEffect(burnEffect);
        
        auto shieldEffect = TurnManager::createShieldEffect(25, 5);
        shieldEffect.sourceEnhancerId = "test_source";
        turnManager->addEffect(shieldEffect);
        
        REQUIRE(turnManager->getActiveEffectCount() == 2);
        
        turnManager->removeEffectsFromSource("test_source");
        REQUIRE(turnManager->getActiveEffectCount() == 0);
    }
    
    SECTION("Clear all effects") {
        auto burnEffect = TurnManager::createBurnEffect(10, 3);
        auto shieldEffect = TurnManager::createShieldEffect(25, 5);
        
        turnManager->addEffect(burnEffect);
        turnManager->addEffect(shieldEffect);
        REQUIRE(turnManager->getActiveEffectCount() == 2);
        
        turnManager->removeAllEffects();
        REQUIRE(turnManager->getActiveEffectCount() == 0);
    }
}

TEST_CASE("TurnManager Permanent Effects", "[TurnManager][PermanentEffects]") {
    auto turnManager = std::make_unique<TurnManager>();
    TestGameWrapper gameWrapper;
    BingoGame* game = gameWrapper.getGame();
    
    SECTION("Permanent effect identification") {
        TurnEffect permanentEffect;
        permanentEffect.id = "permanent_test";
        permanentEffect.name = "Permanent Test";
        permanentEffect.duration = -1;
        permanentEffect.turnsRemaining = -1;
        permanentEffect.stackable = false;
        
        REQUIRE(permanentEffect.isPermanent());
        REQUIRE_FALSE(permanentEffect.isExpired());
        
        turnManager->addEffect(permanentEffect);
        REQUIRE(turnManager->getActiveEffectCount() == 1);
    }
    
    SECTION("Permanent effects persist through turns") {
        TurnEffect permanentEffect;
        permanentEffect.id = "permanent_test";
        permanentEffect.name = "Permanent Test";
        permanentEffect.duration = -1;
        permanentEffect.turnsRemaining = -1;
        permanentEffect.stackable = false;
        
        turnManager->addEffect(permanentEffect);
        
        // Process multiple turns
        for (int i = 0; i < 10; ++i) {
            turnManager->startTurn(game);
            turnManager->endTurn(game);
        }
        
        // Permanent effect should still be active
        REQUIRE(turnManager->getActiveEffectCount() == 1);
        REQUIRE(turnManager->hasEffect("permanent_test"));
    }
}

TEST_CASE("TurnManager JSON Configuration", "[TurnManager][JSON]") {
    auto turnManager = std::make_unique<TurnManager>();
    
    SECTION("Load effect configurations") {
        // Test loading effect configurations
        bool loaded = turnManager->loadEffectConfigurations("config/turn_effects.json");
        REQUIRE(loaded);
        
        // Verify configuration loaded (we'll check by trying to create an effect)
        REQUIRE_NOTHROW(turnManager->addEffect("burn"));
        REQUIRE(turnManager->getActiveEffectCount() > 0);
        turnManager->removeAllEffects();
    }
    
    SECTION("Create effects from JSON configuration") {
        turnManager->loadEffectConfigurations("config/turn_effects.json");
        
        // Test creating effects with custom parameters
        std::map<std::string, double> burnParams = {{"damage_per_turn", 15}};
        turnManager->addEffect("burn", burnParams, "test_source");
        
        REQUIRE(turnManager->getActiveEffectCount() == 1);
        REQUIRE(turnManager->hasEffect("burn_effect"));
        
        auto effects = turnManager->getActiveEffects();
        REQUIRE(effects.size() == 1);
        REQUIRE(effects[0].duration == 3); // Default from JSON
    }
}

TEST_CASE("TurnManager JSON Serialization", "[TurnManager][JSON][Serialization]") {
    auto turnManager = std::make_unique<TurnManager>();
    TestGameWrapper gameWrapper;
    BingoGame* game = gameWrapper.getGame();
    
    SECTION("Serialize and deserialize empty state") {
        auto json = turnManager->toJson();
        
        REQUIRE(json.contains("currentTurn"));
        REQUIRE(json.contains("turnInProgress"));
        REQUIRE(json.contains("activeEffects"));
        
        REQUIRE(json["currentTurn"] == 0);
        REQUIRE(json["turnInProgress"] == false);
        REQUIRE(json["activeEffects"].is_array());
        REQUIRE(json["activeEffects"].size() == 0);
    }
    
    SECTION("Serialize state with effects") {
        auto burnEffect = TurnManager::createBurnEffect(10, 3);
        turnManager->addEffect(burnEffect);
        
        turnManager->startTurn(game);
        
        auto json = turnManager->toJson();
        
        REQUIRE(json["currentTurn"] == 1);
        REQUIRE(json["turnInProgress"] == true);
        REQUIRE(json["activeEffects"].size() == 1);
    }
}
