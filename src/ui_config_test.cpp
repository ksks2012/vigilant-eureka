#include "Config/GameConfig.h"
#include <SDL2/SDL.h>
#include <iostream>

int main() {
    std::cout << "=== GAME CONFIG UI RENDERING TEST ===" << std::endl;
    
    auto& config = GameConfig::getInstance();
    
    // Load config
    std::string configPath = "../config/game_config.json";
    bool loaded = config.loadFromFile(configPath);
    std::cout << "Config loaded: " << (loaded ? "SUCCESS" : "FAILED") << std::endl;
    
    // Test color retrieval
    std::cout << "\n--- Testing Color Configuration ---" << std::endl;
    
    auto bgColor = config.getBackgroundColor();
    std::cout << "Background color: R=" << (int)bgColor.r << " G=" << (int)bgColor.g 
              << " B=" << (int)bgColor.b << " A=" << (int)bgColor.a << std::endl;
    
    auto cellNormal = config.getCellNormalColor();
    std::cout << "Cell normal color: R=" << (int)cellNormal.r << " G=" << (int)cellNormal.g 
              << " B=" << (int)cellNormal.b << " A=" << (int)cellNormal.a << std::endl;
              
    auto cellMatched = config.getCellMatchedColor();
    std::cout << "Cell matched color: R=" << (int)cellMatched.r << " G=" << (int)cellMatched.g 
              << " B=" << (int)cellMatched.b << " A=" << (int)cellMatched.a << std::endl;
              
    auto historyNewest = config.getHistoryNewestColor();
    std::cout << "History newest color: R=" << (int)historyNewest.r << " G=" << (int)historyNewest.g 
              << " B=" << (int)historyNewest.b << " A=" << (int)historyNewest.a << std::endl;
    
    // Test layout values
    std::cout << "\n--- Testing Layout Configuration ---" << std::endl;
    std::cout << "Cell size: " << config.getCellSize() << std::endl;
    std::cout << "History max display: " << config.getMaxHistoryDisplay() << std::endl;
    std::cout << "History label height: " << config.getHistoryLabelHeight() << std::endl;
    
    // Test window dimensions
    std::cout << "\n--- Testing Window Configuration ---" << std::endl;
    std::cout << "Window size: " << config.getWindowWidth() << "x" << config.getWindowHeight() << std::endl;
    
    return 0;
}
