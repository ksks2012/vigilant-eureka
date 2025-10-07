#include "Game/TurnManager.h"
#include "Game/BingoGame.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <regex>

// TurnEffect implementations
TurnEffect::TurnEffect() 
    : duration(1), turnsRemaining(1), stackable(false), stackCount(1),
      onTurnStart(nullptr), onTurnEnd(nullptr), 
      onApply(nullptr), onExpire(nullptr) {}

TurnEffect::TurnEffect(const std::string& effectName, const std::string& desc, int effectDuration) 
    : id(effectName), name(effectName), description(desc), 
      duration(effectDuration), turnsRemaining(effectDuration),
      stackable(false), stackCount(1),
      onTurnStart(nullptr), onTurnEnd(nullptr), 
      onApply(nullptr), onExpire(nullptr) {}

nlohmann::json TurnEffect::toJson() const {
    nlohmann::json json;
    json["id"] = id;
    json["name"] = name;
    json["description"] = description;
    json["duration"] = duration;
    json["turnsRemaining"] = turnsRemaining;
    json["stackable"] = stackable;
    json["stackCount"] = stackCount;
    json["parameters"] = parameters;
    json["color"] = color;
    json["icon"] = icon;
    json["sourceEnhancerId"] = sourceEnhancerId;
    json["originalConfig"] = originalConfig;
    return json;
}

void TurnEffect::fromJson(const nlohmann::json& json) {
    id = json.value("id", "");
    name = json.value("name", "");
    description = json.value("description", "");
    duration = json.value("duration", 1);
    turnsRemaining = json.value("turnsRemaining", duration);
    stackable = json.value("stackable", false);
    stackCount = json.value("stackCount", 1);
    parameters = json.value("parameters", std::map<std::string, double>{});
    color = json.value("color", "#FFFFFF");
    icon = json.value("icon", "default");
    sourceEnhancerId = json.value("sourceEnhancerId", "");
    originalConfig = json.value("originalConfig", nlohmann::json{});
}

// TurnEffectFactory implementations
TurnEffectFactory::TurnEffectFactory() {
    registerActionCreators();
}

bool TurnEffectFactory::loadEffectConfigs(const std::string& filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Failed to open effect config file: " << filename << std::endl;
            return false;
        }
        
        file >> effectConfigs_;
        
        // Validate all loaded effects
        bool allValid = true;
        if (effectConfigs_.contains("turn_effects")) {
            for (const auto& [effectId, config] : effectConfigs_["turn_effects"].items()) {
                if (!validateEffectConfig(config)) {
                    std::cerr << "Invalid configuration for effect: " << effectId << std::endl;
                    allValid = false;
                }
            }
        }
        
        std::cout << "Loaded " << (effectConfigs_.contains("turn_effects") ? effectConfigs_["turn_effects"].size() : 0)
                  << " turn effect configurations from " << filename << std::endl;
        
        return allValid;
    } catch (const std::exception& e) {
        std::cerr << "Error loading effect configs: " << e.what() << std::endl;
        return false;
    }
}

void TurnEffectFactory::registerActionCreators() {
    // Register action creators for different effect types
    actionCreators_["damage_player"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double amount = actionConfig.value("amount", 0.0);
            if (game->getPlayerShield() > 0) {
                int shieldDamage = std::min(static_cast<int>(amount), game->getPlayerShield());
                game->setPlayerShield(game->getPlayerShield() - shieldDamage);
                int remainingDamage = static_cast<int>(amount) - shieldDamage;
                
                std::cout << "Damage: " << shieldDamage << " absorbed by shield";
                if (remainingDamage > 0) {
                    game->spendCoins(remainingDamage * 5);
                    std::cout << ", " << remainingDamage * 5 << " coins lost";
                }
                std::cout << std::endl;
            } else {
                game->spendCoins(static_cast<int>(amount) * 5);
                std::cout << "Damage: Lost " << static_cast<int>(amount) * 5 << " coins" << std::endl;
            }
        };
    };
    
    actionCreators_["add_shield"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double amount = actionConfig.value("amount", 0.0);
            game->addShield(static_cast<int>(amount));
            std::cout << "Shield increased by " << amount << std::endl;
        };
    };
    
    actionCreators_["remove_shield_effect"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            std::cout << "Shield effect expired" << std::endl;
        };
    };
    
    actionCreators_["add_turns"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double amount = actionConfig.value("amount", 0.0);
            game->setTurnsRemaining(game->getTurnsRemaining() + static_cast<int>(amount));
            game->setMaxTurns(game->getMaxTurns() + static_cast<int>(amount));
            std::cout << "Added " << amount << " extra turns" << std::endl;
        };
    };
    
    actionCreators_["skip_turn"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double probability = actionConfig.value("probability", 1.0);
            // Simple probability check (in real implementation, use proper RNG)
            if ((rand() % 100) / 100.0 < probability) {
                std::cout << "Turn skipped due to freeze effect" << std::endl;
                // Note: Turn skipping logic would be implemented in game logic
            }
        };
    };
    
    actionCreators_["set_score_multiplier"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double multiplier = actionConfig.value("multiplier", 1.0);
            std::cout << "Score multiplier set to " << multiplier << std::endl;
            // Note: Score multiplier would be implemented in BingoGame
        };
    };
    
    actionCreators_["reset_score_multiplier"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            std::cout << "Score multiplier reset to normal" << std::endl;
        };
    };
    
    actionCreators_["lose_coins"] = [](const nlohmann::json& actionConfig) {
        return [actionConfig](BingoGame* game) {
            double amount = actionConfig.value("amount", 0.0);
            game->spendCoins(static_cast<int>(amount));
            std::cout << "Lost " << amount << " coins due to poison" << std::endl;
        };
    };
}

TurnManager::TurnManager() 
    : currentTurn_(0), turnInProgress_(false) {
    effectFactory_ = std::make_unique<TurnEffectFactory>();
}

TurnManager::~TurnManager() = default;

TurnEffect TurnEffectFactory::createEffect(const std::string& effectId, 
                                          const std::map<std::string, double>& overrideParams,
                                          const std::string& sourceEnhancerId) {
    TurnEffect effect;
    
    if (!effectConfigs_.contains("turn_effects") || 
        !effectConfigs_["turn_effects"].contains(effectId)) {
        std::cerr << "Effect not found: " << effectId << std::endl;
        return effect;
    }
    
    const auto& config = effectConfigs_["turn_effects"][effectId];
    
    // Basic properties
    effect.id = config.value("id", effectId);
    effect.name = config.value("name", effectId);
    effect.description = config.value("description", "");
    effect.duration = config.value("duration", 1);
    effect.turnsRemaining = effect.duration;
    effect.stackable = config.value("stackable", false);
    effect.stackCount = 1;
    effect.sourceEnhancerId = sourceEnhancerId;
    effect.originalConfig = config;
    
    // Resolve parameters
    if (config.contains("parameters") && config["parameters"].is_object()) {
        for (const auto& [key, value] : config["parameters"].items()) {
            if (value.is_number()) {
                effect.parameters[key] = value.get<double>();
            }
        }
    }
    for (const auto& [key, value] : overrideParams) {
        effect.parameters[key] = value;
    }
    
    // Visual properties
    if (config.contains("visual") && config["visual"].is_object()) {
        effect.color = config["visual"].value("color", "#FFFFFF");
        effect.icon = config["visual"].value("icon", "default");
    }
    
    // Create callback functions from triggers
    if (config.contains("triggers") && config["triggers"].is_object()) {
        const auto& triggers = config["triggers"];
        
        if (triggers.contains("on_turn_start") && triggers["on_turn_start"].is_object()) {
            effect.onTurnStart = createActionFromJson(triggers["on_turn_start"], effect.parameters);
        }
        
        if (triggers.contains("on_turn_end") && triggers["on_turn_end"].is_object()) {
            effect.onTurnEnd = createActionFromJson(triggers["on_turn_end"], effect.parameters);
        }
        
        if (triggers.contains("on_apply") && triggers["on_apply"].is_object()) {
            effect.onApply = createActionFromJson(triggers["on_apply"], effect.parameters);
        }
        
        if (triggers.contains("on_expire") && triggers["on_expire"].is_object()) {
            effect.onExpire = createActionFromJson(triggers["on_expire"], effect.parameters);
        }
    }
    
    return effect;
}

std::function<void(BingoGame*)> TurnEffectFactory::createActionFromJson(
    const nlohmann::json& actionConfig, 
    const std::map<std::string, double>& params) {
    
    std::string actionType = actionConfig.value("type", "");
    
    if (actionCreators_.find(actionType) == actionCreators_.end()) {
        std::cerr << "Unknown action type: " << actionType << std::endl;
        return [](BingoGame*) {}; // Empty action
    }
    
    // Resolve parameter references in action config
    nlohmann::json resolvedConfig = actionConfig;
    for (auto& [key, value] : resolvedConfig.items()) {
        if (value.is_string()) {
            std::string strValue = value.get<std::string>();
            if (strValue.find("${") != std::string::npos) {
                // Replace parameter references
                for (const auto& [paramKey, paramValue] : params) {
                    std::string placeholder = "${" + paramKey + "}";
                    size_t pos = strValue.find(placeholder);
                    if (pos != std::string::npos) {
                        resolvedConfig[key] = paramValue;
                        break;
                    }
                }
            }
        }
    }
    
    return actionCreators_[actionType](resolvedConfig);
}

bool TurnEffectFactory::validateEffectConfig(const nlohmann::json& config) {
    // Basic validation
    if (!config.contains("id") || !config.contains("name")) {
        return false;
    }
    
    // Validate duration
    if (config.contains("duration") && !config["duration"].is_number_integer()) {
        return false;
    }
    
    // Validate parameters
    if (config.contains("parameters") && !config["parameters"].is_object()) {
        return false;
    }
    
    // Validate triggers
    if (config.contains("triggers")) {
        const auto& triggers = config["triggers"];
        if (!triggers.is_object()) {
            return false;
        }
        
        for (const auto& [triggerName, triggerConfig] : triggers.items()) {
            if (!triggerConfig.contains("type")) {
                return false;
            }
        }
    }
    
    return true;
}

std::vector<std::string> TurnEffectFactory::getAvailableEffects() const {
    std::vector<std::string> effects;
    if (effectConfigs_.contains("turn_effects")) {
        for (const auto& [effectId, config] : effectConfigs_["turn_effects"].items()) {
            effects.push_back(effectId);
        }
    }
    return effects;
}

bool TurnEffectFactory::effectExists(const std::string& effectId) const {
    return effectConfigs_.contains("turn_effects") && 
           effectConfigs_["turn_effects"].contains(effectId);
}

void TurnEffectFactory::reloadConfigs() {
    // This would reload the same file - implementation depends on use case
    std::cout << "Effect configurations reloaded" << std::endl;
}

void TurnManager::startTurn(BingoGame* game) {
    if (!game || turnInProgress_) return;
    
    currentTurn_++;
    turnInProgress_ = true;
    
    std::cout << "\n=== TURN " << currentTurn_ << " START ===\n";
    
    // Apply turn start effects
    for (auto& effect : activeEffects_) {
        if (effect.onTurnStart) {
            std::cout << "Applying effect: " << effect.name << "\n";
            effect.onTurnStart(game);
        }
    }
    
    // Print active effects status
    if (!activeEffects_.empty()) {
        printActiveEffects();
    }
}

void TurnManager::endTurn(BingoGame* game) {
    if (!game || !turnInProgress_) return;
    
    // Apply turn end effects
    for (auto& effect : activeEffects_) {
        if (effect.onTurnEnd) {
            std::cout << "End turn effect: " << effect.name << "\n";
            effect.onTurnEnd(game);
        }
    }
    
    // Update effect durations and process expired effects
    updateEffectDurations();
    processEffectExpiration(game);
    
    turnInProgress_ = false;
    std::cout << "=== TURN " << currentTurn_ << " END ===\n\n";
}

void TurnManager::addEffect(const TurnEffect& effect, BingoGame* game) {
    // Check if effect already exists and is stackable
    auto existingIt = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&effect](const TurnEffect& existing) {
            return existing.id == effect.id && existing.sourceEnhancerId == effect.sourceEnhancerId;
        });
    
    if (existingIt != activeEffects_.end()) {
        if (effect.stackable) {
            existingIt->stackCount++;
            existingIt->turnsRemaining = std::max(existingIt->turnsRemaining, effect.turnsRemaining);
            std::cout << "Stacked effect: " << effect.name << " (Stack: " << existingIt->stackCount << ")" << std::endl;
        } else {
            // Refresh duration for non-stackable effects
            existingIt->turnsRemaining = effect.turnsRemaining;
            std::cout << "Refreshed effect: " << effect.name << " (Duration: " << effect.turnsRemaining << ")" << std::endl;
        }
        return;
    }
    
    // Add new effect
    TurnEffect newEffect = effect;
    activeEffects_.push_back(newEffect);
    
    // Apply immediate effect
    if (newEffect.onApply && game) {
        std::cout << "Applying immediate effect: " << newEffect.name << std::endl;
        newEffect.onApply(game);
    }
    
    std::cout << "Added effect: " << newEffect.name << " (Duration: " << newEffect.turnsRemaining << ")" << std::endl;
}

void TurnManager::addEffect(const std::string& effectId, 
                           const std::map<std::string, double>& overrideParams,
                           const std::string& sourceEnhancerId) {
    if (!effectFactory_->effectExists(effectId)) {
        std::cerr << "Cannot add effect: " << effectId << " not found in configuration" << std::endl;
        return;
    }
    
    TurnEffect effect = effectFactory_->createEffect(effectId, overrideParams, sourceEnhancerId);
    addEffect(effect, nullptr);
}

void TurnManager::removeEffect(const std::string& effectId) {
    auto it = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&effectId](const TurnEffect& effect) {
            return effect.id == effectId;
        });
    
    if (it != activeEffects_.end()) {
        if (it->onExpire) {
            std::cout << "Applying expire effect: " << it->name << std::endl;
            it->onExpire(nullptr);
        }
        std::cout << "Removed effect: " << it->name << std::endl;
        activeEffects_.erase(it);
    }
}

void TurnManager::removeEffectsFromSource(const std::string& sourceEnhancerId) {
    auto it = activeEffects_.begin();
    while (it != activeEffects_.end()) {
        if (it->sourceEnhancerId == sourceEnhancerId) {
            if (it->onExpire) {
                std::cout << "Applying expire effect: " << it->name << std::endl;
                it->onExpire(nullptr);
            }
            std::cout << "Removed effect from source " << sourceEnhancerId << ": " << it->name << std::endl;
            it = activeEffects_.erase(it);
        } else {
            ++it;
        }
    }
}

void TurnManager::removeAllEffects() {
    if (!activeEffects_.empty()) {
        std::cout << "Clearing all active effects\n";
        activeEffects_.clear();
    }
}

void TurnManager::updateEffectDurations() {
    for (auto& effect : activeEffects_) {
        if (!effect.isPermanent()) {
            effect.decrementDuration();
        }
    }
}

bool TurnManager::loadEffectConfigurations(const std::string& configPath) {
    return effectFactory_->loadEffectConfigs(configPath);
}

void TurnManager::reloadConfigurations() {
    effectFactory_->reloadConfigs();
}

int TurnManager::getEffectStackCount(const std::string& effectId) const {
    auto it = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&effectId](const TurnEffect& effect) {
            return effect.id == effectId;
        });
    
    return (it != activeEffects_.end()) ? it->stackCount : 0;
}

std::vector<TurnEffect> TurnManager::getEffectsFromSource(const std::string& sourceEnhancerId) const {
    std::vector<TurnEffect> result;
    for (const auto& effect : activeEffects_) {
        if (effect.sourceEnhancerId == sourceEnhancerId) {
            result.push_back(effect);
        }
    }
    return result;
}

void TurnManager::processEffectExpiration(BingoGame* game) {
    auto it = activeEffects_.begin();
    while (it != activeEffects_.end()) {
        if (it->isExpired()) {
            std::cout << "Effect expired: " << it->name << std::endl;
            
            // Call onExpire callback if it exists
            if (game && it->onExpire) {
                it->onExpire(game);
            }
            
            it = activeEffects_.erase(it);
        } else {
            ++it;
        }
    }
}

nlohmann::json TurnManager::toJson() const {
    nlohmann::json json;
    json["currentTurn"] = currentTurn_;
    json["turnInProgress"] = turnInProgress_;
    
    nlohmann::json effectsJson = nlohmann::json::array();
    for (const auto& effect : activeEffects_) {
        effectsJson.push_back(effect.toJson());
    }
    json["activeEffects"] = effectsJson;
    
    return json;
}

void TurnManager::fromJson(const nlohmann::json& json) {
    currentTurn_ = json.value("currentTurn", 0);
    turnInProgress_ = json.value("turnInProgress", false);
    
    activeEffects_.clear();
    if (json.contains("activeEffects")) {
        for (const auto& effectJson : json["activeEffects"]) {
            TurnEffect effect;
            effect.fromJson(effectJson);
            // Note: Callback functions need to be recreated from factory
            if (effectFactory_->effectExists(effect.id)) {
                TurnEffect recreatedEffect = effectFactory_->createEffect(
                    effect.id, effect.parameters, effect.sourceEnhancerId);
                recreatedEffect.turnsRemaining = effect.turnsRemaining;
                recreatedEffect.stackCount = effect.stackCount;
                activeEffects_.push_back(recreatedEffect);
            }
        }
    }
}

bool TurnManager::hasEffect(const std::string& effectId) const {
    return std::any_of(activeEffects_.begin(), activeEffects_.end(),
        [&effectId](const TurnEffect& effect) {
            return effect.id == effectId;
        });
}

std::vector<TurnEffect> TurnManager::getActiveEffects() const {
    return activeEffects_;
}

void TurnManager::reset() {
    activeEffects_.clear();
    currentTurn_ = 0;
    turnInProgress_ = false;
    std::cout << "Turn manager reset\n";
}

std::string TurnManager::getEffectsSummary() const {
    if (activeEffects_.empty()) {
        return "No active effects";
    }
    
    std::string description = "Active effects: ";
    for (size_t i = 0; i < activeEffects_.size(); ++i) {
        const auto& effect = activeEffects_[i];
        description += effect.name;
        
        if (effect.stackCount > 1) {
            description += " (x" + std::to_string(effect.stackCount) + ")";
        }
        
        if (!effect.isPermanent()) {
            description += " (" + std::to_string(effect.turnsRemaining) + " turns)";
        } else {
            description += " (Permanent)";
        }
        
        if (i < activeEffects_.size() - 1) {
            description += ", ";
        }
    }
    
    return description;
}

void TurnManager::printActiveEffects() const {
    if (activeEffects_.empty()) {
        std::cout << "No active effects" << std::endl;
        return;
    }
    
    std::cout << "Active effects:" << std::endl;
    for (const auto& effect : activeEffects_) {
        std::cout << "  - " << effect.name << ": " << effect.description;
        
        if (effect.stackCount > 1) {
            std::cout << " (x" << effect.stackCount << ")";
        }
        
        if (!effect.isPermanent()) {
            std::cout << " (" << effect.turnsRemaining << " turns remaining)";
        } else {
            std::cout << " (Permanent)";
        }
        
        std::cout << std::endl;
    }
}

// Predefined effect creators
TurnEffect TurnManager::createBurnEffect(int damage, int duration) {
    TurnEffect effect("Burn", "Take " + std::to_string(damage) + " damage each turn", duration);
    
    effect.onTurnStart = [damage](BingoGame* game) {
        if (game->getPlayerShield() > 0) {
            int shieldDamage = std::min(damage, game->getPlayerShield());
            game->setPlayerShield(game->getPlayerShield() - shieldDamage);
            int remainingDamage = damage - shieldDamage;
            
            std::cout << "Burn: " << shieldDamage << " damage absorbed by shield";
            if (remainingDamage > 0) {
                game->spendCoins(remainingDamage * 5); // Convert remaining damage to coin loss
                std::cout << ", " << remainingDamage * 5 << " coins lost";
            }
            std::cout << "\n";
        } else {
            game->spendCoins(damage * 5); // Convert damage to coin loss
            std::cout << "Burn: Lost " << damage * 5 << " coins\n";
        }
    };
    
    return effect;
}

TurnEffect TurnManager::createFreezeEffect(int duration) {
    TurnEffect effect("Freeze", "Skip next turn", duration);
    
    effect.onTurnStart = [](BingoGame* game) {
        std::cout << "Freeze: Turn skipped!\n";
        // Note: Actual turn skipping logic would need to be implemented in BingoGame
    };
    
    return effect;
}

TurnEffect TurnManager::createBlessingEffect(float multiplier, int duration) {
    TurnEffect effect("Blessing", "Score multiplier x" + std::to_string(multiplier), duration);
    
    effect.onApply = [multiplier](BingoGame* game) {
        std::cout << "Blessing: Score multiplier increased to x" << multiplier << "\n";
        // Note: Would need score multiplier support in BingoGame
    };
    
    effect.onExpire = [](BingoGame* game) {
        std::cout << "Blessing: Score multiplier returned to normal\n";
    };
    
    return effect;
}

TurnEffect TurnManager::createShieldEffect(int shieldAmount, int duration) {
    TurnEffect effect("Shield Boost", "Gain " + std::to_string(shieldAmount) + " shield", duration);
    
    effect.onApply = [shieldAmount](BingoGame* game) {
        game->addShield(shieldAmount);
        std::cout << "Shield Boost: Gained " << shieldAmount << " shield\n";
    };
    
    return effect;
}

TurnEffect TurnManager::createExtraTurnEffect(int extraTurns) {
    TurnEffect effect("Extra Turns", "Gain " + std::to_string(extraTurns) + " extra turns", -1); // Permanent
    
    effect.onApply = [extraTurns](BingoGame* game) {
        game->setTurnsRemaining(game->getTurnsRemaining() + extraTurns);
        game->setMaxTurns(game->getMaxTurns() + extraTurns);
        std::cout << "Extra Turns: Gained " << extraTurns << " additional turns\n";
    };
    
    return effect;
}
