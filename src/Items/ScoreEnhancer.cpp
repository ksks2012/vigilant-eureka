#include "Items/ScoreEnhancer.h"
#include "Items/SimpleEnhancers.h"

ScoreEnhancer::ScoreEnhancer(const std::string& name, const std::string& description,
                            EnhancerType type, EnhancerRarity rarity, int cost)
    : name_(name), description_(description), type_(type), rarity_(rarity),
      cost_(cost), isActive_(false) {
}

std::string ScoreEnhancer::getRarityString() const {
    switch (rarity_) {
        case EnhancerRarity::COMMON: return "Common";
        case EnhancerRarity::RARE: return "Rare";
        case EnhancerRarity::EPIC: return "Epic";
        default: return "Unknown";
    }
}

// Factory function implementation
std::shared_ptr<ScoreEnhancer> createEnhancer(const std::string& enhancerName) {
    if (enhancerName == "Gold Coin") return std::make_shared<GoldCoin>();
    if (enhancerName == "Multiplier Mirror") return std::make_shared<MultiplierMirror>();
    if (enhancerName == "Lucky Star") return std::make_shared<LuckyStar>();
    if (enhancerName == "Line Gem") return std::make_shared<LineGem>();
    if (enhancerName == "Score Bomb") return std::make_shared<ScoreBomb>();
    if (enhancerName == "Wild Card") return std::make_shared<WildCard>();
    if (enhancerName == "Double Cell") return std::make_shared<DoubleCell>();
    if (enhancerName == "Line Accelerator") return std::make_shared<LineAccelerator>();
    if (enhancerName == "Stabilizer") return std::make_shared<Stabilizer>();
    if (enhancerName == "Full Board Core") return std::make_shared<FullBoardCore>();
    
    return nullptr;
}
