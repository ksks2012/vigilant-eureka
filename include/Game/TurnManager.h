#pragma once

#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <map>
#include <nlohmann/json.hpp>

// Forward declaration
class BingoGame;

/**
 * Effect that can be applied during turns
 */
struct TurnEffect {
    std::string id;                    // Unique identifier from JSON
    std::string name;
    std::string description;
    int duration;                      // Original duration (-1 for permanent)
    int turnsRemaining;               // Current remaining turns
    bool stackable;                   // Can multiple instances exist
    int stackCount;                   // Number of stacks
    
    // Configuration data
    nlohmann::json originalConfig;     // Original JSON configuration
    std::map<std::string, double> parameters;  // Resolved parameters
    
    // Callback functions (populated from JSON)
    std::function<void(BingoGame*)> onTurnStart;
    std::function<void(BingoGame*)> onTurnEnd;
    std::function<void(BingoGame*)> onApply;    // When effect is first applied
    std::function<void(BingoGame*)> onExpire;   // When effect expires
    
    // Visual data
    std::string color;
    std::string icon;
    
    // Source tracking
    std::string sourceEnhancerId;     // Which enhancer created this effect
    
    // Constructors
    TurnEffect();
    TurnEffect(const std::string& effectName, const std::string& desc, int effectDuration = 1);
    
    // Copy constructor and assignment
    TurnEffect(const TurnEffect& other) = default;
    TurnEffect& operator=(const TurnEffect& other) = default;
    
    // JSON serialization
    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json& json);
    
    // Utility
    bool isPermanent() const { return duration == -1; }
    bool isExpired() const { return !isPermanent() && turnsRemaining <= 0; }
    void decrementDuration() { if (turnsRemaining > 0) turnsRemaining--; }
};

/**
 * Factory for creating turn effects from JSON configuration
 */
class TurnEffectFactory {
private:
    nlohmann::json effectConfigs_;
    std::map<std::string, std::function<std::function<void(BingoGame*)>(const nlohmann::json&)>> actionCreators_;
    
public:
    TurnEffectFactory();
    
    // Configuration management
    bool loadEffectConfigs(const std::string& filename);
    void reloadConfigs();
    
    // Effect creation
    TurnEffect createEffect(const std::string& effectId, 
                           const std::map<std::string, double>& overrideParams = {},
                           const std::string& sourceEnhancerId = "");
    
    // Validation
    bool validateEffectConfig(const nlohmann::json& config);
    std::vector<std::string> getAvailableEffects() const;
    bool effectExists(const std::string& effectId) const;
    
private:
    void registerActionCreators();
    std::function<void(BingoGame*)> createActionFromJson(const nlohmann::json& actionConfig, 
                                                        const std::map<std::string, double>& params);
    double resolveParameter(const std::string& paramStr, const std::map<std::string, double>& params);
};

/**
 * Manages turn-based effects and game flow
 */
class TurnManager {
private:
    std::vector<TurnEffect> activeEffects_;
    int currentTurn_;
    bool turnInProgress_;
    
    // JSON configuration support
    std::unique_ptr<TurnEffectFactory> effectFactory_;
    
public:
    TurnManager();
    ~TurnManager();
    
    // Core turn management
    void startTurn(BingoGame* game);
    void endTurn(BingoGame* game);
    void reset();
    
    // Effect management (enhanced with JSON support)
    void addEffect(const TurnEffect& effect, BingoGame* game = nullptr);
    void addEffect(const std::string& effectId, 
                  const std::map<std::string, double>& overrideParams = {},
                  const std::string& sourceEnhancerId = "");
    void removeEffect(const std::string& effectId);
    void removeEffectsFromSource(const std::string& sourceEnhancerId);
    void removeAllEffects();
    
    // Effect queries
    bool hasEffect(const std::string& effectId) const;
    int getEffectStackCount(const std::string& effectId) const;
    std::vector<TurnEffect> getActiveEffects() const;
    std::vector<TurnEffect> getEffectsFromSource(const std::string& sourceEnhancerId) const;
    
    // Configuration management
    bool loadEffectConfigurations(const std::string& configPath);
    void reloadConfigurations();
    
    // State queries
    int getCurrentTurn() const { return currentTurn_; }
    bool isTurnInProgress() const { return turnInProgress_; }
    size_t getActiveEffectCount() const { return activeEffects_.size(); }
    
    // JSON serialization for save/load
    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json& json);
    
    // Utility
    void printActiveEffects() const;
    std::string getEffectsSummary() const;
    
    // Predefined effect creators (kept for backward compatibility)
    static TurnEffect createBurnEffect(int damage, int duration = 3);
    static TurnEffect createFreezeEffect(int duration = 1);
    static TurnEffect createBlessingEffect(float multiplier, int duration = 2);
    static TurnEffect createShieldEffect(int shieldAmount, int duration = 3);
    static TurnEffect createExtraTurnEffect(int extraTurns);
    
private:
    void processEffectExpiration(BingoGame* game);
    void updateEffectDurations();
    void stackEffect(const TurnEffect& newEffect);
};
