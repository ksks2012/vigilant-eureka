#include "Config/GameConfig.h"
#include <SDL2/SDL.h>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Private implementation class to hide JSON dependency
class GameConfig::ConfigImpl {
public:
    json data;
};

GameConfig& GameConfig::getInstance() {
    static GameConfig instance;
    return instance;
}

bool GameConfig::loadFromFile(const std::string& filename) {
    try {
        if (!impl_) {
            impl_ = std::make_unique<ConfigImpl>();
        }
        
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open config file: " << filename << std::endl;
            return false;
        }
        
        file >> impl_->data;
        loaded_ = true;
        
        std::cout << "Configuration loaded successfully from: " << filename << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading config file: " << e.what() << std::endl;
        loaded_ = false;
        return false;
    }
}

// Display settings
int GameConfig::getWindowWidth() const {
    return getIntFromConfig("display.window_width", 1024);
}

int GameConfig::getWindowHeight() const {
    return getIntFromConfig("display.window_height", 768);
}

int GameConfig::getTargetFPS() const {
    return getIntFromConfig("display.target_fps", 60);
}

int GameConfig::getFrameDelay() const {
    return getIntFromConfig("display.frame_delay_ms", 16);
}

// Gameplay settings
int GameConfig::getBoardSize() const {
    return getIntFromConfig("gameplay.board.size", 5);
}

int GameConfig::getInitialHealth() const {
    return getIntFromConfig("gameplay.player.initial_health", 100);
}

int GameConfig::getMaxHealth() const {
    return getIntFromConfig("gameplay.player.max_health", 100);
}

int GameConfig::getInitialTurns() const {
    return getIntFromConfig("gameplay.player.initial_turns", 10);
}

int GameConfig::getMaxTurns() const {
    return getIntFromConfig("gameplay.player.max_turns", 10);
}

int GameConfig::getBaseScorePerCell() const {
    return getIntFromConfig("gameplay.player.base_score_per_cell", 10);
}

int GameConfig::getInitialRedrawCharges() const {
    return getIntFromConfig("gameplay.player.initial_redraw_charges", 0);
}

// Bingo number ranges
int GameConfig::getBingoRangeMin(char column) const {
    std::string path = "gameplay.board.bingo_ranges." + std::string(1, column) + ".min";
    return getIntFromConfig(path, 1);
}

int GameConfig::getBingoRangeMax(char column) const {
    std::string path = "gameplay.board.bingo_ranges." + std::string(1, column) + ".max";
    return getIntFromConfig(path, 75);
}

// Enhancer settings
int GameConfig::getGoldCoinBonus() const {
    return getIntFromConfig("enhancers.gold_coin.bonus_points", 30);
}

float GameConfig::getLuckyStarMultiplier() const {
    return getFloatFromConfig("enhancers.lucky_star.bonus_multiplier", 0.1f);
}

int GameConfig::getLuckyStarBonus() const {
    return getIntFromConfig("enhancers.lucky_star.bonus_points", 3);
}

float GameConfig::getMultiplierMirrorBonus() const {
    return getFloatFromConfig("enhancers.multiplier_mirror.multiplier_bonus", 0.5f);
}

// UI settings
int GameConfig::getMaxHistoryDisplay() const {
    return getIntFromConfig("ui.history.max_display_count", 10);
}

SDL_Color GameConfig::getBackgroundColor() const {
    return getColorFromConfig("ui.colors.background");
}

SDL_Color GameConfig::getCellNormalColor() const {
    return getColorFromConfig("ui.colors.cell_normal");
}

SDL_Color GameConfig::getCellSelectedColor() const {
    return getColorFromConfig("ui.colors.cell_selected");
}

SDL_Color GameConfig::getCellMatchedColor() const {
    return getColorFromConfig("ui.colors.cell_matched");
}

SDL_Color GameConfig::getCellMatchedSelectedColor() const {
    return getColorFromConfig("ui.colors.cell_matched_selected");
}

SDL_Color GameConfig::getTextPrimaryColor() const {
    return getColorFromConfig("ui.colors.text_primary");
}

SDL_Color GameConfig::getTextSecondaryColor() const {
    return getColorFromConfig("ui.colors.text_secondary");
}

SDL_Color GameConfig::getBorderNormalColor() const {
    return getColorFromConfig("ui.colors.border_normal");
}

SDL_Color GameConfig::getBorderSelectedColor() const {
    return getColorFromConfig("ui.colors.border_selected");
}

SDL_Color GameConfig::getBorderMatchedColor() const {
    return getColorFromConfig("ui.colors.border_matched");
}

SDL_Color GameConfig::getHistoryNewestColor() const {
    return getColorFromConfig("ui.colors.history_newest");
}

SDL_Color GameConfig::getHistoryRecentColor() const {
    return getColorFromConfig("ui.colors.history_recent");
}

SDL_Color GameConfig::getHistoryOldColor() const {
    return getColorFromConfig("ui.colors.history_old");
}

// Layout settings
int GameConfig::getPanelSpacing() const {
    return getIntFromConfig("ui.layout.panel_spacing", 10);
}

int GameConfig::getButtonHeight() const {
    return getIntFromConfig("ui.layout.button_height", 40);
}

int GameConfig::getLabelHeight() const {
    return getIntFromConfig("ui.layout.label_height", 30);
}

int GameConfig::getCellSize() const {
    return getIntFromConfig("ui.layout.cell_size", 60);
}

int GameConfig::getHistoryLabelHeight() const {
    return getIntFromConfig("ui.layout.history_label_height", 25);
}

int GameConfig::getHistoryLabelWidth() const {
    return getIntFromConfig("ui.layout.history_label_width", 280);
}

// Scoring settings
int GameConfig::getMaxHighScores() const {
    return getIntFromConfig("scoring.max_high_scores", 10);
}

int GameConfig::getTargetScore() const {
    return getIntFromConfig("scoring.victory_conditions.target_score", 200);
}

int GameConfig::getLinesRequired() const {
    return getIntFromConfig("scoring.victory_conditions.lines_required", 1);
}

// Helper methods
SDL_Color GameConfig::createColor(int r, int g, int b, int a) const {
    return {static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b), static_cast<Uint8>(a)};
}

SDL_Color GameConfig::getColorFromConfig(const std::string& path) const {
    if (!loaded_ || !impl_) {
        return {255, 255, 255, 255}; // Default white
    }
    
    try {
        // Navigate through nested path
        json current = impl_->data;
        size_t pos = 0;
        size_t next = 0;
        
        while ((next = path.find('.', pos)) != std::string::npos) {
            std::string key = path.substr(pos, next - pos);
            current = current[key];
            pos = next + 1;
        }
        
        std::string finalKey = path.substr(pos);
        json colorObj = current[finalKey];
        
        return createColor(
            colorObj["r"].get<int>(),
            colorObj["g"].get<int>(),
            colorObj["b"].get<int>(),
            colorObj["a"].get<int>()
        );
        
    } catch (const std::exception& e) {
        std::cerr << "Error getting color from config path '" << path << "': " << e.what() << std::endl;
        return {255, 255, 255, 255}; // Default white
    }
}

int GameConfig::getIntFromConfig(const std::string& path, int defaultValue) const {
    if (!loaded_ || !impl_) {
        return defaultValue;
    }
    
    try {
        // Navigate through nested path
        json current = impl_->data;
        size_t pos = 0;
        size_t next = 0;
        
        while ((next = path.find('.', pos)) != std::string::npos) {
            std::string key = path.substr(pos, next - pos);
            current = current[key];
            pos = next + 1;
        }
        
        std::string finalKey = path.substr(pos);
        return current[finalKey].get<int>();
        
    } catch (const std::exception& e) {
        std::cerr << "Error getting int from config path '" << path << "': " << e.what() << std::endl;
        return defaultValue;
    }
}

float GameConfig::getFloatFromConfig(const std::string& path, float defaultValue) const {
    if (!loaded_ || !impl_) {
        return defaultValue;
    }
    
    try {
        // Navigate through nested path
        json current = impl_->data;
        size_t pos = 0;
        size_t next = 0;
        
        while ((next = path.find('.', pos)) != std::string::npos) {
            std::string key = path.substr(pos, next - pos);
            current = current[key];
            pos = next + 1;
        }
        
        std::string finalKey = path.substr(pos);
        return current[finalKey].get<float>();
        
    } catch (const std::exception& e) {
        std::cerr << "Error getting float from config path '" << path << "': " << e.what() << std::endl;
        return defaultValue;
    }
}

std::string GameConfig::getStringFromConfig(const std::string& path, const std::string& defaultValue) const {
    if (!loaded_ || !impl_) {
        return defaultValue;
    }
    
    try {
        // Navigate through nested path
        json current = impl_->data;
        size_t pos = 0;
        size_t next = 0;
        
        while ((next = path.find('.', pos)) != std::string::npos) {
            std::string key = path.substr(pos, next - pos);
            current = current[key];
            pos = next + 1;
        }
        
        std::string finalKey = path.substr(pos);
        return current[finalKey].get<std::string>();
        
    } catch (const std::exception& e) {
        std::cerr << "Error getting string from config path '" << path << "': " << e.what() << std::endl;
        return defaultValue;
    }
}
