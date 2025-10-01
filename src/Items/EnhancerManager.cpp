#include "Items/EnhancerManager.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <functional>

EnhancerManager::EnhancerManager() {
    enhancers_.reserve(MAX_ENHANCERS);
    initializeFactory();
}

bool EnhancerManager::addEnhancer(std::shared_ptr<ScoreEnhancer> enhancer) {
    if (!canAddEnhancer() || !enhancer) {
        return false;
    }
    
    enhancers_.push_back(enhancer);
    std::cout << "Added enhancer: " << enhancer->getName() << "\n";
    return true;
}

void EnhancerManager::removeEnhancer(size_t index) {
    if (index < enhancers_.size()) {
        std::cout << "Removed enhancer: " << enhancers_[index]->getName() << "\n";
        enhancers_.erase(enhancers_.begin() + index);
    }
}

void EnhancerManager::clearEnhancers() {
    enhancers_.clear();
    std::cout << "All enhancers cleared.\n";
}

const std::vector<std::shared_ptr<ScoreEnhancer>>& EnhancerManager::getEnhancers() const {
    return enhancers_;
}

size_t EnhancerManager::getEnhancerCount() const {
    return enhancers_.size();
}

bool EnhancerManager::canAddEnhancer() const {
    return enhancers_.size() < MAX_ENHANCERS;
}

int EnhancerManager::processCellMatched(int baseScore) {
    int finalScore = baseScore;
    
    for (auto& enhancer : enhancers_) {
        finalScore = enhancer->onCellMatched(finalScore);
    }
    
    return finalScore;
}

float EnhancerManager::processLineCompleted(float multiplier) {
    float finalMultiplier = multiplier;
    
    for (auto& enhancer : enhancers_) {
        finalMultiplier = enhancer->onLineCompleted(finalMultiplier);
    }
    
    return finalMultiplier;
}

int EnhancerManager::processLineBonus(int bonus) {
    int finalBonus = bonus;
    
    for (auto& enhancer : enhancers_) {
        finalBonus = enhancer->onLineBonus(finalBonus);
    }
    
    return finalBonus;
}

void EnhancerManager::processTurnStart() {
    for (auto& enhancer : enhancers_) {
        enhancer->onTurnStart();
    }
}

void EnhancerManager::processTurnEnd() {
    for (auto& enhancer : enhancers_) {
        enhancer->onTurnEnd();
    }
}

std::shared_ptr<ScoreEnhancer> EnhancerManager::createEnhancer(const std::string& type) {
    auto it = enhancerFactory_.find(type);
    if (it != enhancerFactory_.end()) {
        return it->second();
    }
    return nullptr;
}

std::vector<std::shared_ptr<ScoreEnhancer>> EnhancerManager::generateShopEnhancers(int count) {
    std::vector<std::shared_ptr<ScoreEnhancer>> shopEnhancers;
    std::vector<std::string> availableTypes;
    
    // Collect all available enhancer types
    for (const auto& pair : enhancerFactory_) {
        availableTypes.push_back(pair.first);
    }
    
    if (availableTypes.empty()) {
        return shopEnhancers;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int i = 0; i < count; ++i) {
        std::uniform_int_distribution<> dis(0, availableTypes.size() - 1);
        std::string selectedType = availableTypes[dis(gen)];
        
        auto enhancer = createEnhancer(selectedType);
        if (enhancer) {
            shopEnhancers.push_back(enhancer);
        }
    }
    
    return shopEnhancers;
}

void EnhancerManager::printEnhancers() const {
    std::cout << "\n=== Current Enhancers (" << enhancers_.size() << "/" << MAX_ENHANCERS << ") ===\n";
    
    if (enhancers_.empty()) {
        std::cout << "No enhancers equipped.\n";
        return;
    }
    
    for (size_t i = 0; i < enhancers_.size(); ++i) {
        const auto& enhancer = enhancers_[i];
        std::cout << (i + 1) << ". " << enhancer->getName() 
                  << " - " << enhancer->getEffectDescription()
                  << " (Cost: " << enhancer->getCost() << ")\n";
    }
    std::cout << "\n";
}

int EnhancerManager::getTotalValue() const {
    int totalValue = 0;
    for (const auto& enhancer : enhancers_) {
        totalValue += enhancer->getCost();
    }
    return totalValue;
}

void EnhancerManager::initializeFactory() {
    enhancerFactory_["GoldCoin"] = []() { return std::make_shared<GoldCoin>(); };
    enhancerFactory_["MultiplierMirror"] = []() { return std::make_shared<MultiplierMirror>(); };
    enhancerFactory_["LuckyStar"] = []() { return std::make_shared<LuckyStar>(); };
    enhancerFactory_["LineGem"] = []() { return std::make_shared<LineGem>(); };
    enhancerFactory_["ScoreBomb"] = []() { return std::make_shared<ScoreBomb>(); };
    enhancerFactory_["WildCard"] = []() { return std::make_shared<WildCard>(); };
    enhancerFactory_["DoubleCell"] = []() { return std::make_shared<DoubleCell>(); };
    enhancerFactory_["LineAccelerator"] = []() { return std::make_shared<LineAccelerator>(); };
    enhancerFactory_["Stabilizer"] = []() { return std::make_shared<Stabilizer>(); };
    enhancerFactory_["FullBoardCore"] = []() { return std::make_shared<FullBoardCore>(); };
}
