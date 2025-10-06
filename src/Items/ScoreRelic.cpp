#include "Items/ScoreRelic.h"
#include "Items/SimpleRelics.h"

ScoreRelic::ScoreRelic(const std::string& name, const std::string& description,
                       RelicType type, RelicRarity rarity, int cost)
    : name_(name), description_(description), type_(type), rarity_(rarity),
      cost_(cost), isActive_(false) {
}

std::string ScoreRelic::getRarityString() const {
    switch (rarity_) {
        case RelicRarity::COMMON: return "Common";
        case RelicRarity::RARE: return "Rare";
        case RelicRarity::EPIC: return "Epic";
        default: return "Unknown";
    }
}

// Factory function implementation
std::shared_ptr<ScoreRelic> createRelic(const std::string& relicName) {
    if (relicName == "Gold Coin") return std::make_shared<GoldCoin>();
    if (relicName == "Multiplier Mirror") return std::make_shared<MultiplierMirror>();
    if (relicName == "Lucky Star") return std::make_shared<LuckyStar>();
    if (relicName == "Line Gem") return std::make_shared<LineGem>();
    if (relicName == "Score Bomb") return std::make_shared<ScoreBomb>();
    if (relicName == "Wild Card") return std::make_shared<WildCard>();
    if (relicName == "Double Cell") return std::make_shared<DoubleCell>();
    if (relicName == "Line Accelerator") return std::make_shared<LineAccelerator>();
    if (relicName == "Stabilizer") return std::make_shared<Stabilizer>();
    if (relicName == "Full Board Core") return std::make_shared<FullBoardCore>();
    
    return nullptr;
}
