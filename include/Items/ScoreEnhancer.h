#pragma once

#include <string>
#include <memory>

enum class EnhancerType {
    SCORE_BOOST,    // Score boosting effects
    MULTIPLIER,     // Multiplier effects  
    LINE_ASSIST,    // Help with line completion
    SPECIAL         // Special mechanics
};

enum class EnhancerRarity {
    COMMON,
    RARE,
    EPIC
};

class BingoBoard; // Forward declaration

// Simplified enhancer system (like Balatro jokers)
class ScoreEnhancer {
protected:
    std::string name_;
    std::string description_;
    EnhancerType type_;
    EnhancerRarity rarity_;
    int cost_;
    bool isActive_;

public:
    ScoreEnhancer(const std::string& name, const std::string& description,
                  EnhancerType type, EnhancerRarity rarity, int cost = 100);
    
    virtual ~ScoreEnhancer() = default;
    
    // Getters
    const std::string& getName() const { return name_; }
    const std::string& getDescription() const { return description_; }
    EnhancerType getType() const { return type_; }
    EnhancerRarity getRarity() const { return rarity_; }
    int getCost() const { return cost_; }
    bool isActive() const { return isActive_; }
    
    // Core effects
    virtual int onCellMatched(int baseScore) { return baseScore; }
    virtual float onLineCompleted(float multiplier) { return multiplier; }
    virtual int onLineBonus(int bonus) { return bonus; }
    virtual void onTurnStart() {}
    virtual void onTurnEnd() {}
    
    // Utility
    virtual std::string getEffectDescription() const = 0;
    std::string getRarityString() const;
    virtual std::shared_ptr<ScoreEnhancer> clone() const = 0;
    
    void setActive(bool active) { isActive_ = active; }
};

// Factory function
std::shared_ptr<ScoreEnhancer> createEnhancer(const std::string& enhancerName);
