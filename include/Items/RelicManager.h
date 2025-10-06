#pragma once

#include "Items/SimpleRelics.h"
#include <vector>
#include <memory>
#include <string>
#include <map>
#include <functional>

class RelicManager {
public:
    RelicManager();
    ~RelicManager() = default;

    // Core functionality
    bool addRelic(std::shared_ptr<ScoreRelic> relic);
    void removeRelic(size_t index);
    void clearRelics();
    
    // Getters
    const std::vector<std::shared_ptr<ScoreRelic>>& getRelics() const;
    size_t getRelicCount() const;
    bool canAddRelic() const;
    
    // Event handlers (called from game logic)
    int processCellMatched(int baseScore);
    float processLineCompleted(float multiplier);
    int processLineBonus(int bonus);
    void processTurnStart();
    void processTurnEnd();
    
    // Relic creation (shop system)
    std::shared_ptr<ScoreRelic> createRelic(const std::string& type);
    std::vector<std::shared_ptr<ScoreRelic>> generateShopRelics(int count = 3);
    
    // Status
    void printRelics() const;
    int getTotalValue() const;

private:
    static const size_t MAX_RELICS = 5;
    std::vector<std::shared_ptr<ScoreRelic>> relics_;
    std::map<std::string, std::function<std::shared_ptr<ScoreRelic>()>> relicFactory_;
    
    void initializeFactory();
};
