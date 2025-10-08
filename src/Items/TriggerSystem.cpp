#include "Items/TriggerSystem.h"
#include "Game/BingoGame.h"
#include "Game/TurnManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>

// TriggerContext implementation
double TriggerContext::getNumeric(const std::string& key, double defaultValue) const {
    auto it = numericData.find(key);
    return (it != numericData.end()) ? it->second : defaultValue;
}

std::string TriggerContext::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = stringData.find(key);
    return (it != stringData.end()) ? it->second : defaultValue;
}

bool TriggerContext::getBoolean(const std::string& key, bool defaultValue) const {
    auto it = booleanData.find(key);
    return (it != booleanData.end()) ? it->second : defaultValue;
}

void TriggerContext::setNumeric(const std::string& key, double value) {
    numericData[key] = value;
}

void TriggerContext::setString(const std::string& key, const std::string& value) {
    stringData[key] = value;
}

void TriggerContext::setBoolean(const std::string& key, bool value) {
    booleanData[key] = value;
}

// TriggerableItem implementation
TriggerableItem::TriggerableItem(const std::string& id, const std::string& name)
    : id_(id), name_(name), cost_(0) {
}

void TriggerableItem::loadFromJson(const nlohmann::json& config) {
    if (config.contains("name")) name_ = config["name"];
    if (config.contains("description")) description_ = config["description"];
    if (config.contains("type")) type_ = config["type"];
    if (config.contains("rarity")) rarity_ = config["rarity"];
    if (config.contains("cost")) cost_ = config["cost"];
    
    if (config.contains("triggers")) {
        triggers_ = config["triggers"];
    }
    
    if (config.contains("parameters")) {
        for (const auto& [key, value] : config["parameters"].items()) {
            if (value.is_number()) {
                parameters_[key] = value.get<double>();
            }
        }
    }
    
    if (config.contains("state_tracking")) {
        for (const auto& [key, value] : config["state_tracking"].items()) {
            if (value.is_number()) {
                stateData_[key] = value.get<double>();
            }
        }
    }
}

nlohmann::json TriggerableItem::toJson() const {
    nlohmann::json json;
    json["id"] = id_;
    json["name"] = name_;
    json["description"] = description_;
    json["type"] = type_;
    json["rarity"] = rarity_;
    json["cost"] = cost_;
    json["triggers"] = triggers_;
    json["parameters"] = parameters_;
    json["state_tracking"] = stateData_;
    return json;
}

bool TriggerableItem::canTrigger(const std::string& eventType, const TriggerContext& context) const {
    if (!triggers_.contains(eventType)) {
        return false;
    }
    
    const auto& trigger = triggers_[eventType];
    
    // Check trigger conditions
    if (trigger.contains("trigger_condition")) {
        std::string condition = trigger["trigger_condition"];
        
        // Parse simple conditions (can be extended)
        if (condition.find(">=") != std::string::npos) {
            size_t pos = condition.find(">=");
            std::string leftSide = condition.substr(0, pos);
            std::string rightSide = condition.substr(pos + 2);
            
            // Trim spaces
            leftSide.erase(0, leftSide.find_first_not_of(" \t"));
            leftSide.erase(leftSide.find_last_not_of(" \t") + 1);
            rightSide.erase(0, rightSide.find_first_not_of(" \t"));
            rightSide.erase(rightSide.find_last_not_of(" \t") + 1);
            
            double leftValue = context.getNumeric(leftSide, 0.0);
            double rightValue = std::stod(rightSide);
            
            return leftValue >= rightValue;
        }
    }
    
    // Check probability-based triggers
    if (trigger.contains("probability")) {
        double probability = trigger["probability"];
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.0, 1.0);
        return dis(gen) < probability;
    }
    
    return true; // Default: trigger if event matches
}

void TriggerableItem::executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game) {
    if (!canTrigger(eventType, context) || !triggers_.contains(eventType)) {
        return;
    }
    
    const auto& trigger = triggers_[eventType];
    std::string actionType = trigger.value("type", "");
    
    if (actionType.empty()) {
        return;
    }
    
    // Execute different trigger actions
    if (actionType == "modify_multiplier") {
        double multiplier = trigger.value("multiplier", 1.0);
        // This would be implemented in BingoGame to modify score calculation
        std::cout << name_ << ": Applied " << multiplier << "x multiplier" << std::endl;
        
    } else if (actionType == "conditional_bonus") {
        double bonusScore = trigger.value("bonus_score", 0.0);
        game->addScore(static_cast<int>(bonusScore));
        std::cout << name_ << ": Granted " << bonusScore << " bonus points" << std::endl;
        
    } else if (actionType == "apply_turn_effect") {
        std::string effectId = trigger.value("effect_id", "");
        if (!effectId.empty() && game->getTurnManager()) {
            // Apply turn effects through TurnManager
            std::map<std::string, double> effectParams;
            if (trigger.contains("parameters")) {
                for (const auto& [key, value] : trigger["parameters"].items()) {
                    if (value.is_number()) {
                        effectParams[key] = value.get<double>();
                    }
                }
            }
            game->getTurnManager()->addEffect(effectId, effectParams, id_);
            std::cout << name_ << ": Applied effect " << effectId << std::endl;
        }
        
    } else if (actionType == "apply_shield") {
        double shieldAmount = trigger.value("shield_amount", 0.0);
        game->addShield(static_cast<int>(shieldAmount));
        std::cout << name_ << ": Applied " << shieldAmount << " shield" << std::endl;
        
    } else if (actionType == "combo_bonus") {
        // Handle combo system
        double baseBonus = trigger.value("base_bonus", 0.0);
        double comboMultiplier = trigger.value("combo_multiplier", 1.0);
        
        // Update combo state
        int currentTurn = game->getTurnManager() ? game->getTurnManager()->getCurrentTurn() : 0;
        int lastMatchTurn = static_cast<int>(getState("last_match_turn", -1));
        
        if (currentTurn == lastMatchTurn + 1) {
            // Consecutive turn, increase combo
            double comboCount = getState("combo_count", 0) + 1;
            setState("combo_count", comboCount);
        } else {
            // Reset combo
            setState("combo_count", 1);
        }
        
        setState("last_match_turn", currentTurn);
        
        double comboCount = getState("combo_count", 1);
        double finalBonus = baseBonus * std::pow(comboMultiplier, comboCount - 1);
        
        game->addScore(static_cast<int>(finalBonus));
        std::cout << name_ << ": Combo x" << comboCount << " - Bonus: " << finalBonus << std::endl;
        
    } else {
        std::cout << name_ << ": Unknown trigger action: " << actionType << std::endl;
    }
}

double TriggerableItem::getParameter(const std::string& key, double defaultValue) const {
    auto it = parameters_.find(key);
    return (it != parameters_.end()) ? it->second : defaultValue;
}

void TriggerableItem::setParameter(const std::string& key, double value) {
    parameters_[key] = value;
}

double TriggerableItem::getState(const std::string& key, double defaultValue) const {
    auto it = stateData_.find(key);
    return (it != stateData_.end()) ? it->second : defaultValue;
}

void TriggerableItem::setState(const std::string& key, double value) {
    stateData_[key] = value;
}

// EnhancedRelic implementation
EnhancedRelic::EnhancedRelic(const std::string& id, const std::string& name)
    : TriggerableItem(id, name), isActive_(true) {
}

void EnhancedRelic::executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game) {
    if (!isActive_) {
        return;
    }
    
    std::cout << "[RELIC] ";
    TriggerableItem::executeTrigger(eventType, context, game);
}

std::string EnhancedRelic::getEffectDescription() const {
    return description_;
}

std::shared_ptr<TriggerableItem> EnhancedRelic::clone() const {
    auto clone = std::make_shared<EnhancedRelic>(id_, name_);
    clone->description_ = description_;
    clone->type_ = type_;
    clone->rarity_ = rarity_;
    clone->cost_ = cost_;
    clone->triggers_ = triggers_;
    clone->parameters_ = parameters_;
    clone->stateData_ = stateData_;
    clone->isActive_ = isActive_;
    return clone;
}

// GameCard implementation
GameCard::GameCard(const std::string& id, const std::string& name)
    : TriggerableItem(id, name), maxUses_(1), currentUses_(1), isConsumed_(false) {
}

void GameCard::useCard() {
    if (currentUses_ > 0) {
        currentUses_--;
        if (currentUses_ == 0) {
            isConsumed_ = true;
        }
    }
}

void GameCard::resetUses() {
    currentUses_ = maxUses_;
    isConsumed_ = false;
}

void GameCard::setMaxUses(int maxUses) {
    maxUses_ = maxUses;
    currentUses_ = maxUses;
}

void GameCard::executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game) {
    if (!canUse()) {
        std::cout << "[CARD] " << name_ << " is consumed or has no uses left" << std::endl;
        return;
    }
    
    std::cout << "[CARD] ";
    TriggerableItem::executeTrigger(eventType, context, game);
    
    // Cards are typically consumed when used
    if (eventType == "on_use") {
        useCard();
    }
}

std::string GameCard::getEffectDescription() const {
    std::string desc = description_;
    if (maxUses_ > 1) {
        desc += " (Uses: " + std::to_string(currentUses_) + "/" + std::to_string(maxUses_) + ")";
    } else {
        desc += " (Single use)";
    }
    return desc;
}

std::shared_ptr<TriggerableItem> GameCard::clone() const {
    auto clone = std::make_shared<GameCard>(id_, name_);
    clone->description_ = description_;
    clone->type_ = type_;
    clone->rarity_ = rarity_;
    clone->cost_ = cost_;
    clone->triggers_ = triggers_;
    clone->parameters_ = parameters_;
    clone->stateData_ = stateData_;
    clone->maxUses_ = maxUses_;
    clone->currentUses_ = currentUses_;
    clone->isConsumed_ = isConsumed_;
    return clone;
}

// TriggerSystem implementation
TriggerSystem::TriggerSystem() {
}

void TriggerSystem::fireEvent(const std::string& eventType, const TriggerContext& context, BingoGame* game) {
    // Clean up expired items first
    clearExpiredItems();
    
    // Fire triggers for all registered items
    for (auto& weakItem : registeredItems_) {
        if (auto item = weakItem.lock()) {
            if (item->canTrigger(eventType, context)) {
                item->executeTrigger(eventType, context, game);
            }
        }
    }
    
    // Fire custom event handlers
    auto it = eventHandlers_.find(eventType);
    if (it != eventHandlers_.end()) {
        for (auto& handler : it->second) {
            handler(context, game);
        }
    }
}

void TriggerSystem::registerItem(std::shared_ptr<TriggerableItem> item) {
    if (item) {
        registeredItems_.push_back(item);
    }
}

void TriggerSystem::unregisterItem(std::shared_ptr<TriggerableItem> item) {
    registeredItems_.erase(
        std::remove_if(registeredItems_.begin(), registeredItems_.end(),
            [item](const std::weak_ptr<TriggerableItem>& weakItem) {
                return weakItem.expired() || weakItem.lock() == item;
            }), 
        registeredItems_.end());
}

void TriggerSystem::clearExpiredItems() {
    registeredItems_.erase(
        std::remove_if(registeredItems_.begin(), registeredItems_.end(),
            [](const std::weak_ptr<TriggerableItem>& weakItem) {
                return weakItem.expired();
            }),
        registeredItems_.end());
}

void TriggerSystem::registerEventHandler(const std::string& eventType,
                                       std::function<void(const TriggerContext&, BingoGame*)> handler) {
    eventHandlers_[eventType].push_back(handler);
}

void TriggerSystem::printRegisteredItems() const {
    std::cout << "\n=== Trigger System - Registered Items ===\n";
    for (const auto& weakItem : registeredItems_) {
        if (auto item = weakItem.lock()) {
            std::cout << "- " << item->getName() << " (" << item->getId() << ")\n";
        }
    }
    std::cout << "Total: " << getRegisteredItemCount() << " items\n\n";
}

size_t TriggerSystem::getRegisteredItemCount() const {
    size_t count = 0;
    for (const auto& weakItem : registeredItems_) {
        if (!weakItem.expired()) {
            count++;
        }
    }
    return count;
}

// ItemFactory implementation
ItemFactory::ItemFactory() {
}

bool ItemFactory::loadTemplates(const std::string& configPath) {
    try {
        std::ifstream file(configPath);
        if (!file.is_open()) {
            std::cerr << "Failed to open relic/card config file: " << configPath << std::endl;
            return false;
        }
        
        nlohmann::json config;
        file >> config;
        
        if (config.contains("relic_templates")) {
            relicTemplates_ = config["relic_templates"];
        }
        
        if (config.contains("card_templates")) {
            cardTemplates_ = config["card_templates"];
        }
        
        // Validate all templates
        bool allValid = true;
        for (const auto& [id, template_] : relicTemplates_.items()) {
            if (!validateTemplate(template_)) {
                std::cerr << "Invalid relic template: " << id << std::endl;
                allValid = false;
            }
        }
        
        for (const auto& [id, template_] : cardTemplates_.items()) {
            if (!validateTemplate(template_)) {
                std::cerr << "Invalid card template: " << id << std::endl;
                allValid = false;
            }
        }
        
        std::cout << "Loaded " << relicTemplates_.size() << " relic templates and " 
                  << cardTemplates_.size() << " card templates from " << configPath << std::endl;
        
        return allValid;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading item templates: " << e.what() << std::endl;
        return false;
    }
}

void ItemFactory::reloadTemplates() {
    std::cout << "Item templates reloaded" << std::endl;
}

std::shared_ptr<EnhancedRelic> ItemFactory::createRelic(const std::string& templateId) {
    if (!relicTemplates_.contains(templateId)) {
        std::cerr << "Relic template not found: " << templateId << std::endl;
        return nullptr;
    }
    
    const auto& template_ = relicTemplates_[templateId];
    auto relic = std::make_shared<EnhancedRelic>(templateId, template_.value("name", templateId));
    relic->loadFromJson(template_);
    
    return relic;
}

std::shared_ptr<GameCard> ItemFactory::createCard(const std::string& templateId) {
    if (!cardTemplates_.contains(templateId)) {
        std::cerr << "Card template not found: " << templateId << std::endl;
        return nullptr;
    }
    
    const auto& template_ = cardTemplates_[templateId];
    auto card = std::make_shared<GameCard>(templateId, template_.value("name", templateId));
    card->loadFromJson(template_);
    
    // Set card-specific properties
    if (template_.contains("uses")) {
        int uses = template_["uses"];
        card->setMaxUses(uses);
    }
    
    return card;
}

std::vector<std::string> ItemFactory::getAvailableRelics() const {
    std::vector<std::string> relics;
    for (const auto& [id, template_] : relicTemplates_.items()) {
        relics.push_back(id);
    }
    return relics;
}

std::vector<std::string> ItemFactory::getAvailableCards() const {
    std::vector<std::string> cards;
    for (const auto& [id, template_] : cardTemplates_.items()) {
        cards.push_back(id);
    }
    return cards;
}

bool ItemFactory::templateExists(const std::string& templateId, bool isCard) const {
    if (isCard) {
        return cardTemplates_.contains(templateId);
    } else {
        return relicTemplates_.contains(templateId);
    }
}

bool ItemFactory::validateTemplate(const nlohmann::json& templateConfig) const {
    // Basic validation
    if (!templateConfig.contains("id") || !templateConfig.contains("name")) {
        return false;
    }
    
    // Validate triggers
    if (templateConfig.contains("triggers") && !templateConfig["triggers"].is_object()) {
        return false;
    }
    
    // Validate parameters
    if (templateConfig.contains("parameters") && !templateConfig["parameters"].is_object()) {
        return false;
    }
    
    return true;
}
