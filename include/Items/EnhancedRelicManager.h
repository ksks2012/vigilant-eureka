#pragma once

#include "Items/TriggerSystem.h"
#include "Items/ScoreRelic.h"
#include <vector>
#include <memory>
#include <string>
#include <map>

/**
 * Enhanced Relic Manager with trigger system support
 * Handles both legacy ScoreRelic and new EnhancedRelic items
 */
class EnhancedRelicManager {
private:
    static const size_t MAX_RELICS = 5;
    
    // Legacy relics (for backward compatibility)
    std::vector<std::shared_ptr<ScoreRelic>> legacyRelics_;
    std::map<std::string, std::function<std::shared_ptr<ScoreRelic>()>> legacyFactory_;
    
    // Enhanced relics with trigger system
    std::vector<std::shared_ptr<EnhancedRelic>> enhancedRelics_;
    std::shared_ptr<ItemFactory> itemFactory_;
    std::shared_ptr<TriggerSystem> triggerSystem_;
    
    // Legacy relic configurations (loaded from JSON)
    std::map<std::string, nlohmann::json> legacyRelicConfigs_;
    
public:
    EnhancedRelicManager();
    ~EnhancedRelicManager() = default;
    
    // Initialization
    void setItemFactory(std::shared_ptr<ItemFactory> factory);
    void setTriggerSystem(std::shared_ptr<TriggerSystem> triggerSystem);
    void initializeLegacyFactory();
    void loadLegacyRelicConfigs();
    
    // Enhanced relic management
    bool addEnhancedRelic(std::shared_ptr<EnhancedRelic> relic);
    void removeEnhancedRelic(size_t index);
    const std::vector<std::shared_ptr<EnhancedRelic>>& getEnhancedRelics() const { return enhancedRelics_; }
    
    // Legacy relic management (for backward compatibility)
    bool addLegacyRelic(std::shared_ptr<ScoreRelic> relic);
    void removeLegacyRelic(size_t index);
    const std::vector<std::shared_ptr<ScoreRelic>>& getLegacyRelics() const { return legacyRelics_; }
    
    // Unified interface
    size_t getTotalRelicCount() const;
    bool canAddRelic() const;
    void clearAllRelics();
    
    // Relic creation
    std::shared_ptr<EnhancedRelic> createEnhancedRelic(const std::string& templateId);
    std::shared_ptr<ScoreRelic> createLegacyRelic(const std::string& type);
    
    // Shop system
    std::vector<std::shared_ptr<EnhancedRelic>> generateEnhancedShopRelics(int count = 3);
    std::vector<std::shared_ptr<ScoreRelic>> generateLegacyShopRelics(int count = 3);
    
    // Legacy compatibility methods (delegate to legacy relics)
    int processCellMatched(int baseScore);
    float processLineCompleted(float multiplier);
    int processLineBonus(int bonus);
    void processTurnStart();
    void processTurnEnd();
    
    // Configuration access
    bool isLegacyRelicEnabled(const std::string& relicId) const;
    nlohmann::json getLegacyRelicConfig(const std::string& relicId) const;
    std::vector<std::string> getAvailableLegacyRelics() const;
    
    // Utility
    void printAllRelics() const;
    int getTotalValue() const;
    
    // JSON serialization
    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json& json);
};
