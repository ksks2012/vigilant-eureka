#include "Config/ConfigChecker.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <sstream>

using json = nlohmann::json;

ConfigChecker::ValidationResult ConfigChecker::validateConfigFile(const std::string& configPath) {
    ValidationResult result;
    result.isValid = true;

    try {
        // Try to load the config file
        std::ifstream file(configPath);
        if (!file.is_open()) {
            result.isValid = false;
            result.errors.push_back("Cannot open config file: " + configPath);
            return result;
        }

        json config;
        file >> config;

        // Check all expected paths
        auto expectedPaths = getExpectedConfigPaths();
        for (const auto& path : expectedPaths) {
            std::string error;
            if (!validatePath(config, path, error)) {
                result.isValid = false;
                result.errors.push_back("Missing or invalid path '" + path + "': " + error);
                
                // Try to suggest alternatives
                if (path.find("ui.colors.") == 0) {
                    std::string alternativePath = path.substr(3); // Remove "ui."
                    std::string altError;
                    if (validatePath(config, alternativePath, altError)) {
                        result.suggestions.push_back("Found '" + alternativePath + "' but expected '" + path + "' - consider updating config structure");
                    }
                }
            }
        }

        // Validate color paths specifically
        auto colorPaths = getExpectedColorPaths();
        for (const auto& colorPath : colorPaths) {
            std::string error;
            if (!validatePath(config, colorPath, error)) {
                result.warnings.push_back("Color configuration issue for '" + colorPath + "': " + error);
            }
        }

    } catch (const std::exception& e) {
        result.isValid = false;
        result.errors.push_back("JSON parsing error: " + std::string(e.what()));
    }

    return result;
}

ConfigChecker::ValidationResult ConfigChecker::checkGameConfigPaths(const std::string& configPath) {
    ValidationResult result;
    result.isValid = true;

    try {
        std::ifstream file(configPath);
        if (!file.is_open()) {
            result.isValid = false;
            result.errors.push_back("Cannot open config file: " + configPath);
            return result;
        }

        json config;
        file >> config;

        // Check critical GameConfig paths
        std::vector<std::string> criticalPaths = {
            "display.window_width",
            "display.window_height",
            "gameplay.board.size",
            "gameplay.player.initial_coins"
        };

        for (const auto& path : criticalPaths) {
            std::string error;
            if (!validatePath(config, path, error)) {
                result.isValid = false;
                result.errors.push_back("Critical path missing: " + path);
            }
        }

        // Check color paths with fallback detection
        std::vector<std::string> colorKeys = {
            "background", "cell_normal", "cell_selected", "cell_matched",
            "text_primary", "text_secondary", "border_normal", "history_newest"
        };

        bool foundColorConfig = false;
        std::string colorBasePath;

        // Check if colors are under "ui.colors" or just "colors"
        if (config.contains("ui") && config["ui"].contains("colors")) {
            foundColorConfig = true;
            colorBasePath = "ui.colors";
        } else if (config.contains("colors")) {
            foundColorConfig = true;
            colorBasePath = "colors";
            result.warnings.push_back("Colors found at 'colors' but GameConfig expects 'ui.colors'");
        }

        if (!foundColorConfig) {
            result.isValid = false;
            result.errors.push_back("No color configuration found (expected 'ui.colors' or 'colors')");
        } else {
            // Validate individual color entries
            for (const auto& colorKey : colorKeys) {
                std::string fullPath = colorBasePath + "." + colorKey;
                std::string error;
                if (!validatePath(config, fullPath, error)) {
                    result.warnings.push_back("Missing color: " + fullPath);
                }
            }
        }

    } catch (const std::exception& e) {
        result.isValid = false;
        result.errors.push_back("Config validation error: " + std::string(e.what()));
    }

    return result;
}

void ConfigChecker::printValidationReport(const ValidationResult& result, const std::string& configPath) {
    std::cout << "\n=== CONFIG VALIDATION REPORT ===" << std::endl;
    std::cout << "Config File: " << configPath << std::endl;
    std::cout << "Status: " << (result.isValid ? "VALID" : "INVALID") << std::endl;

    if (!result.errors.empty()) {
        std::cout << "\n--- ERRORS ---" << std::endl;
        for (const auto& error : result.errors) {
            std::cout << "❌ " << error << std::endl;
        }
    }

    if (!result.warnings.empty()) {
        std::cout << "\n--- WARNINGS ---" << std::endl;
        for (const auto& warning : result.warnings) {
            std::cout << "⚠️  " << warning << std::endl;
        }
    }

    if (!result.suggestions.empty()) {
        std::cout << "\n--- SUGGESTED FIXES ---" << std::endl;
        for (const auto& suggestion : result.suggestions) {
            std::cout << "💡 " << suggestion << std::endl;
        }
    }

    std::cout << "=== END REPORT ===" << std::endl;
}

bool ConfigChecker::quickValidation(const std::string& configPath) {
    auto result = checkGameConfigPaths(configPath);
    
    if (!result.isValid) {
        std::cout << "❌ Config validation FAILED for: " << configPath << std::endl;
        for (const auto& error : result.errors) {
            std::cout << "   Error: " << error << std::endl;
        }
        return false;
    }

    if (!result.warnings.empty()) {
        std::cout << "⚠️  Config has warnings for: " << configPath << std::endl;
        for (const auto& warning : result.warnings) {
            std::cout << "   Warning: " << warning << std::endl;
        }
    }

    return true;
}

std::vector<std::string> ConfigChecker::getExpectedConfigPaths() {
    return {
        "display.window_width",
        "display.window_height",
        "display.target_fps",
        "display.frame_delay_ms",
        "gameplay.board.size",
        "gameplay.board.bingo_ranges.B.min",
        "gameplay.board.bingo_ranges.B.max",
        "gameplay.board.bingo_ranges.I.min",
        "gameplay.board.bingo_ranges.I.max",
        "gameplay.board.bingo_ranges.N.min",
        "gameplay.board.bingo_ranges.N.max",
        "gameplay.board.bingo_ranges.G.min",
        "gameplay.board.bingo_ranges.G.max",
        "gameplay.board.bingo_ranges.O.min",
        "gameplay.board.bingo_ranges.O.max",
        "gameplay.player.initial_coins",
        "gameplay.player.max_coins",
        "gameplay.player.initial_turns",
        "gameplay.player.max_turns",
        "gameplay.player.base_score_per_cell",
        "gameplay.player.initial_redraw_charges",
        "ui.history.max_display_count"
    };
}

std::vector<std::string> ConfigChecker::getExpectedColorPaths() {
    return {
        "ui.colors.background",
        "ui.colors.cell_normal",
        "ui.colors.cell_selected",
        "ui.colors.cell_matched",
        "ui.colors.cell_matched_selected",
        "ui.colors.text_primary",
        "ui.colors.text_secondary",
        "ui.colors.border_normal",
        "ui.colors.border_selected",
        "ui.colors.border_matched",
        "ui.colors.history_newest",
        "ui.colors.history_recent",
        "ui.colors.history_old"
    };
}

bool ConfigChecker::validatePath(const json& config, const std::string& path, std::string& error) {
    try {
        json current = config;
        std::istringstream pathStream(path);
        std::string key;
        
        while (std::getline(pathStream, key, '.')) {
            if (!current.contains(key)) {
                error = "Key '" + key + "' not found";
                return false;
            }
            current = current[key];
        }
        
        return true;
    } catch (const std::exception& e) {
        error = "Path validation error: " + std::string(e.what());
        return false;
    }
}

bool ConfigChecker::checkPathWithFallbacks(const json& config, const std::string& basePath, 
                                         const std::vector<std::string>& fallbacks, std::string& actualPath) {
    std::string error;
    
    // Try base path first
    if (validatePath(config, basePath, error)) {
        actualPath = basePath;
        return true;
    }
    
    // Try fallbacks
    for (const auto& fallback : fallbacks) {
        if (validatePath(config, fallback, error)) {
            actualPath = fallback;
            return true;
        }
    }
    
    return false;
}
