#pragma once

#include "ScoreEnhancer.h"

// 1. Gold Coin: Matched cell gets +20 points
class GoldCoin : public ScoreEnhancer {
public:
    GoldCoin();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 2. Multiplier Mirror: Current line multiplier +0.5
class MultiplierMirror : public ScoreEnhancer {
public:
    MultiplierMirror();
    float onLineCompleted(float multiplier) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 3. Lucky Star: Matched cell gets +10% bonus
class LuckyStar : public ScoreEnhancer {
public:
    LuckyStar();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 4. Line Gem: When matched, randomly fill 1 empty cell
class LineGem : public ScoreEnhancer {
public:
    LineGem();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 5. Score Bomb: Gets 50 points but destroys this cell
class ScoreBomb : public ScoreEnhancer {
private:
    bool hasExploded_;

public:
    ScoreBomb();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 6. Wild Card: Match any number, get 10-30 random points
class WildCard : public ScoreEnhancer {
public:
    WildCard();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 7. Double Cell: Matched cell score x2
class DoubleCell : public ScoreEnhancer {
public:
    DoubleCell();
    int onCellMatched(int baseScore) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 8. Line Accelerator: After completing line, draw extra number
class LineAccelerator : public ScoreEnhancer {
public:
    LineAccelerator();
    float onLineCompleted(float multiplier) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 9. Stabilizer: Can hold +1 extra number (max 3)
class Stabilizer : public ScoreEnhancer {
public:
    Stabilizer();
    void onTurnStart() override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};

// 10. Full Board Core: Full bingo gets +200 bonus
class FullBoardCore : public ScoreEnhancer {
public:
    FullBoardCore();
    int onLineBonus(int bonus) override;
    std::string getEffectDescription() const override;
    std::shared_ptr<ScoreEnhancer> clone() const override;
};
