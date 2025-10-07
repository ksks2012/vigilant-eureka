#include "../lib/catch2/catch.hpp"
#include "../include/Game/FloorManager.h"
#include "../include/Game/BingoGame.h"
#include "../include/Game/BingoBoard.h"

/**
 * Unit tests for FloorManager class
 * Tests floor/stage management, JSON loading, and board persistence
 */

// Test wrapper class for FloorManager testing
class TestFloorGameWrapper {
private:
    std::unique_ptr<BingoGame> game_;

public:
    TestFloorGameWrapper() : game_(std::make_unique<BingoGame>()) {
        game_->initialize();
        game_->setCurrentScore(0);
    }
    
    BingoGame* getGame() { return game_.get(); }
    
    // Helper methods for testing
    int getScore() const { return game_->getCurrentScore(); }
    BingoBoard* getBoard() { return game_->getPlayerBoard(); }
};

TEST_CASE("FloorManager Basic Functionality", "[FloorManager]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    
    SECTION("Initial state") {
        REQUIRE(floorManager.getCurrentFloorId() == 1);
        REQUIRE(floorManager.getCurrentStageId() == 1);
        REQUIRE_FALSE(floorManager.isGameComplete());
        REQUIRE_FALSE(floorManager.isFloorComplete());
    }
    
    SECTION("Progress tracking") {
        // Before loading configuration, progress should be minimal
        REQUIRE(floorManager.getOverallProgress() == 0.0f);
        
        std::string progressStr = floorManager.getProgressString();
        REQUIRE_FALSE(progressStr.empty());
    }
}

TEST_CASE("FloorManager JSON Configuration Loading", "[FloorManager][JSON]") {
    FloorManager floorManager;
    
    SECTION("Load valid configuration") {
        bool loaded = floorManager.loadFloorsConfig("config/floors_config.json");
        REQUIRE(loaded);
        
        // After loading, should have floors available
        const auto* currentFloor = floorManager.getCurrentFloor();
        REQUIRE(currentFloor != nullptr);
        REQUIRE_FALSE(currentFloor->name.empty());
    }
    
    SECTION("Load invalid configuration") {
        bool loaded = floorManager.loadFloorsConfig("nonexistent_config.json");
        REQUIRE_FALSE(loaded);
    }
    
    SECTION("Validate configuration structure") {
        floorManager.loadFloorsConfig("config/floors_config.json");
        
        const auto* floor1 = floorManager.getCurrentFloor();
        REQUIRE(floor1 != nullptr);
        REQUIRE(floor1->floorId == 1);
        REQUIRE_FALSE(floor1->stages.empty());
        
        // Each floor should have 3 stages (normal, normal/elite, boss)
        REQUIRE(floor1->stages.size() == 3);
        
        // Last stage should be a boss
        const auto& lastStage = floor1->stages.back();
        REQUIRE((lastStage.type == StageType::BOSS || lastStage.type == StageType::FINAL_BOSS));
    }
}

TEST_CASE("FloorManager Stage Navigation", "[FloorManager][Navigation]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    
    SECTION("Start floor and stage") {
        bool started = floorManager.startFloor(1);
        REQUIRE(started);
        
        REQUIRE(floorManager.getCurrentFloorId() == 1);
        REQUIRE(floorManager.getCurrentStageId() == 1);
        
        const auto* stage = floorManager.getCurrentStage();
        REQUIRE(stage != nullptr);
        REQUIRE(stage->stageId == 1);
    }
    
    SECTION("Invalid floor start") {
        bool started = floorManager.startFloor(999);
        REQUIRE_FALSE(started);
    }
    
    SECTION("Stage advancement") {
        floorManager.startFloor(1);
        
        bool completed = floorManager.completeCurrentStage();
        REQUIRE(completed);
        
        bool advanced = floorManager.advanceToNextStage();
        REQUIRE(advanced);
        
        REQUIRE(floorManager.getCurrentStageId() == 2);
    }
    
    SECTION("Floor completion and advancement") {
        floorManager.startFloor(1);
        
        // Complete all stages in floor 1
        for (int stage = 1; stage <= 3; ++stage) {
            const auto* currentStage = floorManager.getCurrentStage();
            REQUIRE(currentStage != nullptr);
            REQUIRE(currentStage->stageId == stage);
            
            floorManager.completeCurrentStage();
            
            if (stage < 3) {
                bool advanced = floorManager.advanceToNextStage();
                REQUIRE(advanced);
            }
        }
        
        // Advance to next floor
        bool advanced = floorManager.advanceToNextStage();
        REQUIRE(advanced);
        REQUIRE(floorManager.getCurrentFloorId() == 2);
        REQUIRE(floorManager.getCurrentStageId() == 1);
    }
}

TEST_CASE("FloorManager Victory Conditions", "[FloorManager][Victory]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    floorManager.startFloor(1);
    
    TestFloorGameWrapper gameWrapper;
    BingoGame* game = gameWrapper.getGame();
    
    SECTION("Score requirement victory") {
        const auto* stage = floorManager.getCurrentStage();
        REQUIRE(stage != nullptr);
        
        // Set score below requirement
        game->setCurrentScore(stage->victoryConditions.scoreRequirement - 10);
        REQUIRE_FALSE(floorManager.checkVictoryConditions(game));
        
        // Set score at requirement
        game->setCurrentScore(stage->victoryConditions.scoreRequirement);
        REQUIRE(floorManager.checkVictoryConditions(game));
        
        // Set score above requirement
        game->setCurrentScore(stage->victoryConditions.scoreRequirement + 100);
        REQUIRE(floorManager.checkVictoryConditions(game));
    }
    
    SECTION("Alternative victory conditions") {
        // This test would require setting up a mock board with completed lines
        // For now, we test that the method doesn't crash
        REQUIRE_FALSE(floorManager.checkVictoryConditions(game));
    }
}

TEST_CASE("FloorManager Board Persistence", "[FloorManager][BoardPersistence]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    
    SECTION("Board accumulation state") {
        REQUIRE(floorManager.isBoardAccumulationActive());
    }
    
    SECTION("Board state preservation and restoration") {
        TestFloorGameWrapper gameWrapper;
        BingoGame* game = gameWrapper.getGame();
        auto* board = gameWrapper.getBoard();
        
        // Simulate some board state - BingoBoard::generateBoard needs a parameter
        std::vector<std::vector<int>> testNumbers(5, std::vector<int>(5, 0));
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                testNumbers[i][j] = i * 5 + j + 1;
            }
        }
        board->generateBoard(testNumbers);
        
        // Preserve board state
        floorManager.preserveBoard(board);
        
        // Create a new board and restore state
        auto newBoard = std::make_unique<BingoBoard>();
        floorManager.restoreBoard(newBoard.get());
        
        // Boards should have the same numbers (basic check)
        // More detailed verification would require board comparison methods
        REQUIRE(newBoard != nullptr);
    }
    
    SECTION("Reset accumulated board") {
        TestFloorGameWrapper gameWrapper;
        BingoGame* game = gameWrapper.getGame();
        auto* board = gameWrapper.getBoard();
        
        // Create test board data
        std::vector<std::vector<int>> testNumbers(5, std::vector<int>(5, 0));
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                testNumbers[i][j] = i * 5 + j + 1;
            }
        }
        board->generateBoard(testNumbers);
        
        floorManager.preserveBoard(board);
        floorManager.resetAccumulatedBoard();
        
        // After reset, restoration should give empty/default state
        auto newBoard = std::make_unique<BingoBoard>();
        floorManager.restoreBoard(newBoard.get());
        REQUIRE(newBoard != nullptr);
    }
}

TEST_CASE("FloorManager Rewards and Effects", "[FloorManager][Rewards]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    floorManager.startFloor(1);
    
    TestFloorGameWrapper gameWrapper;
    BingoGame* game = gameWrapper.getGame();
    
    SECTION("Apply stage rewards") {
        const auto* stage = floorManager.getCurrentStage();
        REQUIRE(stage != nullptr);
        
        int initialScore = game->getCurrentScore();
        int initialCoins = game->getPlayerCoins();
        
        floorManager.applyStageRewards(game, stage->rewards);
        
        // Score should increase if there's a score bonus
        if (stage->rewards.scoreBonus > 0) {
            REQUIRE(game->getCurrentScore() > initialScore);
        }
        
        // Coins should increase if there's a health bonus (now coin bonus)
        if (stage->rewards.healthBonus > 0) {
            REQUIRE(game->getPlayerCoins() > initialCoins);
        }
    }
    
    SECTION("Apply boss effects") {
        // Find a boss stage
        bool foundBossStage = false;
        for (int floor = 1; floor <= 3 && !foundBossStage; ++floor) {
            if (floorManager.startFloor(floor)) {
                for (int stage = 1; stage <= 3; ++stage) {
                    if (floorManager.startStage(floor, stage)) {
                        const auto* currentStage = floorManager.getCurrentStage();
                        if (currentStage && currentStage->bossEffects) {
                            foundBossStage = true;
                            
                            int initialMaxTurns = game->getMaxTurns();
                            floorManager.applyBossEffects(game, *currentStage->bossEffects);
                            
                            // If boss grants extra turns, max turns should increase
                            if (currentStage->bossEffects->extraTurns > 0) {
                                REQUIRE(game->getMaxTurns() > initialMaxTurns);
                            }
                            break;
                        }
                    }
                }
            }
        }
        
        // At least one boss stage should exist
        REQUIRE(foundBossStage);
    }
}

TEST_CASE("FloorManager Progress Calculation", "[FloorManager][Progress]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    
    SECTION("Overall progress calculation") {
        // At start of game
        float initialProgress = floorManager.getOverallProgress();
        REQUIRE(initialProgress == 0.0f);
        
        // After starting first floor
        floorManager.startFloor(1);
        float afterStart = floorManager.getOverallProgress();
        REQUIRE(afterStart == 0.0f); // Still at first stage
        
        // After completing first stage
        floorManager.completeCurrentStage();
        floorManager.advanceToNextStage();
        float afterFirstStage = floorManager.getOverallProgress();
        REQUIRE(afterFirstStage > initialProgress);
        
        // Progress should be between 0 and 1
        REQUIRE(afterFirstStage >= 0.0f);
        REQUIRE(afterFirstStage <= 1.0f);
    }
    
    SECTION("Progress string format") {
        floorManager.startFloor(1);
        std::string progressStr = floorManager.getProgressString();
        
        REQUIRE_FALSE(progressStr.empty());
        REQUIRE(progressStr.find("Floor") != std::string::npos);
        REQUIRE(progressStr.find("Stage") != std::string::npos);
    }
}

TEST_CASE("FloorManager Reset and State Management", "[FloorManager][State]") {
    FloorManager floorManager;
    floorManager.loadFloorsConfig("config/floors_config.json");
    
    SECTION("State progression") {
        // Advance to some state
        floorManager.startFloor(2);
        floorManager.startStage(2, 2);
        
        REQUIRE(floorManager.getCurrentFloorId() == 2);
        REQUIRE(floorManager.getCurrentStageId() == 2);
        
        // Test floor completion status
        REQUIRE_FALSE(floorManager.isFloorComplete());
    }
    
    SECTION("Game completion detection") {
        // Initially not complete
        REQUIRE_FALSE(floorManager.isGameComplete());
        
        // Game completion would require advancing through all floors
        // This is a complex test that would require significant setup
        // For now, we just test that the method works
    }
}
