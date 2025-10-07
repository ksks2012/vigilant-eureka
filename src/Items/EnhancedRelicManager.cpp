#include "Items/EnhancedRelicManager.h"
#include "Items/SimpleRelics.h"
#include <iostream>
#include <fstream>
#include <random>
#include <algorithm>

EnhancedRelicManager::EnhancedRelicManager() {
    legacyRelics_.reserve(MAX_RELICS);
    enhancedRelics_.reserve(MAX_RELICS);
    initializeLegacyFactory();
}

void EnhancedRelicManager::setItemFactory(std::shared_ptr<ItemFactory> factory) {
    itemFactory_ = factory;
}

void EnhancedRelicManager::setTriggerSystem(std::shared_ptr<TriggerSystem> triggerSystem) {
    triggerSystem_ = triggerSystem;
}

void EnhancedRelicManager::initializeLegacyFactory() {
    // Initialize legacy relic factory mappings (C++ classes)
    legacyFactory_["GoldCoin"] = []() { return std::make_shared<GoldCoin>(); };
    legacyFactory_["MultiplierMirror"] = []() { return std::make_shared<MultiplierMirror>(); };
    legacyFactory_["LuckyStar"] = []() { return std::make_shared<LuckyStar>(); };
    legacyFactory_["LineGem"] = []() { return std::make_shared<LineGem>(); };
    legacyFactory_["ScoreBomb"] = []() { return std::make_shared<ScoreBomb>(); };
    legacyFactory_["WildCard"] = []() { return std::make_shared<WildCard>(); };
    legacyFactory_["DoubleCell"] = []() { return std::make_shared<DoubleCell>(); };
    legacyFactory_["LineAccelerator"] = []() { return std::make_shared<LineAccelerator>(); };
    legacyFactory_["Stabilizer"] = []() { return std::make_shared<Stabilizer>(); };
    legacyFactory_["FullBoardCore"] = []() { return std::make_shared<FullBoardCore>(); };
    
    // Load legacy relic configurations from JSON (optional metadata)
    loadLegacyRelicConfigs();
}

bool EnhancedRelicManager::addEnhancedRelic(std::shared_ptr<EnhancedRelic> relic) {
    if (!relic || !canAddRelic()) {
        return false;
    }
    
    enhancedRelics_.push_back(relic);
    
    // Register with trigger system
    if (triggerSystem_) {
        triggerSystem_->registerItem(relic);
    }
    
    std::cout << "Added enhanced relic: " << relic->getName() << std::endl;
    return true;
}

void EnhancedRelicManager::removeEnhancedRelic(size_t index) {
    if (index >= enhancedRelics_.size()) {
        return;
    }
    
    auto relic = enhancedRelics_[index];
    
    // Unregister from trigger system
    if (triggerSystem_) {
        triggerSystem_->unregisterItem(relic);
    }
    
    std::cout << "Removed enhanced relic: " << relic->getName() << std::endl;
    enhancedRelics_.erase(enhancedRelics_.begin() + index);
}

bool EnhancedRelicManager::addLegacyRelic(std::shared_ptr<ScoreRelic> relic) {
    if (!relic || !canAddRelic()) {
        return false;
    }
    
    legacyRelics_.push_back(relic);
    std::cout << "Added legacy relic: " << relic->getName() << std::endl;
    return true;
}

void EnhancedRelicManager::removeLegacyRelic(size_t index) {
    if (index >= legacyRelics_.size()) {
        return;
    }
    
    std::cout << "Removed legacy relic: " << legacyRelics_[index]->getName() << std::endl;
    legacyRelics_.erase(legacyRelics_.begin() + index);
}

size_t EnhancedRelicManager::getTotalRelicCount() const {
    return legacyRelics_.size() + enhancedRelics_.size();
}

bool EnhancedRelicManager::canAddRelic() const {
    return getTotalRelicCount() < MAX_RELICS;
}

void EnhancedRelicManager::clearAllRelics() {
    // Unregister enhanced relics from trigger system
    if (triggerSystem_) {
        for (auto& relic : enhancedRelics_) {
            triggerSystem_->unregisterItem(relic);
        }
    }
    
    legacyRelics_.clear();
    enhancedRelics_.clear();
    std::cout << "All relics cleared" << std::endl;
}

std::shared_ptr<EnhancedRelic> EnhancedRelicManager::createEnhancedRelic(const std::string& templateId) {
    if (!itemFactory_) {
        std::cerr << "No item factory available for enhanced relic creation" << std::endl;
        return nullptr;
    }
    
    return itemFactory_->createRelic(templateId);
}

std::shared_ptr<ScoreRelic> EnhancedRelicManager::createLegacyRelic(const std::string& type) {
    auto it = legacyFactory_.find(type);
    if (it != legacyFactory_.end()) {
        return it->second();
    }
    return nullptr;
}

std::vector<std::shared_ptr<EnhancedRelic>> EnhancedRelicManager::generateEnhancedShopRelics(int count) {
    std::vector<std::shared_ptr<EnhancedRelic>> shopRelics;
    
    if (!itemFactory_) {
        return shopRelics;
    }
    
    auto availableRelics = itemFactory_->getAvailableRelics();
    if (availableRelics.empty()) {
        return shopRelics;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int i = 0; i < count && !availableRelics.empty(); ++i) {
        std::uniform_int_distribution<> dist(0, availableRelics.size() - 1);
        int index = dist(gen);
        
        auto relic = createEnhancedRelic(availableRelics[index]);
        if (relic) {
            shopRelics.push_back(relic);
        }
        
        // Remove selected relic to avoid duplicates (optional)
        // availableRelics.erase(availableRelics.begin() + index);
    }
    
    return shopRelics;
}

std::vector<std::shared_ptr<ScoreRelic>> EnhancedRelicManager::generateLegacyShopRelics(int count) {
    std::vector<std::shared_ptr<ScoreRelic>> shopRelics;
    std::vector<std::string> availableTypes;
    
    // Only include enabled legacy relics if config is loaded
    if (!legacyRelicConfigs_.empty()) {
        for (const auto& [relicId, config] : legacyRelicConfigs_) {
            if (legacyFactory_.find(relicId) != legacyFactory_.end()) {
                availableTypes.push_back(relicId);
            }
        }
    } else {
        // Fallback: use all factory relics
        for (const auto& [type, factory] : legacyFactory_) {
            availableTypes.push_back(type);
        }
    }
    
    if (availableTypes.empty()) {
        return shopRelics;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (int i = 0; i < count; ++i) {
        std::uniform_int_distribution<> dist(0, availableTypes.size() - 1);
        int index = dist(gen);
        
        auto relic = createLegacyRelic(availableTypes[index]);
        if (relic) {
            shopRelics.push_back(relic);
        }
    }
    
    return shopRelics;
}

void EnhancedRelicManager::loadLegacyRelicConfigs() {
    try {
        std::ifstream file("../config/enhanced_relic_cards_config.json");
        if (!file.is_open()) {
            std::cout << "Legacy relic config file not found, using defaults" << std::endl;
            return;
        }
        
        nlohmann::json configJson;
        file >> configJson;
        
        if (configJson.contains("legacy_relics")) {
            legacyRelicConfigs_.clear();
            for (const auto& [relicId, config] : configJson["legacy_relics"].items()) {
                if (config.contains("enabled") && config["enabled"].get<bool>()) {
                    legacyRelicConfigs_[relicId] = config;
                    std::cout << "Loaded legacy relic config: " << relicId << std::endl;
                }
            }
        }
        
        std::cout << "Loaded " << legacyRelicConfigs_.size() << " legacy relic configurations" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading legacy relic configs: " << e.what() << std::endl;
        std::cout << "Continuing with hardcoded legacy relic factory" << std::endl;
    }
}

// Legacy compatibility methods
int EnhancedRelicManager::processCellMatched(int baseScore) {
    int finalScore = baseScore;
    
    // Process legacy relics
    for (auto& relic : legacyRelics_) {
        finalScore = relic->onCellMatched(finalScore);
    }
    
    // Enhanced relics are handled through trigger system
    // Fire the "on_cell_matched" event elsewhere in the game
    
    return finalScore;
}

float EnhancedRelicManager::processLineCompleted(float multiplier) {
    float finalMultiplier = multiplier;
    
    // Process legacy relics
    for (auto& relic : legacyRelics_) {
        finalMultiplier = relic->onLineCompleted(finalMultiplier);
    }
    
    // Enhanced relics are handled through trigger system
    
    return finalMultiplier;
}

int EnhancedRelicManager::processLineBonus(int bonus) {
    int finalBonus = bonus;
    
    // Process legacy relics
    for (auto& relic : legacyRelics_) {
        finalBonus = relic->onLineBonus(finalBonus);
    }
    
    return finalBonus;
}

void EnhancedRelicManager::processTurnStart() {
    // Process legacy relics
    for (auto& relic : legacyRelics_) {
        relic->onTurnStart();
    }
    
    // Enhanced relics are handled through trigger system
}

void EnhancedRelicManager::processTurnEnd() {
    // Process legacy relics
    for (auto& relic : legacyRelics_) {
        relic->onTurnEnd();
    }
    
    // Enhanced relics are handled through trigger system
}

void EnhancedRelicManager::printAllRelics() const {
    std::cout << "\n=== All Relics (" << getTotalRelicCount() << "/" << MAX_RELICS << ") ===\n";
    
    if (getTotalRelicCount() == 0) {
        std::cout << "No relics equipped.\n";
        return;
    }
    
    size_t counter = 1;
    
    // Print legacy relics
    for (const auto& relic : legacyRelics_) {
        std::string rarityInfo = "";
        auto config = getLegacyRelicConfig(relic->getName());
        if (!config.empty() && config.contains("rarity")) {
            rarityInfo = " [" + config["rarity"].get<std::string>() + "]";
        }
        
        std::cout << counter++ << ". [LEGACY] " << relic->getName() 
                  << " - " << relic->getEffectDescription()
                  << " (Cost: " << relic->getCost() << ")" << rarityInfo << "\n";
    }
    
    // Print enhanced relics
    for (const auto& relic : enhancedRelics_) {
        std::string status = relic->isActive() ? "" : " [INACTIVE]";
        std::cout << counter++ << ". [ENHANCED] " << relic->getName()
                  << " - " << relic->getEffectDescription()
                  << " (Cost: " << relic->getCost() << ")" << status << "\n";
    }
    
    std::cout << "\n";
}

int EnhancedRelicManager::getTotalValue() const {
    int totalValue = 0;
    
    for (const auto& relic : legacyRelics_) {
        totalValue += relic->getCost();
    }
    
    for (const auto& relic : enhancedRelics_) {
        totalValue += relic->getCost();
    }
    
    return totalValue;
}

bool EnhancedRelicManager::isLegacyRelicEnabled(const std::string& relicId) const {
    auto it = legacyRelicConfigs_.find(relicId);
    if (it != legacyRelicConfigs_.end()) {
        return it->second.contains("enabled") && it->second["enabled"].get<bool>();
    }
    // If no config found, check if it exists in factory (default enabled)
    return legacyFactory_.find(relicId) != legacyFactory_.end();
}

nlohmann::json EnhancedRelicManager::getLegacyRelicConfig(const std::string& relicId) const {
    auto it = legacyRelicConfigs_.find(relicId);
    if (it != legacyRelicConfigs_.end()) {
        return it->second;
    }
    return nlohmann::json();
}

std::vector<std::string> EnhancedRelicManager::getAvailableLegacyRelics() const {
    std::vector<std::string> available;
    
    if (!legacyRelicConfigs_.empty()) {
        for (const auto& [relicId, config] : legacyRelicConfigs_) {
            if (isLegacyRelicEnabled(relicId)) {
                available.push_back(relicId);
            }
        }
    } else {
        // Fallback: return all factory relics
        for (const auto& [relicId, factory] : legacyFactory_) {
            available.push_back(relicId);
        }
    }
    
    return available;
}

nlohmann::json EnhancedRelicManager::toJson() const {
    nlohmann::json json;
    
    // Serialize legacy relics
    json["legacy_relics"] = nlohmann::json::array();
    for (const auto& relic : legacyRelics_) {
        nlohmann::json relicJson;
        relicJson["name"] = relic->getName();
        relicJson["description"] = relic->getDescription();
        relicJson["cost"] = relic->getCost();
        // Would need to map back to factory type
        json["legacy_relics"].push_back(relicJson);
    }
    
    // Serialize enhanced relics
    json["enhanced_relics"] = nlohmann::json::array();
    for (const auto& relic : enhancedRelics_) {
        json["enhanced_relics"].push_back(relic->toJson());
    }
    
    return json;
}

void EnhancedRelicManager::fromJson(const nlohmann::json& json) {
    clearAllRelics();
    
    // Deserialize legacy relics
    if (json.contains("legacy_relics")) {
        for (const auto& relicJson : json["legacy_relics"]) {
            // Would need implementation to recreate legacy relics from JSON
            // This requires mapping names back to factory types
        }
    }
    
    // Deserialize enhanced relics
    if (json.contains("enhanced_relics") && itemFactory_) {
        for (const auto& relicJson : json["enhanced_relics"]) {
            if (relicJson.contains("id")) {
                std::string relicId = relicJson["id"];
                auto relic = createEnhancedRelic(relicId);
                if (relic) {
                    // Restore relic state from JSON
                    // This would require additional implementation
                    addEnhancedRelic(relic);
                }
            }
        }
    }
}
