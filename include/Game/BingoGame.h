#pragma once

#include "BingoBoard.h"
#include "NumberDrawer.h"
#include "FloorManager.h"
#include "TurnManager.h"
#include "../Items/RelicManager.h"
#include <memory>
#include <string>

enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    INVENTORY,
    GAME_OVER,
    VICTORY
};

enum class RoomType {
    NORMAL_BATTLE,
    ELITE_BATTLE,
    BOSS_BATTLE,
    REST,
    SHOP,
    EVENT,
    TRAP,
    TREASURE,
    FAST_DRAW,
    NUMBER_STORM
};

class BingoGame {
private:
    std::unique_ptr<BingoBoard> playerBoard_;
    std::unique_ptr<NumberDrawer> numberDrawer_;
    std::unique_ptr<RelicManager> relicManager_;
    std::unique_ptr<FloorManager> floorManager_;
    std::unique_ptr<TurnManager> turnManager_;
    
    GameState gameState_;
    RoomType currentRoomType_;
    
    // Game stats
    int playerCoins_;
    int maxPlayerCoins_;
    int playerShield_;
    int currentScore_;
    int highScore_;
    int turnsRemaining_;
    int maxTurns_;
    int drawCost_;  // Cost per number draw
    
    // Room stats
    int roomsCleared_;
    int currentFloor_;
    int maxFloors_;
    
    // Game mechanics
    bool canRedrawCurrentNumber_;
    int redrawCharges_;
    float luckMultiplier_;
    
    // Victory condition tracking
    bool stageCompleted_;  // Prevent duplicate stage completion processing
    
public:
    BingoGame();
    ~BingoGame() = default;
    
    // Game lifecycle
    void initialize();
    void startNewGame();
    void reset();
    void update(float deltaTime);
    
    // Save/Load system
    bool saveGame(const std::string& filename = "save_game.json");
    bool loadGame(const std::string& filename = "save_game.json");
    bool quickSave();
    bool quickLoad();
    bool hasSaveFile(const std::string& filename = "save_game.json") const;
    
    // Game actions
    bool drawNumber();
    bool processNumberMatch(int number);
    void nextTurn();
    void endRoom();
    void startNewRoom(RoomType roomType);
    
    // Floor/Stage management
    bool startFloor(int floorId);
    bool startStage(int floorId, int stageId);
    bool advanceToNextStage();
    bool completeCurrentStage();
    void checkStageVictoryConditions();
    
    // Player actions
    bool useRedraw();
    bool addRelic(std::shared_ptr<ScoreRelic> relic);
    bool removeRelic(size_t index);
    void showShop();
    
    // Game state
    GameState getGameState() const { return gameState_; }
    void setGameState(GameState state) { gameState_ = state; }
    bool isGameOver() const;
    bool isVictory() const;
    
    // Getters
    BingoBoard* getPlayerBoard() const { return playerBoard_.get(); }
    NumberDrawer* getNumberDrawer() const { return numberDrawer_.get(); }
    RelicManager* getRelicManager() const { return relicManager_.get(); }
    FloorManager* getFloorManager() const { return floorManager_.get(); }
    TurnManager* getTurnManager() const { return turnManager_.get(); }
    
    int getPlayerCoins() const { return playerCoins_; }
    int getMaxPlayerCoins() const { return maxPlayerCoins_; }
    int getDrawCost() const { return drawCost_; }
    int getPlayerShield() const { return playerShield_; }
    int getCurrentScore() const { return currentScore_; }
    int getHighScore() const { return highScore_; }
    int getTurnsRemaining() const { return turnsRemaining_; }
    int getMaxTurns() const { return maxTurns_; }
    int getRoomsCleared() const { return roomsCleared_; }
    int getCurrentFloor() const { return floorManager_ ? floorManager_->getCurrentFloorId() : currentFloor_; }
    int getCurrentStage() const { return floorManager_ ? floorManager_->getCurrentStageId() : 1; }
    int getRedrawCharges() const { return redrawCharges_; }
    
    // Room info
    RoomType getCurrentRoomType() const { return currentRoomType_; }
    std::string getRoomTypeString() const;
    std::string getRoomDescription() const;
    
    // Floor and stage display
    std::string getFloorStageDisplay() const;
    std::string getFloorStageFullDisplay() const;
    
    // Number pool status
    std::string getNumberPoolStatus() const;
    int getRemainingNumbersCount() const;
    int getDrawnNumbersCount() const;
    
    // Utility
    void printGameState() const;
    void printStats() const;
    std::string getGameStateString() const;
    
    // Scoring and effects
    void addScore(int points);
    void spendCoins(int amount);
    void gainCoins(int amount);
    bool canAffordDraw() const;
    void addShield(int amount);
    void addRedrawCharge();
    
    // State setters (for save/load system)
    void setPlayerCoins(int coins);
    void setMaxPlayerCoins(int maxCoins);
    void setDrawCost(int cost);
    void setPlayerShield(int shield);
    void setCurrentScore(int score);
    void setHighScore(int highScore);
    void setTurnsRemaining(int turns);
    void setMaxTurns(int maxTurns);
    void setRedrawCharges(int charges);
    void setRoomsCleared(int rooms);
    void setCurrentFloor(int floor);
    void setCurrentRoomType(RoomType roomType);
    
private:
    void processLineCompletions();
    void checkGameEndConditions();
    void applyRoomEffects();
    std::string getGameStateStringInternal() const;
};
