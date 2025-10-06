#include "Game/TurnManager.h"
#include "Game/BingoGame.h"
#include <iostream>
#include <algorithm>

TurnManager::TurnManager() 
    : currentTurn_(0), turnInProgress_(false) {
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
    processExpiredEffects(game);
    
    turnInProgress_ = false;
    std::cout << "=== TURN " << currentTurn_ << " END ===\n\n";
}

void TurnManager::addEffect(const TurnEffect& effect, BingoGame* game) {
    // Check if effect already exists
    auto it = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&effect](const TurnEffect& existing) {
            return existing.name == effect.name;
        });
    
    if (it != activeEffects_.end()) {
        // Replace existing effect with new one (reset duration)
        std::cout << "Refreshing effect: " << effect.name << "\n";
        *it = effect;
    } else {
        // Add new effect
        std::cout << "Adding new effect: " << effect.name;
        if (effect.duration > 0) {
            std::cout << " (Duration: " << effect.duration << " turns)";
        } else if (effect.isPermanent()) {
            std::cout << " (Permanent)";
        }
        std::cout << "\n";
        
        activeEffects_.push_back(effect);
    }
    
    // Apply the effect immediately if game is provided
    if (game && effect.onApply) {
        effect.onApply(game);
    }
}

void TurnManager::removeEffect(const std::string& name) {
    auto it = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&name](const TurnEffect& effect) {
            return effect.name == name;
        });
    
    if (it != activeEffects_.end()) {
        std::cout << "Removing effect: " << name << "\n";
        activeEffects_.erase(it);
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
            effect.turnsRemaining--;
        }
    }
}

void TurnManager::processExpiredEffects(BingoGame* game) {
    auto it = activeEffects_.begin();
    while (it != activeEffects_.end()) {
        if (it->isExpired()) {
            std::cout << "Effect expired: " << it->name << "\n";
            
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

bool TurnManager::hasEffect(const std::string& name) const {
    return std::any_of(activeEffects_.begin(), activeEffects_.end(),
        [&name](const TurnEffect& effect) {
            return effect.name == name;
        });
}

const TurnEffect* TurnManager::getEffect(const std::string& name) const {
    auto it = std::find_if(activeEffects_.begin(), activeEffects_.end(),
        [&name](const TurnEffect& effect) {
            return effect.name == name;
        });
    
    return (it != activeEffects_.end()) ? &(*it) : nullptr;
}

void TurnManager::reset() {
    activeEffects_.clear();
    currentTurn_ = 0;
    turnInProgress_ = false;
    std::cout << "Turn manager reset\n";
}

std::string TurnManager::getEffectsDescription() const {
    if (activeEffects_.empty()) {
        return "No active effects";
    }
    
    std::string description = "Active effects: ";
    for (size_t i = 0; i < activeEffects_.size(); ++i) {
        const auto& effect = activeEffects_[i];
        description += effect.name;
        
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
        std::cout << "No active effects\n";
        return;
    }
    
    std::cout << "Active effects:\n";
    for (const auto& effect : activeEffects_) {
        std::cout << "  - " << effect.name << ": " << effect.description;
        
        if (!effect.isPermanent()) {
            std::cout << " (" << effect.turnsRemaining << " turns remaining)";
        } else {
            std::cout << " (Permanent)";
        }
        
        std::cout << "\n";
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
