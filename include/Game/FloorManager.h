#pragma once

#include <nlohmann/json.hpp>
#include <vector>
#include <string>
#include <memory>

// Forward declarations
class BingoGame;
class BingoBoard;

enum class StageType {
    NORMAL,
    ELITE,
    BOSS,
    FINAL_BOSS
};

enum class VictoryCondition {
    SCORE_REQUIREMENT,
    COMPLETE_LINE,
    COMPLETE_TWO_LINES,
    COMPLETE_THREE_LINES,
    COMPLETE_FOUR_LINES,
    COMPLETE_FULL_BOARD,
    COMPLETE_CROSS_PATTERN,
    COMPLETE_CORNERS,
    COMPLETE_PLUS_SIGN,
    COMPLETE_FRAME,
    COMPLETE_PERFECT_PATTERN
};

struct StageRewards {
    int scoreBonus;
    int healthBonus;  // Now represents coin bonus
    std::vector<std::string> enhancers;
    std::vector<std::string> specialItems;
};

struct VictoryConditions {
    int scoreRequirement;
    std::vector<VictoryCondition> alternativeConditions;
    int turnsLimit;
};

struct BossEffects {
    bool enhancedScoring;
    int extraTurns;
    bool patternBonus;
    bool enhancedMultipliers;
    bool ultimateChallenge;
    bool allPatternsActive;
    bool enhancedEverything;
    std::vector<std::string> specialPatterns;
};

struct Stage {
    int stageId;
    StageType type;
    std::string name;
    std::string description;
    VictoryConditions victoryConditions;
    StageRewards rewards;
    bool boardPersistence;
    std::unique_ptr<BossEffects> bossEffects; // Only for boss stages
};

struct Floor {
    int floorId;
    std::string name;
    std::string description;
    std::vector<Stage> stages;
};

class FloorManager {
public:
    FloorManager();
    ~FloorManager() = default;
    
    // Configuration loading
    bool loadFloorsConfig(const std::string& configPath = "config/floors_config.json");
    
    // Floor management
    bool startFloor(int floorId);
    bool startStage(int floorId, int stageId);
    bool advanceToNextStage();
    bool completeCurrentStage();
    
    // Victory condition checking
    bool checkVictoryConditions(const BingoGame* game) const;
    bool checkSpecificCondition(VictoryCondition condition, const BingoGame* game) const;
    
    // Board accumulation system
    void preserveBoard(const BingoBoard* board);
    void restoreBoard(BingoBoard* board) const;
    void resetAccumulatedBoard();       // Reset everything including board numbers
    void resetAccumulatedBoardState();  // Reset matches/score only, keep board numbers
    
    // Number pool preservation (for board persistence across stages)
    void preserveNumberPool(const class NumberDrawer* drawer);
    void restoreNumberPool(class NumberDrawer* drawer) const;
    void resetAccumulatedNumberPool();
    
    // Reward system
    void applyStageRewards(BingoGame* game, const StageRewards& rewards);
    void applyBossEffects(BingoGame* game, const BossEffects& effects);
    
    // Getters
    const Floor* getCurrentFloor() const;
    const Stage* getCurrentStage() const;
    int getCurrentFloorId() const { return currentFloorId_; }
    int getCurrentStageId() const { return currentStageId_; }
    int getTotalFloors() const { return static_cast<int>(floors_.size()); }
    bool isBoardAccumulationActive() const;
    bool isFinalBoss() const;
    
    // Progress tracking
    bool isFloorComplete() const;
    bool isGameComplete() const;
    float getOverallProgress() const;
    std::string getProgressString() const;
    
    // Configuration access
    const std::vector<Floor>& getAllFloors() const { return floors_; }
    std::string getPatternDescription(const std::string& pattern) const;
    
private:
    // Configuration data
    std::vector<Floor> floors_;
    nlohmann::json config_;
    std::map<std::string, std::string> patternDefinitions_;
    
    // Current state
    int currentFloorId_;
    int currentStageId_;
    
    // Board accumulation system
    std::vector<std::vector<int>> accumulatedBoardNumbers_;
    std::vector<std::pair<int, int>> accumulatedMatches_;
    int accumulatedScore_;
    bool boardAccumulationEnabled_;
    
    // Number pool accumulation system
    std::vector<int> accumulatedDrawnNumbers_;
    
    // Helper methods
    bool loadFloorData(const nlohmann::json& floorJson, Floor& floor);
    bool loadStageData(const nlohmann::json& stageJson, Stage& stage);
    VictoryCondition parseVictoryCondition(const std::string& conditionStr);
    StageType parseStageType(const std::string& typeStr);
    
    void resetCurrentProgress();
    bool validateFloorConfig() const;
};
