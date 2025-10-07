#include "Game/BingoGame.h"
#include "Config/GameConfig.h"
#include "Config/GameSaveManager.h"
#include <iostream>
#include <algorithm>
#include <sstream>

BingoGame::BingoGame()
    : playerBoard_(std::make_unique<BingoBoard>()),
      numberDrawer_(std::make_unique<NumberDrawer>()),
      relicManager_(std::make_unique<RelicManager>()),
      floorManager_(std::make_unique<FloorManager>()),
      turnManager_(std::make_unique<TurnManager>()),
      gameState_(GameState::MENU),
      currentRoomType_(RoomType::NORMAL_BATTLE),
      playerShield_(0),
      currentScore_(0),
      highScore_(0),
      roomsCleared_(0),
      canRedrawCurrentNumber_(false),
      luckMultiplier_(1.0f),
      stageCompleted_(false) {
    
    // Initialize values from configuration
    auto& config = GameConfig::getInstance();
    playerCoins_ = config.getInitialCoins();
    maxPlayerCoins_ = config.getMaxCoins();
    drawCost_ = 5; // Cost per number draw
    turnsRemaining_ = config.getInitialTurns();
    maxTurns_ = config.getMaxTurns();
    redrawCharges_ = config.getInitialRedrawCharges();
    currentFloor_ = 1;
    maxFloors_ = 3;
}

void BingoGame::initialize() {
    // Load floor configuration
    if (!floorManager_->loadFloorsConfig("config/floors_config.json")) {
        std::cerr << "Warning: Failed to load floors configuration" << std::endl;
    }
    
    // Add some starting relics
    auto goldCoin = relicManager_->createRelic("GoldCoin");
    auto luckyStar = relicManager_->createRelic("LuckyStar");
    
    if (goldCoin) relicManager_->addRelic(goldCoin);
    if (luckyStar) relicManager_->addRelic(luckyStar);
}

void BingoGame::startNewGame() {
    reset();
    gameState_ = GameState::PLAYING;
    
    // Start with floor system
    if (floorManager_->startFloor(1)) {
        std::cout << "=== NEW ENHANCED BINGO GAME STARTED ===\n";
        std::cout << floorManager_->getProgressString() << std::endl;
        
        // Start the first turn
        turnManager_->startTurn(this);
        
        printGameState();
    } else {
        // Fallback to old system
        startNewRoom(RoomType::NORMAL_BATTLE);
        std::cout << "=== NEW BINGO GAME STARTED ===\n";
        
        // Start the first turn
        turnManager_->startTurn(this);
        
        printGameState();
    }
}

void BingoGame::reset() {
    playerBoard_->reset();
    numberDrawer_->reset();
    turnManager_->reset();
    
    // Reset game stats using configuration values
    auto& config = GameConfig::getInstance();
    playerCoins_ = config.getInitialCoins();
    maxPlayerCoins_ = config.getMaxCoins();
    drawCost_ = 5; // Cost per number draw
    playerShield_ = 0;
    currentScore_ = 0;
    turnsRemaining_ = config.getInitialTurns();
    maxTurns_ = config.getMaxTurns();
    roomsCleared_ = 0;
    currentFloor_ = 1;
    canRedrawCurrentNumber_ = false;
    redrawCharges_ = 0;
    luckMultiplier_ = 1.0f;
    stageCompleted_ = false;  // Reset stage completion flag
    
    gameState_ = GameState::MENU;
}

void BingoGame::update(float /*deltaTime*/) {
    // Update game logic based on current state
    switch (gameState_) {
        case GameState::PLAYING:
            // Only check game end conditions when needed, not every frame
            // This prevents infinite victory condition checks
            break;
            
        case GameState::GAME_OVER:
        case GameState::VICTORY:
            // Game ended, wait for player input to restart
            break;
            
        default:
            break;
    }
}

bool BingoGame::drawNumber() {
    if (gameState_ != GameState::PLAYING) {
        return false;
    }
    
    // Check if we need to spend coins (when turns are exhausted)
    bool needsCoins = (turnsRemaining_ <= 0);
    
    if (needsCoins) {
        // Check if player can afford to draw
        if (!canAffordDraw()) {
            std::cout << "No turns left and not enough coins to draw! Need " << drawCost_ << " coins.\n";
            return false;
        }
        
        // Spend coins for the draw
        spendCoins(drawCost_);
        std::cout << "Used " << drawCost_ << " coins for extra draw.\n";
    } else if (turnsRemaining_ <= 0) {
        std::cout << "No turns remaining!\n";
        return false;
    }
    
    int drawnNumber = numberDrawer_->drawNumber();
    if (drawnNumber == -1) {
        std::cout << "No more numbers to draw!\n";
        return false;
    }
    
    std::cout << "\n=== NUMBER DRAWN: " << numberDrawer_->getCurrentNumberString() << " ===\n";
    
    // Process the number match
    bool matched = processNumberMatch(drawnNumber);
    
    if (matched) {
        std::cout << "Number matched on player board!\n";
        processLineCompletions();
        
        // Check victory conditions after processing match and lines
        checkStageVictoryConditions();
    } else {
        std::cout << "No match on player board.\n";
    }
    
    // Move to next turn (unless stage is completed)
    if (!stageCompleted_) {
        nextTurn();
    }
    
    return true;
}

bool BingoGame::processNumberMatch(int number) {
    bool matched = playerBoard_->matchNumber(number);
    
    if (matched) {
        // Process cell scoring through relics
        int baseScore = 10; // Base score per matched cell
        int enhancedScore = relicManager_->processCellMatched(baseScore);
        
        // Update total score
        currentScore_ += enhancedScore;
        
        std::cout << "Cell matched! Score: " << enhancedScore << " (Total: " << currentScore_ << ")\n";
    }
    
    return matched;
}

void BingoGame::nextTurn() {
    // End current turn through TurnManager
    turnManager_->endTurn(this);
    
    // Update remaining turns
    if (turnsRemaining_ > 0) {
        turnsRemaining_--;
    }
    
    // Process relic effects
    relicManager_->processTurnEnd();
    
    // Start next turn if we have turns remaining
    if (turnsRemaining_ > 0) {
        turnManager_->startTurn(this);
        std::cout << "Turn ended. " << turnsRemaining_ << " turns remaining.\n";
    } else {
        std::cout << "Turn ended. No free turns left - additional draws will cost " << drawCost_ << " coins.\n";
    }
}

void BingoGame::endRoom() {
    std::cout << "\n=== ROOM COMPLETED ===\n";
    std::cout << "Final Score: " << currentScore_ << "\n";
    
    roomsCleared_++;
    
    // Floor progression is now handled by FloorManager system
    // Check victory condition based on FloorManager state
    if (floorManager_ && floorManager_->isGameComplete()) {
        gameState_ = GameState::VICTORY;
        return;
    }
    
    // Start next room (simplified logic for MVP)
    // RoomType nextRoom = (roomsCleared_ % 3 == 0) ? RoomType::BOSS_BATTLE : RoomType::NORMAL_BATTLE;
    
    // For now, go to rest room first
    gameState_ = GameState::INVENTORY; // Let player manage inventory
}

void BingoGame::startNewRoom(RoomType roomType) {
    currentRoomType_ = roomType;
    turnsRemaining_ = maxTurns_;
    
    // Apply room-specific effects
    applyRoomEffects();
    
    std::cout << "\n=== ENTERING " << getRoomTypeString() << " ===\n";
    std::cout << getRoomDescription() << "\n";
    
    // Reset board for new room
    playerBoard_->reset();
    numberDrawer_->reset();
}

bool BingoGame::useRedraw() {
    if (redrawCharges_ <= 0 || !numberDrawer_->hasCurrentNumber()) {
        return false;
    }
    
    std::cout << "Using redraw! Drawing new number...\n";
    redrawCharges_--;
    
    int newNumber = numberDrawer_->drawNumber();
    if (newNumber != -1) {
        std::cout << "New number: " << numberDrawer_->getCurrentNumberString() << "\n";
        return true;
    }
    
    return false;
}

bool BingoGame::addRelic(std::shared_ptr<ScoreRelic> relic) {
    if (!relic) {
        return false;
    }
    
    bool success = relicManager_->addRelic(relic);
    if (success) {
        std::cout << "Added relic: " << relic->getName() << "\n";
    } else {
        std::cout << "Cannot add relic - maximum limit reached!\n";
    }
    
    return success;
}

bool BingoGame::removeRelic(size_t index) {
    if (index >= relicManager_->getRelicCount()) {
        return false;
    }
    
    relicManager_->removeRelic(index);
    return true;
}

void BingoGame::showShop() {
    std::cout << "\n=== RELIC SHOP ===\n";
    
    auto shopRelics = relicManager_->generateShopRelics(3);
    
    for (size_t i = 0; i < shopRelics.size(); ++i) {
        const auto& relic = shopRelics[i];
        std::cout << (i + 1) << ". " << relic->getName() 
                  << " - " << relic->getDescription()
                  << " (Cost: " << relic->getCost() << ")\n";
    }
    
    std::cout << "\nCurrent relics: " << relicManager_->getRelicCount() << "/5\n";
}

bool BingoGame::isGameOver() const {
    // Game over if can't afford to draw when turns are exhausted and haven't won
    bool cannotAffordDraw = !canAffordDraw();
    bool turnsExhausted = (turnsRemaining_ <= 0);
    bool hasNotWon = !isVictory();
    
    return gameState_ == GameState::GAME_OVER || 
           (cannotAffordDraw && turnsExhausted && hasNotWon);
}

bool BingoGame::isVictory() const {
    return gameState_ == GameState::VICTORY || currentFloor_ > maxFloors_;
}

std::string BingoGame::getRoomTypeString() const {
    switch (currentRoomType_) {
        case RoomType::NORMAL_BATTLE: return "NORMAL BATTLE";
        case RoomType::ELITE_BATTLE: return "ELITE BATTLE";
        case RoomType::BOSS_BATTLE: return "BOSS BATTLE";
        case RoomType::REST: return "REST ROOM";
        case RoomType::SHOP: return "SHOP";
        case RoomType::EVENT: return "EVENT";
        case RoomType::TRAP: return "TRAP ROOM";
        case RoomType::TREASURE: return "TREASURE ROOM";
        case RoomType::FAST_DRAW: return "FAST DRAW ROOM";
        case RoomType::NUMBER_STORM: return "NUMBER STORM ROOM";
        default: return "UNKNOWN";
    }
}

std::string BingoGame::getRoomDescription() const {
    switch (currentRoomType_) {
        case RoomType::NORMAL_BATTLE:
            return "Face off against standard enemies";
        case RoomType::ELITE_BATTLE:
            return "Challenge powerful elite foes";
        case RoomType::BOSS_BATTLE:
            return "Confront the floor boss";
        case RoomType::REST:
            return "Take a moment to recover";
        case RoomType::SHOP:
            return "Browse and purchase enhancements";
        case RoomType::EVENT:
            return "Experience a special event";
        case RoomType::TRAP:
            return "Navigate through dangerous traps";
        case RoomType::TREASURE:
            return "Discover valuable rewards";
        case RoomType::FAST_DRAW:
            return "Rapid-fire number drawing challenge";
        case RoomType::NUMBER_STORM:
            return "Survive the chaos of multiple numbers";
        default:
            return "Unknown room type";
    }
}

std::string BingoGame::getFloorStageDisplay() const {
    if (!floorManager_) {
        return std::to_string(currentFloor_) + "-1";
    }
    return std::to_string(floorManager_->getCurrentFloorId()) + "-" + std::to_string(floorManager_->getCurrentStageId());
}

std::string BingoGame::getFloorStageFullDisplay() const {
    if (!floorManager_) {
        return "Floor " + std::to_string(currentFloor_) + "-1";
    }
    
    std::string display = "Floor " + std::to_string(floorManager_->getCurrentFloorId()) + "-" + std::to_string(floorManager_->getCurrentStageId());
    
    const auto* floor = floorManager_->getCurrentFloor();
    const auto* stage = floorManager_->getCurrentStage();
    
    if (floor && stage) {
        display += " (" + floor->name + " - " + stage->name + ")";
    }
    
    return display;
}

void BingoGame::addScore(int points) {
    currentScore_ += points;
    highScore_ = std::max(highScore_, currentScore_);
}

void BingoGame::spendCoins(int amount) {
    if (amount <= 0) return;
    
    playerCoins_ = std::max(0, playerCoins_ - amount);
    std::cout << "Spent " << amount << " coins. Current: " << playerCoins_ << "/" << maxPlayerCoins_ << "\n";
}

void BingoGame::gainCoins(int amount) {
    if (amount <= 0) return;
    
    int oldCoins = playerCoins_;
    playerCoins_ = std::min(maxPlayerCoins_, playerCoins_ + amount);
    int actualGain = playerCoins_ - oldCoins;
    
    if (actualGain > 0) {
        std::cout << "Gained " << actualGain << " coins. Current: " << playerCoins_ << "/" << maxPlayerCoins_ << "\n";
    }
}

bool BingoGame::canAffordDraw() const {
    return playerCoins_ >= drawCost_;
}

void BingoGame::addShield(int amount) {
    playerShield_ += amount;
    std::cout << "Gained " << amount << " shield. Total shield: " << playerShield_ << "\n";
}

void BingoGame::addRedrawCharge() {
    redrawCharges_++;
    std::cout << "Gained redraw charge. Total: " << redrawCharges_ << "\n";
}

void BingoGame::processLineCompletions() {
    auto newLines = playerBoard_->checkForNewLines();
    
    for (const auto& line : newLines) {
        std::cout << "LINE COMPLETED: " << line.name << "!\n";
        
        // Process line completion through relics
        float enhancedMultiplier = relicManager_->processLineCompleted(line.multiplier);
        int enhancedBonus = relicManager_->processLineBonus(line.scoreBonus);
        
        std::cout << "Enhanced Multiplier: x" << enhancedMultiplier << ", Enhanced Bonus: +" << enhancedBonus << " points\n";
        
        // Apply enhanced scoring
        int lineScore = static_cast<int>(enhancedBonus * enhancedMultiplier);
        currentScore_ += lineScore;
        
        std::cout << "Line Score: " << lineScore << " (Total: " << currentScore_ << ")\n";
    }
}

void BingoGame::checkGameEndConditions() {
    // Check floor system victory conditions first
    if (floorManager_) {
        checkStageVictoryConditions();
        return; // Floor system handles victory conditions
    }
    
    // Fallback: Original bingo check
    if (playerBoard_->isBingo()) {
        std::cout << "\n=== FULL BINGO ACHIEVED! ===\n";
        
        // Apply full bingo bonus through relics
        int fullBingoBonus = relicManager_->processLineBonus(500);
        currentScore_ += fullBingoBonus;
        
        std::cout << "Full bingo bonus: " << fullBingoBonus << " points!\n";
        std::cout << "Final Score: " << currentScore_ << "\n";
        
        endRoom();
        return;
    }
}



void BingoGame::applyRoomEffects() {
    switch (currentRoomType_) {
        case RoomType::NORMAL_BATTLE:
        case RoomType::ELITE_BATTLE:
        case RoomType::BOSS_BATTLE:
        case RoomType::REST:
        case RoomType::SHOP:
        case RoomType::EVENT:
        case RoomType::NUMBER_STORM:
            // No special effects for these room types yet
            break;
            
        case RoomType::FAST_DRAW:
            // Double the number draws per turn
            std::cout << "Fast Draw Room: Numbers will be drawn more frequently!\n";
            break;
            
        case RoomType::TRAP:
            // Lose coins
            spendCoins(20);
            std::cout << "Trap Room: You triggered a trap and lost coins!\n";
            break;
            
        case RoomType::TREASURE:
            // Extra relic
            if (relicManager_->canAddRelic()) {
                auto treasureEnhancer = relicManager_->createRelic("GoldCoin");
                if (treasureEnhancer) {
                    relicManager_->addRelic(treasureEnhancer);
                    std::cout << "Treasure Room: Found a " << treasureEnhancer->getName() << " relic!\n";
                }
            } else {
                std::cout << "Treasure Room: Found treasure but no space for relics!\n";
            }
            break;
    }
}

void BingoGame::printGameState() const {
    std::cout << "\n" << getGameStateString() << "\n";
}

void BingoGame::printStats() const {
    std::cout << "=== PLAYER STATS ===\n";
    std::cout << "Coins: " << playerCoins_ << "/" << maxPlayerCoins_ << " (Draw cost: " << drawCost_ << ")";
    if (playerShield_ > 0) {
        std::cout << " (+" << playerShield_ << " shield)";
    }
    std::cout << "\n";
    std::cout << "Score: " << currentScore_ << " (High: " << highScore_ << ")\n";
    std::cout << "Floor-Stage: " << getFloorStageDisplay() << " (" << getFloorStageFullDisplay() << ")\n";
    std::cout << "Rooms Cleared: " << roomsCleared_ << "\n";
    std::cout << "Turns Left: " << turnsRemaining_ << "/" << maxTurns_ << "\n";
    std::cout << "Redraw Charges: " << redrawCharges_ << "\n";
}

std::string BingoGame::getGameStateString() const {
    return getGameStateStringInternal();
}

std::string BingoGame::getGameStateStringInternal() const {
    std::ostringstream oss;
    oss << "=== BINGO GAME STATE ===\n";
    oss << "Room: " << getRoomTypeString() << " (" << getFloorStageDisplay() << ")\n";
    oss << "Coins: " << playerCoins_ << "/" << maxPlayerCoins_ << " (Draw cost: " << drawCost_ << ")";
    if (playerShield_ > 0) {
        oss << " (+" << playerShield_ << " shield)";
    }
    oss << "\n";
    oss << "Score: " << currentScore_ << "\n";
    oss << "Turns Left: " << turnsRemaining_ << "/" << maxTurns_ << "\n";
    
    if (numberDrawer_->hasCurrentNumber()) {
        oss << "Current Number: " << numberDrawer_->getCurrentNumberString() << "\n";
    }
    
    oss << "\n" << playerBoard_->getBoardString();
    
    return oss.str();
}

// Number pool status methods
std::string BingoGame::getNumberPoolStatus() const {
    std::ostringstream oss;
    
    int remainingCount = numberDrawer_->getRemainingCount();
    int drawnCount = numberDrawer_->getDrawnCount();
    int totalNumbers = 75; // Standard bingo has 75 numbers
    
    oss << "=== NUMBER POOL STATUS ===\n";
    oss << "Total Numbers: " << totalNumbers << "\n";
    oss << "Remaining: " << remainingCount << "\n";
    oss << "Drawn: " << drawnCount << "\n";
    oss << "Progress: " << drawnCount << "/" << totalNumbers 
        << " (" << (drawnCount * 100 / totalNumbers) << "%)\n";
    
    // Check for relic effects that might modify the pool
    if (relicManager_) {
        const auto& relics = relicManager_->getRelics();
        bool hasPoolModifiers = false;
        
        for (const auto& relic : relics) {
            if (relic && (relic->getName() == "NumberDuplicator" || 
                          relic->getName() == "NumberEraser" ||
                          relic->getName() == "PoolShuffler")) {
                hasPoolModifiers = true;
                break;
            }
        }
        
        if (hasPoolModifiers) {
            oss << "\nNOTE: Active relics may affect number availability!\n";
        }
    }
    
    // Warning if pool is getting low
    if (remainingCount <= 10 && remainingCount > 0) {
        oss << "\nWARNING: Number pool is running low!\n";
    } else if (remainingCount == 0) {
        oss << "\nALERT: Number pool is exhausted!\n";
    }
    
    return oss.str();
}

int BingoGame::getRemainingNumbersCount() const {
    return numberDrawer_->getRemainingCount();
}

int BingoGame::getDrawnNumbersCount() const {
    return numberDrawer_->getDrawnCount();
}

// State setters for save/load system
void BingoGame::setPlayerCoins(int coins) {
    playerCoins_ = std::max(0, coins);
}

void BingoGame::setMaxPlayerCoins(int maxCoins) {
    maxPlayerCoins_ = std::max(1, maxCoins);
}

void BingoGame::setDrawCost(int cost) {
    drawCost_ = std::max(1, cost);
}

void BingoGame::setPlayerShield(int shield) {
    playerShield_ = std::max(0, shield);
}

void BingoGame::setCurrentScore(int score) {
    currentScore_ = std::max(0, score);
}

void BingoGame::setHighScore(int highScore) {
    highScore_ = std::max(0, highScore);
}

void BingoGame::setTurnsRemaining(int turns) {
    turnsRemaining_ = std::max(0, turns);
}

void BingoGame::setMaxTurns(int maxTurns) {
    maxTurns_ = std::max(1, maxTurns);
}

void BingoGame::setRedrawCharges(int charges) {
    redrawCharges_ = std::max(0, charges);
}

void BingoGame::setRoomsCleared(int rooms) {
    roomsCleared_ = std::max(0, rooms);
}

void BingoGame::setCurrentFloor(int floor) {
    currentFloor_ = std::max(1, floor);
}

void BingoGame::setCurrentRoomType(RoomType roomType) {
    currentRoomType_ = roomType;
}

// Save/Load system implementation
bool BingoGame::saveGame(const std::string& filename) {
    GameSaveManager saveManager;
    return saveManager.saveGame(this, filename);
}

bool BingoGame::loadGame(const std::string& filename) {
    GameSaveManager saveManager;
    return saveManager.loadGame(this, filename);
}

bool BingoGame::quickSave() {
    GameSaveManager saveManager;
    return saveManager.quickSave(this);
}

bool BingoGame::quickLoad() {
    GameSaveManager saveManager;
    return saveManager.quickLoad(this);
}

bool BingoGame::hasSaveFile(const std::string& filename) const {
    GameSaveManager saveManager;
    return saveManager.saveExists(filename);
}

// Floor/Stage management implementation
bool BingoGame::startFloor(int floorId) {
    if (!floorManager_) return false;
    
    bool success = floorManager_->startFloor(floorId);
    if (success) {
        currentFloor_ = floorId;
        
        // Apply board accumulation if needed
        if (floorManager_->isBoardAccumulationActive()) {
            floorManager_->restoreBoard(playerBoard_.get());
        } else {
            playerBoard_->reset();
        }
        
        // Apply current stage settings
        const Stage* stage = floorManager_->getCurrentStage();
        if (stage) {
            turnsRemaining_ = stage->victoryConditions.turnsLimit;
            maxTurns_ = stage->victoryConditions.turnsLimit;
            
            // Apply boss effects if applicable
            if (stage->bossEffects) {
                floorManager_->applyBossEffects(this, *stage->bossEffects);
            }
        }
    }
    
    return success;
}

bool BingoGame::startStage(int floorId, int stageId) {
    if (!floorManager_) return false;
    
    bool success = floorManager_->startStage(floorId, stageId);
    if (success) {
        const Stage* stage = floorManager_->getCurrentStage();
        if (stage) {
            // Reset turns for new stage
            turnsRemaining_ = stage->victoryConditions.turnsLimit;
            maxTurns_ = stage->victoryConditions.turnsLimit;
            
            // Handle board persistence
            if (stage->boardPersistence && floorManager_->isBoardAccumulationActive()) {
                // Keep current board state
                std::cout << "Continuing with accumulated board progress" << std::endl;
            } else {
                // Reset board for new stage
                playerBoard_->reset();
                numberDrawer_->reset();
                std::cout << "Starting fresh for new stage" << std::endl;
            }
        }
    }
    
    return success;
}

bool BingoGame::advanceToNextStage() {
    if (!floorManager_) return false;
    
    // Preserve current board and number pool state if needed
    const Stage* currentStage = floorManager_->getCurrentStage();
    if (currentStage && currentStage->boardPersistence) {
        floorManager_->preserveBoard(playerBoard_.get());
        floorManager_->preserveNumberPool(numberDrawer_.get());
    }
    
    // Apply current stage rewards
    if (currentStage) {
        floorManager_->applyStageRewards(this, currentStage->rewards);
    }
    
    bool success = floorManager_->advanceToNextStage();
    if (success) {
        const Stage* newStage = floorManager_->getCurrentStage();
        if (newStage) {
            // Set up new stage
            turnsRemaining_ = newStage->victoryConditions.turnsLimit;
            maxTurns_ = newStage->victoryConditions.turnsLimit;
            
            // Handle board and number pool state
            if (newStage->boardPersistence && floorManager_->isBoardAccumulationActive()) {
                floorManager_->restoreBoard(playerBoard_.get());
                floorManager_->restoreNumberPool(numberDrawer_.get());
            } else {
                playerBoard_->reset();
                numberDrawer_->reset();
                floorManager_->resetAccumulatedBoard(); // This also resets number pool
            }
            
            // Apply boss effects if applicable
            if (newStage->bossEffects) {
                floorManager_->applyBossEffects(this, *newStage->bossEffects);
            }
        }
    } else if (floorManager_->isGameComplete()) {
        gameState_ = GameState::VICTORY;
        std::cout << "=== CONGRATULATIONS! GAME COMPLETED! ===" << std::endl;
    }
    
    return success;
}

bool BingoGame::completeCurrentStage() {
    if (!floorManager_) return false;
    
    return floorManager_->completeCurrentStage();
}

void BingoGame::checkStageVictoryConditions() {
    if (!floorManager_ || stageCompleted_) return;
    
    if (floorManager_->checkVictoryConditions(this)) {
        std::cout << "\n=== STAGE VICTORY CONDITIONS MET! ===" << std::endl;
        stageCompleted_ = true;  // Mark as completed to prevent duplicate processing
        
        if (completeCurrentStage()) {
            // Auto-advance to next stage after short delay
            if (!advanceToNextStage()) {
                // Game completed or failed to advance
                if (floorManager_->isGameComplete()) {
                    gameState_ = GameState::VICTORY;
                }
            } else {
                // Successfully advanced to next stage, reset the flag
                stageCompleted_ = false;
            }
        }
    }
}
