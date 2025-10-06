#pragma once

#include <vector>
#include <string>
#include <functional>
#include <memory>

// Forward declaration
class BingoGame;

/**
 * Effect that can be applied during turns
 */
struct TurnEffect {
    std::string name;
    std::string description;
    int duration;  // -1 for permanent effects
    int turnsRemaining;
    
    std::function<void(BingoGame*)> onTurnStart;
    std::function<void(BingoGame*)> onTurnEnd;
    std::function<void(BingoGame*)> onApply;    // When effect is first applied
    std::function<void(BingoGame*)> onExpire;   // When effect expires
    
    // Constructor
    TurnEffect(const std::string& effectName, const std::string& desc, int effectDuration = 1)
        : name(effectName), description(desc), duration(effectDuration), turnsRemaining(effectDuration) {}
    
    // Copy constructor
    TurnEffect(const TurnEffect& other) = default;
    TurnEffect& operator=(const TurnEffect& other) = default;
    
    bool isPermanent() const { return duration == -1; }
    bool isExpired() const { return !isPermanent() && turnsRemaining <= 0; }
};

/**
 * Manages turn-based effects and game flow
 */
class TurnManager {
private:
    std::vector<TurnEffect> activeEffects_;
    int currentTurn_;
    bool turnInProgress_;
    
public:
    TurnManager();
    ~TurnManager() = default;
    
    // Core turn management
    void startTurn(BingoGame* game);
    void endTurn(BingoGame* game);
    
    // Effect management
    void addEffect(const TurnEffect& effect, BingoGame* game = nullptr);
    void removeEffect(const std::string& name);
    void removeAllEffects();
    void updateEffectDurations();
    void processExpiredEffects(BingoGame* game);
    
    // Query methods
    bool hasEffect(const std::string& name) const;
    const TurnEffect* getEffect(const std::string& name) const;
    const std::vector<TurnEffect>& getActiveEffects() const { return activeEffects_; }
    int getCurrentTurn() const { return currentTurn_; }
    bool isTurnInProgress() const { return turnInProgress_; }
    
    // Utility methods
    void reset();
    std::string getEffectsDescription() const;
    void printActiveEffects() const;
    
    // Predefined effect creators
    static TurnEffect createBurnEffect(int damage, int duration = 3);
    static TurnEffect createFreezeEffect(int duration = 1);
    static TurnEffect createBlessingEffect(float multiplier, int duration = 2);
    static TurnEffect createShieldEffect(int shieldAmount, int duration = 3);
    static TurnEffect createExtraTurnEffect(int extraTurns);
};
