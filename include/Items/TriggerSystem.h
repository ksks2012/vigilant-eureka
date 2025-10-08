#pragma once

#include <string>
#include <map>
#include <vector>
#include <functional>
#include <memory>
#include <nlohmann/json.hpp>

// Forward declarations
class BingoGame;
class RelicManager;
class CardManager;
class TurnManager;

/**
 * Event context for trigger system
 * Contains all relevant data for an event
 */
struct TriggerContext {
    std::string eventType;
    std::map<std::string, double> numericData;
    std::map<std::string, std::string> stringData;
    std::map<std::string, bool> booleanData;
    
    // Helper methods
    double getNumeric(const std::string& key, double defaultValue = 0.0) const;
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    bool getBoolean(const std::string& key, bool defaultValue = false) const;
    
    void setNumeric(const std::string& key, double value);
    void setString(const std::string& key, const std::string& value);
    void setBoolean(const std::string& key, bool value);
};

/**
 * Base class for triggerable items (Relics and Cards)
 */
class TriggerableItem {
protected:
    std::string id_;
    std::string name_;
    std::string description_;
    std::string type_;
    std::string rarity_;
    int cost_;
    nlohmann::json triggers_;
    std::map<std::string, double> parameters_;
    std::map<std::string, double> stateData_;
    
public:
    TriggerableItem(const std::string& id, const std::string& name);
    virtual ~TriggerableItem() = default;
    
    // Getters
    const std::string& getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getDescription() const { return description_; }
    const std::string& getType() const { return type_; }
    const std::string& getRarity() const { return rarity_; }
    int getCost() const { return cost_; }
    
    // Configuration
    void loadFromJson(const nlohmann::json& config);
    nlohmann::json toJson() const;
    
    // Trigger system
    virtual bool canTrigger(const std::string& eventType, const TriggerContext& context) const;
    virtual void executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game);
    
    // State management
    double getParameter(const std::string& key, double defaultValue = 0.0) const;
    void setParameter(const std::string& key, double value);
    double getState(const std::string& key, double defaultValue = 0.0) const;
    void setState(const std::string& key, double value);
    
    // Virtual methods for item-specific behavior
    virtual std::string getEffectDescription() const = 0;
    virtual std::shared_ptr<TriggerableItem> clone() const = 0;
};

/**
 * Enhanced Relic class with trigger system
 */
class EnhancedRelic : public TriggerableItem {
private:
    bool isActive_;
    
public:
    EnhancedRelic(const std::string& id, const std::string& name);
    
    // Relic-specific methods
    bool isActive() const { return isActive_; }
    void setActive(bool active) { isActive_ = active; }
    
    // Trigger execution for relics (persistent effects)
    void executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game) override;
    
    std::string getEffectDescription() const override;
    std::shared_ptr<TriggerableItem> clone() const override;
};

/**
 * Card class with usage limits and consumable behavior
 */
class GameCard : public TriggerableItem {
private:
    int maxUses_;
    int currentUses_;
    bool isConsumed_;
    
public:
    GameCard(const std::string& id, const std::string& name);
    
    // Card-specific methods
    int getMaxUses() const { return maxUses_; }
    int getCurrentUses() const { return currentUses_; }
    bool isConsumed() const { return isConsumed_; }
    bool canUse() const { return currentUses_ > 0 && !isConsumed_; }
    
    void useCard();
    void resetUses();
    void setMaxUses(int maxUses);
    
    // Trigger execution for cards (immediate effects)
    void executeTrigger(const std::string& eventType, const TriggerContext& context, BingoGame* game) override;
    
    std::string getEffectDescription() const override;
    std::shared_ptr<TriggerableItem> clone() const override;
};

/**
 * Trigger system manager
 * Handles event dispatch and trigger execution
 */
class TriggerSystem {
private:
    std::map<std::string, std::vector<std::function<void(const TriggerContext&, BingoGame*)>>> eventHandlers_;
    std::vector<std::weak_ptr<TriggerableItem>> registeredItems_;
    
public:
    TriggerSystem();
    ~TriggerSystem() = default;
    
    // Event management
    void fireEvent(const std::string& eventType, const TriggerContext& context, BingoGame* game);
    void registerItem(std::shared_ptr<TriggerableItem> item);
    void unregisterItem(std::shared_ptr<TriggerableItem> item);
    void clearExpiredItems();
    
    // Handler registration
    void registerEventHandler(const std::string& eventType, 
                             std::function<void(const TriggerContext&, BingoGame*)> handler);
    
    // Utility
    void printRegisteredItems() const;
    size_t getRegisteredItemCount() const;
};

/**
 * Factory for creating enhanced relics and cards from JSON
 */
class ItemFactory {
private:
    nlohmann::json relicTemplates_;
    nlohmann::json cardTemplates_;
    
public:
    ItemFactory();
    
    // Configuration loading
    bool loadTemplates(const std::string& configPath);
    void reloadTemplates();
    
    // Creation methods
    std::shared_ptr<EnhancedRelic> createRelic(const std::string& templateId);
    std::shared_ptr<GameCard> createCard(const std::string& templateId);
    
    // Template queries
    std::vector<std::string> getAvailableRelics() const;
    std::vector<std::string> getAvailableCards() const;
    bool templateExists(const std::string& templateId, bool isCard = false) const;
    
    // Validation
    bool validateTemplate(const nlohmann::json& templateConfig) const;
};
