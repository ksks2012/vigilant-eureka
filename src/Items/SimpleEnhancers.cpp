#include "Items/SimpleEnhancers.h"
#include "Game/BingoBoard.h"
#include "Config/GameConfig.h"
#include <iostream>
#include <random>

// Gold Coin Implementation
GoldCoin::GoldCoin()
    : ScoreEnhancer("Gold Coin", "Matched cell gets bonus points",
                    EnhancerType::SCORE_BOOST, EnhancerRarity::COMMON, 100) {
}

int GoldCoin::onCellMatched(int baseScore) {
    auto& config = GameConfig::getInstance();
    int bonus = config.getGoldCoinBonus();
    std::cout << "Gold Coin: +" << baseScore + bonus << " points!\n";
    return baseScore + bonus;
}

std::string GoldCoin::getEffectDescription() const {
    return "Matched cell +20 points";
}

std::shared_ptr<ScoreEnhancer> GoldCoin::clone() const {
    return std::make_shared<GoldCoin>(*this);
}

// Multiplier Mirror Implementation
MultiplierMirror::MultiplierMirror()
    : ScoreEnhancer("Multiplier Mirror", "Current line multiplier bonus",
                    EnhancerType::MULTIPLIER, EnhancerRarity::RARE, 200) {
}

float MultiplierMirror::onLineCompleted(float multiplier) {
    auto& config = GameConfig::getInstance();
    float bonus = config.getMultiplierMirrorBonus();
    float newMultiplier = multiplier + bonus;
    std::cout << "Multiplier Mirror: x" << multiplier << " -> x" << newMultiplier << "!\n";
    return newMultiplier;
}

std::string MultiplierMirror::getEffectDescription() const {
    return "Line multiplier +0.5x";
}

std::shared_ptr<ScoreEnhancer> MultiplierMirror::clone() const {
    return std::make_shared<MultiplierMirror>(*this);
}

// Lucky Star Implementation
LuckyStar::LuckyStar()
    : ScoreEnhancer("Lucky Star", "Provides additional score multipliers",
                    EnhancerType::SCORE_BOOST, EnhancerRarity::COMMON, 120) {
}

int LuckyStar::onCellMatched(int baseScore) {
    auto& config = GameConfig::getInstance();
    int bonusPoints = config.getLuckyStarBonus();
    int newScore = baseScore + bonusPoints;
    std::cout << "Lucky Star: +" << bonusPoints << " bonus points! Total: " << newScore << "\n";
    return newScore;
}

std::string LuckyStar::getEffectDescription() const {
    return "Matched cell +10% bonus";
}

std::shared_ptr<ScoreEnhancer> LuckyStar::clone() const {
    return std::make_shared<LuckyStar>(*this);
}

// Line Gem Implementation
LineGem::LineGem()
    : ScoreEnhancer("Line Gem", "When matched, randomly fill 1 empty cell",
                    EnhancerType::LINE_ASSIST, EnhancerRarity::RARE, 180) {
}

int LineGem::onCellMatched(int baseScore) {
    std::cout << "Line Gem: Filling a random empty cell!\n";
    // TODO: Implement random cell filling
    return baseScore;
}

std::string LineGem::getEffectDescription() const {
    return "Fill 1 random empty cell";
}

std::shared_ptr<ScoreEnhancer> LineGem::clone() const {
    return std::make_shared<LineGem>(*this);
}

// Score Bomb Implementation
ScoreBomb::ScoreBomb()
    : ScoreEnhancer("Score Bomb", "Gets 50 points but destroys this cell",
                    EnhancerType::SPECIAL, EnhancerRarity::RARE, 150), hasExploded_(false) {
}

int ScoreBomb::onCellMatched(int /*baseScore*/) {
    if (!hasExploded_) {
        hasExploded_ = true;
        std::cout << "Score Bomb: BOOM! +50 points! Cell destroyed!\n";
        return 50;
    }
    return 0;
}

std::string ScoreBomb::getEffectDescription() const {
    return "50 points (destroys cell)";
}

std::shared_ptr<ScoreEnhancer> ScoreBomb::clone() const {
    return std::make_shared<ScoreBomb>(*this);
}

// Wild Card Implementation
WildCard::WildCard()
    : ScoreEnhancer("Wild Card", "Match any number, get 10-30 random points",
                    EnhancerType::SPECIAL, EnhancerRarity::EPIC, 250) {
}

int WildCard::onCellMatched(int /*baseScore*/) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10, 30);
    
    int randomPoints = dis(gen);
    std::cout << "Wild Card: +" << randomPoints << " random points!\n";
    return randomPoints;
}

std::string WildCard::getEffectDescription() const {
    return "Match any number, 10-30 points";
}

std::shared_ptr<ScoreEnhancer> WildCard::clone() const {
    return std::make_shared<WildCard>(*this);
}

// Double Cell Implementation
DoubleCell::DoubleCell()
    : ScoreEnhancer("Double Cell", "Matched cell score x2",
                    EnhancerType::MULTIPLIER, EnhancerRarity::RARE, 160) {
}

int DoubleCell::onCellMatched(int baseScore) {
    int newScore = baseScore * 2;
    std::cout << "Double Cell: " << baseScore << " -> " << newScore << " points!\n";
    return newScore;
}

std::string DoubleCell::getEffectDescription() const {
    return "Matched cell score x2";
}

std::shared_ptr<ScoreEnhancer> DoubleCell::clone() const {
    return std::make_shared<DoubleCell>(*this);
}

// Line Accelerator Implementation
LineAccelerator::LineAccelerator()
    : ScoreEnhancer("Line Accelerator", "After completing line, draw extra number",
                    EnhancerType::SPECIAL, EnhancerRarity::EPIC, 300) {
}

float LineAccelerator::onLineCompleted(float multiplier) {
    std::cout << "Line Accelerator: Extra number will be drawn!\n";
    // TODO: Implement extra number drawing
    return multiplier;
}

std::string LineAccelerator::getEffectDescription() const {
    return "Line completion draws extra number";
}

std::shared_ptr<ScoreEnhancer> LineAccelerator::clone() const {
    return std::make_shared<LineAccelerator>(*this);
}

// Stabilizer Implementation
Stabilizer::Stabilizer()
    : ScoreEnhancer("Stabilizer", "Can hold +1 extra number (max 3)",
                    EnhancerType::SPECIAL, EnhancerRarity::RARE, 200) {
}

void Stabilizer::onTurnStart() {
    std::cout << "Stabilizer: Can hold 1 extra number!\n";
    // TODO: Implement extra hold capacity
}

std::string Stabilizer::getEffectDescription() const {
    return "Hold capacity +1 (max 3)";
}

std::shared_ptr<ScoreEnhancer> Stabilizer::clone() const {
    return std::make_shared<Stabilizer>(*this);
}

// Full Board Core Implementation
FullBoardCore::FullBoardCore()
    : ScoreEnhancer("Full Board Core", "Full bingo gets +200 bonus",
                    EnhancerType::SCORE_BOOST, EnhancerRarity::EPIC, 400) {
}

int FullBoardCore::onLineBonus(int bonus) {
    if (bonus >= 500) { // Assuming 500+ is full bingo bonus
        std::cout << "Full Board Core: +200 full bingo bonus!\n";
        return bonus + 200;
    }
    return bonus;
}

std::string FullBoardCore::getEffectDescription() const {
    return "Full bingo +200 bonus";
}

std::shared_ptr<ScoreEnhancer> FullBoardCore::clone() const {
    return std::make_shared<FullBoardCore>(*this);
}
