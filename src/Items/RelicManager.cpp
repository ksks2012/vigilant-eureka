#include "Items/RelicManager.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <functional>

RelicManager::RelicManager() {
    relics_.reserve(MAX_RELICS);
    initializeFactory();
}

bool RelicManager::addRelic(std::shared_ptr<ScoreRelic> relic) {
    if (!canAddRelic() || !relic) {
        return false;
    }
    
    relics_.push_back(relic);
    std::cout << "Added relic: " << relic->getName() << "\n";
    return true;
}

void RelicManager::removeRelic(size_t index) {
    if (index < relics_.size()) {
        std::cout << "Removed relic: " << relics_[index]->getName() << "\n";
        relics_.erase(relics_.begin() + index);
    }
}

void RelicManager::clearRelics() {
    relics_.clear();
    std::cout << "All relics cleared.\n";
}

const std::vector<std::shared_ptr<ScoreRelic>>& RelicManager::getRelics() const {
    return relics_;
}

size_t RelicManager::getRelicCount() const {
    return relics_.size();
}

bool RelicManager::canAddRelic() const {
    return relics_.size() < MAX_RELICS;
}

int RelicManager::processCellMatched(int baseScore) {
    int finalScore = baseScore;
    
    for (auto& relic : relics_) {
        finalScore = relic->onCellMatched(finalScore);
    }
    
    return finalScore;
}

float RelicManager::processLineCompleted(float multiplier) {
    float finalMultiplier = multiplier;
    
    for (auto& relic : relics_) {
        finalMultiplier = relic->onLineCompleted(finalMultiplier);
    }
    
    return finalMultiplier;
}

int RelicManager::processLineBonus(int bonus) {
    int finalBonus = bonus;
    
    for (auto& relic : relics_) {
        finalBonus = relic->onLineBonus(finalBonus);
    }
    
    return finalBonus;
}

void RelicManager::processTurnStart() {
    for (auto& relic : relics_) {
        relic->onTurnStart();
    }
}

void RelicManager::processTurnEnd() {
    for (auto& relic : relics_) {
        relic->onTurnEnd();
    }
}

std::shared_ptr<ScoreRelic> RelicManager::createRelic(const std::string& type) {
    auto it = relicFactory_.find(type);
    if (it != relicFactory_.end()) {
        return it->second();
    }
    return nullptr;
}

std::vector<std::shared_ptr<ScoreRelic>> RelicManager::generateShopRelics(int count) {
    std::vector<std::shared_ptr<ScoreRelic>> shopEnhancers;
    std::vector<std::string> availableTypes;
    
    // Collect all available relic types
    for (const auto& pair : relicFactory_) {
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
        
        auto relic = createRelic(selectedType);
        if (relic) {
            shopEnhancers.push_back(relic);
        }
    }
    
    return shopEnhancers;
}

void RelicManager::printRelics() const {
    std::cout << "\n=== Current Relics (" << relics_.size() << "/" << MAX_RELICS << ") ===\n";
    
    if (relics_.empty()) {
        std::cout << "No relics equipped.\n";
        return;
    }
    
    for (size_t i = 0; i < relics_.size(); ++i) {
        const auto& relic = relics_[i];
        std::cout << (i + 1) << ". " << relic->getName() 
                  << " - " << relic->getEffectDescription()
                  << " (Cost: " << relic->getCost() << ")\n";
    }
    std::cout << "\n";
}

int RelicManager::getTotalValue() const {
    int totalValue = 0;
    for (const auto& relic : relics_) {
        totalValue += relic->getCost();
    }
    return totalValue;
}

void RelicManager::initializeFactory() {
    relicFactory_["GoldCoin"] = []() { return std::make_shared<GoldCoin>(); };
    relicFactory_["MultiplierMirror"] = []() { return std::make_shared<MultiplierMirror>(); };
    relicFactory_["LuckyStar"] = []() { return std::make_shared<LuckyStar>(); };
    relicFactory_["LineGem"] = []() { return std::make_shared<LineGem>(); };
    relicFactory_["ScoreBomb"] = []() { return std::make_shared<ScoreBomb>(); };
    relicFactory_["WildCard"] = []() { return std::make_shared<WildCard>(); };
    relicFactory_["DoubleCell"] = []() { return std::make_shared<DoubleCell>(); };
    relicFactory_["LineAccelerator"] = []() { return std::make_shared<LineAccelerator>(); };
    relicFactory_["Stabilizer"] = []() { return std::make_shared<Stabilizer>(); };
    relicFactory_["FullBoardCore"] = []() { return std::make_shared<FullBoardCore>(); };
}
