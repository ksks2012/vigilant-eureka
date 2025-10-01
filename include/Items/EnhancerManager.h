#pragma once

#include "Items/SimpleEnhancers.h"
#include <vector>
#include <memory>
#include <string>
#include <map>
#include <functional>

class EnhancerManager {
public:
    EnhancerManager();
    ~EnhancerManager() = default;

    // Core functionality
    bool addEnhancer(std::shared_ptr<ScoreEnhancer> enhancer);
    void removeEnhancer(size_t index);
    void clearEnhancers();
    
    // Getters
    const std::vector<std::shared_ptr<ScoreEnhancer>>& getEnhancers() const;
    size_t getEnhancerCount() const;
    bool canAddEnhancer() const;
    
    // Event handlers (called from game logic)
    int processCellMatched(int baseScore);
    float processLineCompleted(float multiplier);
    int processLineBonus(int bonus);
    void processTurnStart();
    void processTurnEnd();
    
    // Enhancer creation (shop system)
    std::shared_ptr<ScoreEnhancer> createEnhancer(const std::string& type);
    std::vector<std::shared_ptr<ScoreEnhancer>> generateShopEnhancers(int count = 3);
    
    // Status
    void printEnhancers() const;
    int getTotalValue() const;

private:
    static const size_t MAX_ENHANCERS = 5;
    std::vector<std::shared_ptr<ScoreEnhancer>> enhancers_;
    std::map<std::string, std::function<std::shared_ptr<ScoreEnhancer>()>> enhancerFactory_;
    
    void initializeFactory();
};
