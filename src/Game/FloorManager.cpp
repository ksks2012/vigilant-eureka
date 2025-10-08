#include "Game/FloorManager.h"
#include "Game/BingoGame.h"
#include "Game/BingoBoard.h"
#include "Game/NumberDrawer.h"
#include <fstream>
#include <iostream>
#include <algorithm>

FloorManager::FloorManager()
    : currentFloorId_(1),
      currentStageId_(1),
      accumulatedScore_(0),
      boardAccumulationEnabled_(true) {
    
    // Initialize accumulated board to empty state
    accumulatedBoardNumbers_.resize(5, std::vector<int>(5, 0));
}

bool FloorManager::loadFloorsConfig(const std::string& configPath) {
    try {
        std::ifstream file(configPath);
        if (!file.is_open()) {
            std::cerr << "Failed to open floors config file: " << configPath << std::endl;
            return false;
        }
        
        file >> config_;
        
        // Load pattern definitions
        if (config_.contains("pattern_definitions")) {
            for (const auto& [key, value] : config_["pattern_definitions"].items()) {
                patternDefinitions_[key] = value.get<std::string>();
            }
        }
        
        // Load global settings
        if (config_.contains("global_settings")) {
            const auto& globalSettings = config_["global_settings"];
            if (globalSettings.contains("board_accumulation")) {
                boardAccumulationEnabled_ = globalSettings["board_accumulation"]["enabled"];
            }
        }
        
        // Load floor data
        floors_.clear();
        if (!config_.contains("floors")) {
            std::cerr << "No floors data found in config" << std::endl;
            return false;
        }
        
        for (const auto& floorJson : config_["floors"]) {
            Floor floor;
            if (loadFloorData(floorJson, floor)) {
                floors_.push_back(std::move(floor));
            } else {
                std::cerr << "Failed to load floor data" << std::endl;
                return false;
            }
        }
        
        if (!validateFloorConfig()) {
            std::cerr << "Floor configuration validation failed" << std::endl;
            return false;
        }
        
        std::cout << "Loaded " << floors_.size() << " floors from configuration" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading floors config: " << e.what() << std::endl;
        return false;
    }
}

bool FloorManager::loadFloorData(const nlohmann::json& floorJson, Floor& floor) {
    try {
        floor.floorId = floorJson["floor_id"];
        floor.name = floorJson["name"];
        floor.description = floorJson["description"];
        
        // Load stages
        floor.stages.clear();
        for (const auto& stageJson : floorJson["stages"]) {
            Stage stage;
            if (loadStageData(stageJson, stage)) {
                floor.stages.push_back(std::move(stage));
            } else {
                return false;
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading floor data: " << e.what() << std::endl;
        return false;
    }
}

bool FloorManager::loadStageData(const nlohmann::json& stageJson, Stage& stage) {
    try {
        // Check required fields first
        if (!stageJson.contains("stage_id") || !stageJson.contains("type") || 
            !stageJson.contains("name") || !stageJson.contains("description") ||
            !stageJson.contains("victory_conditions") || !stageJson.contains("rewards")) {
            std::cerr << "Missing required stage fields" << std::endl;
            return false;
        }
        
        stage.stageId = stageJson["stage_id"];
        stage.type = parseStageType(stageJson["type"]);
        stage.name = stageJson["name"];
        stage.description = stageJson["description"];
        stage.boardPersistence = stageJson.value("board_persistence", true);
        
        // Load victory conditions
        const auto& victoryJson = stageJson["victory_conditions"];
        if (!victoryJson.contains("score_requirement") || !victoryJson.contains("turns_limit")) {
            std::cerr << "Missing victory condition fields" << std::endl;
            return false;
        }
        
        stage.victoryConditions.scoreRequirement = victoryJson["score_requirement"];
        stage.victoryConditions.turnsLimit = victoryJson["turns_limit"];
        
        stage.victoryConditions.alternativeConditions.clear();
        if (victoryJson.contains("alternative_conditions")) {
            for (const auto& conditionStr : victoryJson["alternative_conditions"]) {
                VictoryCondition condition = parseVictoryCondition(conditionStr);
                stage.victoryConditions.alternativeConditions.push_back(condition);
            }
        }
        
        // Load rewards
        const auto& rewardsJson = stageJson["rewards"];
        if (!rewardsJson.contains("score_bonus") || !rewardsJson.contains("health_bonus")) {
            std::cerr << "Missing reward fields" << std::endl;
            return false;
        }
        
        stage.rewards.scoreBonus = rewardsJson["score_bonus"];
        stage.rewards.healthBonus = rewardsJson["health_bonus"]; // Now represents coin bonus
        
        stage.rewards.relics.clear();
        // Handle both 'relics' and 'enhancers' keys for backward compatibility
        if (rewardsJson.contains("relics")) {
            for (const auto& relic : rewardsJson["relics"]) {
                stage.rewards.relics.push_back(relic);
            }
        } else if (rewardsJson.contains("enhancers")) {
            for (const auto& enhancer : rewardsJson["enhancers"]) {
                stage.rewards.relics.push_back(enhancer);
            }
        }
        
        stage.rewards.specialItems.clear();
        if (rewardsJson.contains("special_items")) {
            for (const auto& item : rewardsJson["special_items"]) {
                stage.rewards.specialItems.push_back(item);
            }
        }
        
        // Load boss effects (if exists)
        if (stageJson.contains("boss_effects")) {
            stage.bossEffects = std::make_unique<BossEffects>();
            const auto& bossJson = stageJson["boss_effects"];
            
            stage.bossEffects->enhancedScoring = bossJson.value("enhanced_scoring", false);
            stage.bossEffects->extraTurns = bossJson.value("extra_turns", 0);
            stage.bossEffects->patternBonus = bossJson.value("pattern_bonus", false);
            stage.bossEffects->enhancedMultipliers = bossJson.value("enhanced_multipliers", false);
            stage.bossEffects->ultimateChallenge = bossJson.value("ultimate_challenge", false);
            stage.bossEffects->allPatternsActive = bossJson.value("all_patterns_active", false);
            stage.bossEffects->enhancedEverything = bossJson.value("enhanced_everything", false);
            
            stage.bossEffects->specialPatterns.clear();
            if (bossJson.contains("special_patterns")) {
                for (const auto& pattern : bossJson["special_patterns"]) {
                    stage.bossEffects->specialPatterns.push_back(pattern);
                }
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading stage data: " << e.what() << std::endl;
        return false;
    }
}

StageType FloorManager::parseStageType(const std::string& typeStr) {
    if (typeStr == "normal") return StageType::NORMAL;
    if (typeStr == "elite") return StageType::ELITE;
    if (typeStr == "boss") return StageType::BOSS;
    if (typeStr == "final_boss") return StageType::FINAL_BOSS;
    return StageType::NORMAL;
}

VictoryCondition FloorManager::parseVictoryCondition(const std::string& conditionStr) {
    if (conditionStr == "complete_line") return VictoryCondition::COMPLETE_LINE;
    if (conditionStr == "complete_two_lines") return VictoryCondition::COMPLETE_TWO_LINES;
    if (conditionStr == "complete_three_lines") return VictoryCondition::COMPLETE_THREE_LINES;
    if (conditionStr == "complete_four_lines") return VictoryCondition::COMPLETE_FOUR_LINES;
    if (conditionStr == "complete_full_board") return VictoryCondition::COMPLETE_FULL_BOARD;
    if (conditionStr == "complete_cross_pattern") return VictoryCondition::COMPLETE_CROSS_PATTERN;
    if (conditionStr == "complete_corners") return VictoryCondition::COMPLETE_CORNERS;
    if (conditionStr == "complete_plus_sign") return VictoryCondition::COMPLETE_PLUS_SIGN;
    if (conditionStr == "complete_frame") return VictoryCondition::COMPLETE_FRAME;
    if (conditionStr == "complete_perfect_pattern") return VictoryCondition::COMPLETE_PERFECT_PATTERN;
    return VictoryCondition::SCORE_REQUIREMENT;
}

bool FloorManager::startFloor(int floorId) {
    if (floorId < 1 || floorId > static_cast<int>(floors_.size())) {
        std::cerr << "Invalid floor ID: " << floorId << std::endl;
        return false;
    }
    
    currentFloorId_ = floorId;
    currentStageId_ = 1;
    
    // Reset accumulated board state but keep board numbers when starting new floor
    if (!isBoardAccumulationActive() || currentStageId_ == 1) {
        resetAccumulatedBoardState();  // Only reset matches/score, keep board numbers
    }
    
    std::cout << "=== ENTERING FLOOR " << floorId << ": " 
              << getCurrentFloor()->name << " ===" << std::endl;
    std::cout << getCurrentFloor()->description << std::endl;
    
    return startStage(floorId, 1);
}

bool FloorManager::startStage(int floorId, int stageId) {
    const Floor* floor = getCurrentFloor();
    if (!floor || stageId < 1 || stageId > static_cast<int>(floor->stages.size())) {
        std::cerr << "Invalid stage ID: " << stageId << " for floor " << floorId << std::endl;
        return false;
    }
    
    currentStageId_ = stageId;
    const Stage* stage = getCurrentStage();
    
    std::cout << "\n=== STAGE " << stageId << ": " << stage->name << " ===" << std::endl;
    std::cout << stage->description << std::endl;
    std::cout << "Victory Condition: Reach " << stage->victoryConditions.scoreRequirement 
              << " points or complete special patterns" << std::endl;
    std::cout << "Turn Limit: " << stage->victoryConditions.turnsLimit << std::endl;
    
    return true;
}

bool FloorManager::advanceToNextStage() {
    const Floor* floor = getCurrentFloor();
    if (!floor) return false;
    
    if (currentStageId_ >= static_cast<int>(floor->stages.size())) {
        // Floor complete, advance to next floor
        if (currentFloorId_ >= static_cast<int>(floors_.size())) {
            std::cout << "=== GAME COMPLETE! ===" << std::endl;
            return false; // Game complete
        }
        
        return startFloor(currentFloorId_ + 1);
    }
    
    return startStage(currentFloorId_, currentStageId_ + 1);
}

bool FloorManager::completeCurrentStage() {
    const Stage* stage = getCurrentStage();
    if (!stage) return false;
    
    std::cout << "\n=== STAGE COMPLETED! ===" << std::endl;
    std::cout << "Stage: " << stage->name << std::endl;
    
    // Handle board persistence
    if (!stage->boardPersistence) {
        std::cout << "Board reset for next stage" << std::endl;
        resetAccumulatedBoard();
    } else {
        std::cout << "Board progress carried forward" << std::endl;
    }
    
    return true;
}

bool FloorManager::checkVictoryConditions(const BingoGame* game) const {
    const Stage* stage = getCurrentStage();
    if (!stage) return false;
    
    // Check score requirement
    if (game->getCurrentScore() >= stage->victoryConditions.scoreRequirement) {
        return true;
    }
    
    // Check alternative conditions
    for (const auto& condition : stage->victoryConditions.alternativeConditions) {
        if (checkSpecificCondition(condition, game)) {
            return true;
        }
    }
    
    return false;
}

bool FloorManager::checkSpecificCondition(VictoryCondition condition, const BingoGame* game) const {
    const BingoBoard* board = game->getPlayerBoard();
    if (!board) return false;
    
    switch (condition) {
        case VictoryCondition::COMPLETE_LINE: {
            const auto& lines = board->getCompletedLines();
            return lines.size() >= 1;
        }
        case VictoryCondition::COMPLETE_TWO_LINES: {
            const auto& lines = board->getCompletedLines();
            return lines.size() >= 2;
        }
        case VictoryCondition::COMPLETE_THREE_LINES: {
            const auto& lines = board->getCompletedLines();
            return lines.size() >= 3;
        }
        case VictoryCondition::COMPLETE_FOUR_LINES: {
            const auto& lines = board->getCompletedLines();
            return lines.size() >= 4;
        }
        case VictoryCondition::COMPLETE_FULL_BOARD: {
            // Check if all non-free cells are matched
            int matchedCells = 0;
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 5; ++c) {
                    if (r == 2 && c == 2) continue; // Skip free cell
                    if (board->getCell(r, c).isMatched()) {
                        matchedCells++;
                    }
                }
            }
            return matchedCells >= 24; // 25 - 1 free cell
        }
        case VictoryCondition::COMPLETE_CROSS_PATTERN: {
            // Check both diagonals
            bool diagonal1 = true, diagonal2 = true;
            for (int i = 0; i < 5; ++i) {
                if (!board->getCell(i, i).isMatched()) diagonal1 = false;
                if (!board->getCell(i, 4-i).isMatched()) diagonal2 = false;
            }
            return diagonal1 && diagonal2;
        }
        case VictoryCondition::COMPLETE_CORNERS: {
            return board->getCell(0, 0).isMatched() &&
                   board->getCell(0, 4).isMatched() &&
                   board->getCell(4, 0).isMatched() &&
                   board->getCell(4, 4).isMatched();
        }
        case VictoryCondition::COMPLETE_PLUS_SIGN: {
            // Middle row and middle column
            bool middleRow = true, middleCol = true;
            for (int i = 0; i < 5; ++i) {
                if (!board->getCell(2, i).isMatched()) middleRow = false;
                if (!board->getCell(i, 2).isMatched()) middleCol = false;
            }
            return middleRow && middleCol;
        }
        case VictoryCondition::COMPLETE_FRAME: {
            // All edge cells
            for (int i = 0; i < 5; ++i) {
                // Top and bottom rows
                if (!board->getCell(0, i).isMatched() || !board->getCell(4, i).isMatched()) {
                    return false;
                }
                // Left and right columns
                if (!board->getCell(i, 0).isMatched() || !board->getCell(i, 4).isMatched()) {
                    return false;
                }
            }
            return true;
        }
        default:
            return false;
    }
}

void FloorManager::preserveBoard(const BingoBoard* board) {
    if (!board || !boardAccumulationEnabled_) return;
    
    // Save current board state
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            const auto& cell = board->getCell(r, c);
            accumulatedBoardNumbers_[r][c] = cell.getNumber();
            
            if (cell.isMatched()) {
                accumulatedMatches_.push_back({r, c});
            }
        }
    }
    
    accumulatedScore_ = board->getTotalScore();
    std::cout << "Board state preserved with " << accumulatedMatches_.size() 
              << " matched cells and " << accumulatedScore_ << " points" << std::endl;
}

void FloorManager::restoreBoard(BingoBoard* board) const {
    if (!board || !boardAccumulationEnabled_) return;
    
    // Restore board numbers
    board->generateBoard(accumulatedBoardNumbers_);
    
    // Restore matched states
    for (const auto& match : accumulatedMatches_) {
        board->getCell(match.first, match.second).setState(CellState::MATCHED);
    }
    
    std::cout << "Board state restored with " << accumulatedMatches_.size() 
              << " previously matched cells" << std::endl;
}

void FloorManager::resetAccumulatedBoard() {
    // Reset board numbers (for complete game restart)
    for (auto& row : accumulatedBoardNumbers_) {
        std::fill(row.begin(), row.end(), 0);
    }
    resetAccumulatedBoardState();
}

void FloorManager::resetAccumulatedBoardState() {
    // Reset matches and score, but keep board numbers
    accumulatedMatches_.clear();
    accumulatedScore_ = 0;
    
    // Also reset number pool when resetting board state
    resetAccumulatedNumberPool();
}

void FloorManager::preserveNumberPool(const NumberDrawer* drawer) {
    if (!drawer || !boardAccumulationEnabled_) return;
    
    // Save the drawn numbers history
    accumulatedDrawnNumbers_ = drawer->getDrawnNumbers();
    
    std::cout << "Number pool preserved with " << accumulatedDrawnNumbers_.size() 
              << " drawn numbers" << std::endl;
}

void FloorManager::restoreNumberPool(NumberDrawer* drawer) const {
    if (!drawer || !boardAccumulationEnabled_) return;
    
    // Restore the drawn numbers and rebuild available pool
    drawer->setDrawnNumbers(accumulatedDrawnNumbers_);
    drawer->rebuildAvailableNumbers();
    
    std::cout << "Number pool restored with " << accumulatedDrawnNumbers_.size() 
              << " previously drawn numbers" << std::endl;
}

void FloorManager::resetAccumulatedNumberPool() {
    accumulatedDrawnNumbers_.clear();
    
    std::cout << "Accumulated board state reset" << std::endl;
}

void FloorManager::applyStageRewards(BingoGame* game, const StageRewards& rewards) {
    if (!game) return;
    
    std::cout << "\n=== STAGE REWARDS ===" << std::endl;
    
    if (rewards.scoreBonus > 0) {
        game->addScore(rewards.scoreBonus);
        std::cout << "Score Bonus: +" << rewards.scoreBonus << " points" << std::endl;
    }
    
    if (rewards.healthBonus > 0) {
        game->gainCoins(rewards.healthBonus);
        std::cout << "Coin Bonus: +" << rewards.healthBonus << " coins" << std::endl;
    }
    
    for (const auto& relicType : rewards.relics) {
        auto relic = game->getRelicManager()->createRelic(relicType);
        if (relic && game->addRelic(relic)) {
            std::cout << "Relic Reward: " << relic->getName() << std::endl;
        }
    }
    
    for (const auto& item : rewards.specialItems) {
        std::cout << "Special Item: " << item << std::endl;
        // TODO: Implement special item effects
    }
}

void FloorManager::applyBossEffects(BingoGame* game, const BossEffects& effects) {
    if (!game) return;
    
    std::cout << "\n=== BOSS EFFECTS ACTIVATED ===" << std::endl;
    
    if (effects.extraTurns > 0) {
        game->setMaxTurns(game->getMaxTurns() + effects.extraTurns);
        game->setTurnsRemaining(game->getTurnsRemaining() + effects.extraTurns);
        std::cout << "Extra Turns: +" << effects.extraTurns << std::endl;
    }
    
    if (effects.enhancedScoring) {
        std::cout << "Enhanced Scoring: Active" << std::endl;
    }
    
    if (effects.patternBonus) {
        std::cout << "Pattern Bonus: Active" << std::endl;
    }
    
    if (effects.enhancedMultipliers) {
        std::cout << "Enhanced Multipliers: Active" << std::endl;
    }
    
    if (effects.ultimateChallenge) {
        std::cout << "ULTIMATE CHALLENGE MODE: Active" << std::endl;
    }
}

const Floor* FloorManager::getCurrentFloor() const {
    if (currentFloorId_ < 1 || currentFloorId_ > static_cast<int>(floors_.size())) {
        return nullptr;
    }
    return &floors_[currentFloorId_ - 1];
}

const Stage* FloorManager::getCurrentStage() const {
    const Floor* floor = getCurrentFloor();
    if (!floor || currentStageId_ < 1 || currentStageId_ > static_cast<int>(floor->stages.size())) {
        return nullptr;
    }
    return &floor->stages[currentStageId_ - 1];
}

bool FloorManager::isBoardAccumulationActive() const {
    const Stage* stage = getCurrentStage();
    return boardAccumulationEnabled_ && stage && stage->boardPersistence;
}

bool FloorManager::isFinalBoss() const {
    const Stage* stage = getCurrentStage();
    return stage && stage->type == StageType::FINAL_BOSS;
}

bool FloorManager::isFloorComplete() const {
    const Floor* floor = getCurrentFloor();
    return floor && currentStageId_ > static_cast<int>(floor->stages.size());
}

bool FloorManager::isGameComplete() const {
    return currentFloorId_ > static_cast<int>(floors_.size());
}

float FloorManager::getOverallProgress() const {
    if (floors_.empty()) return 0.0f;
    
    float totalStages = 0;
    float completedStages = 0;
    
    for (int f = 0; f < static_cast<int>(floors_.size()); ++f) {
        const auto& floor = floors_[f];
        totalStages += floor.stages.size();
        
        if (f + 1 < currentFloorId_) {
            // Completely finished floor
            completedStages += floor.stages.size();
        } else if (f + 1 == currentFloorId_) {
            // Currently on this floor
            completedStages += std::max(0, currentStageId_ - 1);
        }
    }
    
    return totalStages > 0 ? completedStages / totalStages : 0.0f;
}

std::string FloorManager::getProgressString() const {
    const Floor* floor = getCurrentFloor();
    const Stage* stage = getCurrentStage();
    
    if (!floor || !stage) {
        return "Unknown Progress";
    }
    
    return "Floor " + std::to_string(currentFloorId_) + "/" + std::to_string(floors_.size()) +
           ", Stage " + std::to_string(currentStageId_) + "/" + std::to_string(floor->stages.size()) +
           " - " + stage->name;
}

std::string FloorManager::getPatternDescription(const std::string& pattern) const {
    auto it = patternDefinitions_.find(pattern);
    return it != patternDefinitions_.end() ? it->second : "Unknown pattern";
}

bool FloorManager::validateFloorConfig() const {
    if (floors_.empty()) {
        std::cerr << "No floors configured" << std::endl;
        return false;
    }
    
    for (const auto& floor : floors_) {
        if (floor.stages.empty()) {
            std::cerr << "Floor " << floor.floorId << " has no stages" << std::endl;
            return false;
        }
        
        if (floor.stages.size() != 3) {
            std::cerr << "Floor " << floor.floorId << " should have exactly 3 stages" << std::endl;
            return false;
        }
        
        // Check if last stage is a boss
        const auto& lastStage = floor.stages.back();
        if (lastStage.type != StageType::BOSS && lastStage.type != StageType::FINAL_BOSS) {
            std::cerr << "Floor " << floor.floorId << " last stage should be a boss" << std::endl;
            return false;
        }
    }
    
    return true;
}

void FloorManager::resetCurrentProgress() {
    currentFloorId_ = 1;
    currentStageId_ = 1;
    resetAccumulatedBoard();
}
