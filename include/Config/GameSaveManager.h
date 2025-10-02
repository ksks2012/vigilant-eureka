#pragma once

#include <string>
#include <nlohmann/json.hpp>

// Forward declarations
class BingoGame;
class BingoBoard;
class EnhancerManager;
class NumberDrawer;

/**
 * GameSaveManager handles saving and loading game state to/from JSON files
 * Manages complete game state including player progress, board state, and enhancers
 */
class GameSaveManager {
public:
    GameSaveManager() = default;
    ~GameSaveManager() = default;

    // Main save/load operations
    bool saveGame(const BingoGame* game, const std::string& filename = "save_game.json");
    bool loadGame(BingoGame* game, const std::string& filename = "save_game.json");
    
    // Quick save/load (uses default slot)
    bool quickSave(const BingoGame* game);
    bool quickLoad(BingoGame* game);
    
    // Utility functions
    bool saveExists(const std::string& filename = "save_game.json") const;
    bool deleteSave(const std::string& filename = "save_game.json");
    std::string getLastSaveTime(const std::string& filename = "save_game.json") const;
    
private:
    // JSON serialization helpers
    nlohmann::json serializeGameState(const BingoGame* game) const;
    nlohmann::json serializeBoardState(const BingoBoard* board) const;
    nlohmann::json serializeEnhancers(const EnhancerManager* enhancerManager) const;
    nlohmann::json serializeNumberDrawer(const NumberDrawer* numberDrawer) const;
    
    // JSON deserialization helpers
    bool deserializeGameState(BingoGame* game, const nlohmann::json& json) const;
    bool deserializeBoardState(BingoBoard* board, const nlohmann::json& json) const;
    bool deserializeEnhancers(EnhancerManager* enhancerManager, const nlohmann::json& json) const;
    bool deserializeNumberDrawer(NumberDrawer* numberDrawer, const nlohmann::json& json) const;
    
    // Validation helpers
    bool validateSaveData(const nlohmann::json& json) const;
    std::string getCurrentTimestamp() const;
    std::string mapNameToFactoryType(const std::string& displayName) const;
    
    // Default save paths
    std::string getDefaultSavePath() const { return "saves/"; }
    std::string getQuickSavePath() const { return getDefaultSavePath() + "quicksave.json"; }
};
