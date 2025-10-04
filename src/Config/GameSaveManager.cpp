#include "Config/GameSaveManager.h"
#include "Game/BingoGame.h"
#include "Game/BingoBoard.h"
#include "Game/BingoCell.h"
#include "Game/NumberDrawer.h"
#include "Items/EnhancerManager.h"
#include "Items/SimpleEnhancers.h"
#include <fstream>
#include <filesystem>
#include <ctime>
#include <unordered_map>
#include <iomanip>
#include <sstream>
#include <iostream>

using json = nlohmann::json;

bool GameSaveManager::saveGame(const BingoGame* game, const std::string& filename) {
    if (!game) {
        std::cerr << "Error: Cannot save null game instance" << std::endl;
        return false;
    }
    
    try {
        // Create saves directory if it doesn't exist
        std::filesystem::create_directories(getDefaultSavePath());
        
        // Serialize complete game state
        json saveData = serializeGameState(game);
        
        // Add metadata
        saveData["metadata"] = {
            {"version", "1.0"},
            {"save_time", getCurrentTimestamp()},
            {"game_type", "Enhanced Bingo"}
        };
        
        // Write to file
        std::string fullPath = getDefaultSavePath() + filename;
        std::ofstream file(fullPath);
        if (!file.is_open()) {
            std::cerr << "Error: Could not create save file: " << fullPath << std::endl;
            return false;
        }
        
        file << saveData.dump(4); // Pretty print with 4-space indentation
        file.close();
        
        std::cout << "Game saved successfully to: " << fullPath << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error saving game: " << e.what() << std::endl;
        return false;
    }
}

bool GameSaveManager::loadGame(BingoGame* game, const std::string& filename) {
    if (!game) {
        std::cerr << "Error: Cannot load into null game instance" << std::endl;
        return false;
    }
    
    try {
        std::string fullPath = getDefaultSavePath() + filename;
        std::ifstream file(fullPath);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open save file: " << fullPath << std::endl;
            return false;
        }
        
        json saveData;
        file >> saveData;
        file.close();
        
        // Validate save data
        if (!validateSaveData(saveData)) {
            std::cerr << "Error: Invalid save data format" << std::endl;
            return false;
        }
        
        // Deserialize game state
        if (!deserializeGameState(game, saveData)) {
            std::cerr << "Error: Failed to restore game state" << std::endl;
            return false;
        }
        
        std::cout << "Game loaded successfully from: " << fullPath << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading game: " << e.what() << std::endl;
        return false;
    }
}

bool GameSaveManager::quickSave(const BingoGame* game) {
    return saveGame(game, "quicksave.json");
}

bool GameSaveManager::quickLoad(BingoGame* game) {
    return loadGame(game, "quicksave.json");
}

bool GameSaveManager::saveExists(const std::string& filename) const {
    std::string fullPath = getDefaultSavePath() + filename;
    return std::filesystem::exists(fullPath);
}

bool GameSaveManager::deleteSave(const std::string& filename) {
    try {
        std::string fullPath = getDefaultSavePath() + filename;
        return std::filesystem::remove(fullPath);
    } catch (const std::exception& e) {
        std::cerr << "Error deleting save file: " << e.what() << std::endl;
        return false;
    }
}

std::string GameSaveManager::getLastSaveTime(const std::string& filename) const {
    try {
        std::string fullPath = getDefaultSavePath() + filename;
        std::ifstream file(fullPath);
        if (!file.is_open()) {
            return "Unknown";
        }
        
        json saveData;
        file >> saveData;
        file.close();
        
        if (saveData.contains("metadata") && saveData["metadata"].contains("save_time")) {
            return saveData["metadata"]["save_time"];
        }
        
        return "Unknown";
        
    } catch (const std::exception& e) {
        return "Error";
    }
}

json GameSaveManager::serializeGameState(const BingoGame* game) const {
    json gameJson;
    
    // Basic game state
    gameJson["game_state"] = static_cast<int>(game->getGameState());
    gameJson["current_room_type"] = static_cast<int>(game->getCurrentRoomType());
    
    // Player stats
    gameJson["player"] = {
        {"health", game->getPlayerHealth()},
        {"max_health", game->getMaxPlayerHealth()},
        {"shield", game->getPlayerShield()},
        {"current_score", game->getCurrentScore()},
        {"high_score", game->getHighScore()},
        {"turns_remaining", game->getTurnsRemaining()},
        {"max_turns", game->getMaxTurns()},
        {"redraw_charges", game->getRedrawCharges()}
    };
    
    // Progress stats
    gameJson["progress"] = {
        {"rooms_cleared", game->getRoomsCleared()},
        {"current_floor", game->getCurrentFloor()}
    };
    
    // Board state
    gameJson["board"] = serializeBoardState(game->getPlayerBoard());
    
    // Enhancers
    gameJson["enhancers"] = serializeEnhancers(game->getEnhancerManager());
    
    // Number drawing history
    gameJson["number_drawer"] = serializeNumberDrawer(game->getNumberDrawer());
    
    return gameJson;
}

json GameSaveManager::serializeBoardState(const BingoBoard* board) const {
    json boardJson;
    
    if (!board) {
        return boardJson;
    }
    
    // Board cells
    boardJson["cells"] = json::array();
    for (int row = 0; row < board->getBoardSize(); ++row) {
        json rowJson = json::array();
        for (int col = 0; col < board->getBoardSize(); ++col) {
            const BingoCell& cell = board->getCell(row, col);
            json cellJson = {
                {"number", cell.getNumber()},
                {"matched", cell.isMatched()},
                {"highlighted", cell.isHighlighted()}
            };
            rowJson.push_back(cellJson);
        }
        boardJson["cells"].push_back(rowJson);
    }
    
    // Board stats
    boardJson["total_score"] = board->getTotalScore();
    boardJson["completed_lines_count"] = board->getCompletedLines().size();
    
    return boardJson;
}

json GameSaveManager::serializeEnhancers(const EnhancerManager* enhancerManager) const {
    json enhancersJson = json::array();
    
    if (!enhancerManager) {
        return enhancersJson;
    }
    
    const auto& enhancers = enhancerManager->getEnhancers();
    for (const auto& enhancer : enhancers) {
        if (enhancer) {
            // Map display name to factory type
            std::string factoryType = mapNameToFactoryType(enhancer->getName());
            
            json enhancerJson = {
                {"name", enhancer->getName()},
                {"description", enhancer->getDescription()},
                {"type", factoryType}, // Use factory type for recreation
                {"cost", enhancer->getCost()}
            };
            enhancersJson.push_back(enhancerJson);
        }
    }
    
    return enhancersJson;
}

json GameSaveManager::serializeNumberDrawer(const NumberDrawer* numberDrawer) const {
    json drawerJson;
    
    if (!numberDrawer) {
        return drawerJson;
    }
    
    // Save drawing history
    drawerJson["drawn_numbers"] = numberDrawer->getDrawnNumbers();
    
    // Save current state
    drawerJson["current_number"] = numberDrawer->getCurrentNumber();
    drawerJson["has_current_number"] = numberDrawer->hasCurrentNumber();
    drawerJson["remaining_count"] = numberDrawer->getRemainingCount();
    drawerJson["drawn_count"] = numberDrawer->getDrawnCount();
    
    return drawerJson;
}

bool GameSaveManager::deserializeGameState(BingoGame* game, const json& gameJson) const {
    try {
        // Reset game first
        game->reset();
        
        // Restore basic game state
        if (gameJson.contains("game_state")) {
            game->setGameState(static_cast<GameState>(gameJson["game_state"]));
        }
        
        if (gameJson.contains("current_room_type")) {
            game->setCurrentRoomType(static_cast<RoomType>(gameJson["current_room_type"]));
        }
        
        // Restore player stats
        if (gameJson.contains("player")) {
            const auto& player = gameJson["player"];
            
            if (player.contains("health")) {
                game->setPlayerHealth(player["health"]);
            }
            if (player.contains("max_health")) {
                game->setMaxPlayerHealth(player["max_health"]);
            }
            if (player.contains("shield")) {
                game->setPlayerShield(player["shield"]);
            }
            if (player.contains("current_score")) {
                game->setCurrentScore(player["current_score"]);
            }
            if (player.contains("high_score")) {
                game->setHighScore(player["high_score"]);
            }
            if (player.contains("turns_remaining")) {
                game->setTurnsRemaining(player["turns_remaining"]);
            }
            if (player.contains("max_turns")) {
                game->setMaxTurns(player["max_turns"]);
            }
            if (player.contains("redraw_charges")) {
                game->setRedrawCharges(player["redraw_charges"]);
            }
        }
        
        // Restore progress stats
        if (gameJson.contains("progress")) {
            const auto& progress = gameJson["progress"];
            
            if (progress.contains("rooms_cleared")) {
                game->setRoomsCleared(progress["rooms_cleared"]);
            }
            if (progress.contains("current_floor")) {
                game->setCurrentFloor(progress["current_floor"]);
            }
        }
        
        // Restore board state
        if (gameJson.contains("board")) {
            if (!deserializeBoardState(game->getPlayerBoard(), gameJson["board"])) {
                return false;
            }
        }
        
        // Restore enhancers
        if (gameJson.contains("enhancers")) {
            if (!deserializeEnhancers(game->getEnhancerManager(), gameJson["enhancers"])) {
                return false;
            }
        }
        
        // Restore number drawer history
        if (gameJson.contains("number_drawer")) {
            if (!deserializeNumberDrawer(game->getNumberDrawer(), gameJson["number_drawer"])) {
                return false;
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error deserializing game state: " << e.what() << std::endl;
        return false;
    }
}

bool GameSaveManager::deserializeBoardState(BingoBoard* board, const json& boardJson) const {
    try {
        if (!board || !boardJson.contains("cells")) {
            return false;
        }
        
        // Restore board cells
        const auto& cellsJson = boardJson["cells"];
        for (int row = 0; row < board->getBoardSize() && row < static_cast<int>(cellsJson.size()); ++row) {
            const auto& rowJson = cellsJson[row];
            for (int col = 0; col < board->getBoardSize() && col < static_cast<int>(rowJson.size()); ++col) {
                const auto& cellJson = rowJson[col];
                
                BingoCell& cell = board->getCell(row, col);
                
                // Restore cell state
                if (cellJson.contains("number")) {
                    cell.setNumber(cellJson["number"]);
                }
                if (cellJson.contains("matched") && cellJson["matched"]) {
                    cell.setState(CellState::MATCHED);
                }
                if (cellJson.contains("highlighted") && cellJson["highlighted"]) {
                    cell.setHighlight(true);
                }
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error deserializing board state: " << e.what() << std::endl;
        return false;
    }
}

bool GameSaveManager::deserializeEnhancers(EnhancerManager* enhancerManager, const json& enhancersJson) const {
    try {
        if (!enhancerManager) {
            return false;
        }
        
        // Clear existing enhancers
        enhancerManager->clearEnhancers();
        
        // Restore enhancers
        for (const auto& enhancerJson : enhancersJson) {
            if (enhancerJson.contains("type")) {
                std::string type = enhancerJson["type"];
                auto enhancer = enhancerManager->createEnhancer(type);
                if (enhancer) {
                    enhancerManager->addEnhancer(enhancer);
                }
            }
        }
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error deserializing enhancers: " << e.what() << std::endl;
        return false;
    }
}

bool GameSaveManager::validateSaveData(const json& saveData) const {
    // Check for required fields
    if (!saveData.contains("metadata")) {
        return false;
    }
    
    if (!saveData.contains("game_state") || !saveData.contains("player") || 
        !saveData.contains("board") || !saveData.contains("enhancers")) {
        return false;
    }
    
    // Validate metadata
    const auto& metadata = saveData["metadata"];
    if (!metadata.contains("version") || !metadata.contains("save_time")) {
        return false;
    }
    
    return true;
}

bool GameSaveManager::deserializeNumberDrawer(NumberDrawer* numberDrawer, const json& drawerJson) const {
    try {
        if (!numberDrawer) {
            return false;
        }
        
        // Restore drawing history
        if (drawerJson.contains("drawn_numbers")) {
            const auto& drawnNumbers = drawerJson["drawn_numbers"];
            std::vector<int> numbers;
            for (const auto& num : drawnNumbers) {
                numbers.push_back(num);
            }
            numberDrawer->setDrawnNumbers(numbers);
        }
        
        // Restore current state
        if (drawerJson.contains("current_number") && drawerJson.contains("has_current_number")) {
            int currentNumber = drawerJson["current_number"];
            bool hasCurrentNumber = drawerJson["has_current_number"];
            numberDrawer->setCurrentNumber(currentNumber, hasCurrentNumber);
        }
        
        // Rebuild available numbers based on drawn history
        numberDrawer->rebuildAvailableNumbers();
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error deserializing number drawer: " << e.what() << std::endl;
        return false;
    }
}

std::string GameSaveManager::getCurrentTimestamp() const {
    auto now = std::time(nullptr);
    auto* tm = std::localtime(&now);
    
    std::stringstream ss;
    ss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string GameSaveManager::mapNameToFactoryType(const std::string& displayName) const {
    // Map display names to factory type names
    static const std::unordered_map<std::string, std::string> nameMap = {
        {"Gold Coin", "GoldCoin"},
        {"Lucky Star", "LuckyStar"},
        {"Multiplier Mirror", "MultiplierMirror"},
        {"Line Gem", "LineGem"},
        {"Score Bomb", "ScoreBomb"},
        {"Wild Card", "WildCard"},
        {"Double Cell", "DoubleCell"},
        {"Line Accelerator", "LineAccelerator"},
        {"Stabilizer", "Stabilizer"},
        {"Full Board Core", "FullBoardCore"}
    };
    
    auto it = nameMap.find(displayName);
    if (it != nameMap.end()) {
        return it->second;
    }
    
    // If not found, return the original name (fallback)
    return displayName;
}
