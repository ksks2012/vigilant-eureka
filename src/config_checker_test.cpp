#include "Config/ConfigChecker.h"
#include <iostream>

int main() {
    std::cout << "=== CONFIG CHECKER TEST ===" << std::endl;
    
    std::string configPath = "../config/game_config.json";
    
    // Quick validation first
    std::cout << "\n--- Quick Validation ---" << std::endl;
    bool isQuickValid = ConfigChecker::quickValidation(configPath);
    std::cout << "Quick validation result: " << (isQuickValid ? "PASS" : "FAIL") << std::endl;
    
    // Detailed validation for GameConfig
    std::cout << "\n--- GameConfig Path Validation ---" << std::endl;
    auto gameResult = ConfigChecker::checkGameConfigPaths(configPath);
    ConfigChecker::printValidationReport(gameResult, configPath);
    
    // Full validation
    std::cout << "\n--- Full Config Validation ---" << std::endl;
    auto fullResult = ConfigChecker::validateConfigFile(configPath);
    ConfigChecker::printValidationReport(fullResult, configPath);
    
    // Manual check for color paths
    std::cout << "\n--- Manual Color Path Check ---" << std::endl;
    std::cout << "Testing path 'ui.colors.background' vs 'colors.background'" << std::endl;
    
    return 0;
}
