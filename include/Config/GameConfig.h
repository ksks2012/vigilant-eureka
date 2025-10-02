#pragma once

#include <string>
#include <memory>

struct SDL_Color;

/**
 * Configuration manager for game settings loaded from JSON
 * Provides centralized access to all configurable values
 */
class GameConfig {
public:
    // Singleton pattern for global access
    static GameConfig& getInstance();
    
    // Load configuration from JSON file
    bool loadFromFile(const std::string& filename);
    
    // Display settings
    int getWindowWidth() const;
    int getWindowHeight() const;
    int getTargetFPS() const;
    int getFrameDelay() const;
    
    // Gameplay settings
    int getBoardSize() const;
    int getInitialHealth() const;
    int getMaxHealth() const;
    int getInitialTurns() const;
    int getMaxTurns() const;
    int getBaseScorePerCell() const;
    int getInitialRedrawCharges() const;
    
    // Bingo number ranges
    int getBingoRangeMin(char column) const; // B, I, N, G, O
    int getBingoRangeMax(char column) const;
    
    // Enhancer settings
    int getGoldCoinBonus() const;
    float getLuckyStarMultiplier() const;
    int getLuckyStarBonus() const;
    float getMultiplierMirrorBonus() const;
    
    // UI settings
    int getMaxHistoryDisplay() const;
    SDL_Color getBackgroundColor() const;
    SDL_Color getCellNormalColor() const;
    SDL_Color getCellSelectedColor() const;
    SDL_Color getCellMatchedColor() const;
    SDL_Color getCellMatchedSelectedColor() const;
    SDL_Color getTextPrimaryColor() const;
    SDL_Color getTextSecondaryColor() const;
    SDL_Color getBorderNormalColor() const;
    SDL_Color getBorderSelectedColor() const;
    SDL_Color getBorderMatchedColor() const;
    SDL_Color getHistoryNewestColor() const;
    SDL_Color getHistoryRecentColor() const;
    SDL_Color getHistoryOldColor() const;
    
    // Layout settings
    int getPanelSpacing() const;
    int getButtonHeight() const;
    int getLabelHeight() const;
    int getCellSize() const;
    int getHistoryLabelHeight() const;
    int getHistoryLabelWidth() const;
    
    // Scoring settings
    int getMaxHighScores() const;
    int getTargetScore() const;
    int getLinesRequired() const;

private:
    GameConfig() = default;
    ~GameConfig() = default;
    GameConfig(const GameConfig&) = delete;
    GameConfig& operator=(const GameConfig&) = delete;
    
    // Helper methods
    SDL_Color createColor(int r, int g, int b, int a) const;
    SDL_Color getColorFromConfig(const std::string& path) const;
    int getIntFromConfig(const std::string& path, int defaultValue = 0) const;
    float getFloatFromConfig(const std::string& path, float defaultValue = 0.0f) const;
    std::string getStringFromConfig(const std::string& path, const std::string& defaultValue = "") const;
    
    // JSON document storage
    class ConfigImpl;
    std::unique_ptr<ConfigImpl> impl_;
    bool loaded_ = false;
};
