#pragma once

#include <string>
#include <vector>
#include <map>
#include <nlohmann/json.hpp>

/**
 * ConfigChecker - Validates and diagnoses configuration file issues
 * 
 * This utility class helps identify configuration problems by:
 * 1. Checking if required configuration keys exist
 * 2. Validating data types and value ranges
 * 3. Reporting missing or invalid configuration entries
 * 4. Suggesting fixes for common configuration issues
 */
class ConfigChecker {
public:
    struct ValidationResult {
        bool isValid;
        std::vector<std::string> errors;
        std::vector<std::string> warnings;
        std::vector<std::string> suggestions;
    };

    /**
     * Validate configuration file against expected schema
     * @param configPath Path to configuration file
     * @return ValidationResult with detailed diagnostics
     */
    static ValidationResult validateConfigFile(const std::string& configPath);

    /**
     * Check specific configuration paths that GameConfig expects
     * @param configPath Path to configuration file
     * @return ValidationResult focusing on GameConfig requirements
     */
    static ValidationResult checkGameConfigPaths(const std::string& configPath);

    /**
     * Print detailed validation report to console
     * @param result ValidationResult to display
     * @param configPath Original config file path for context
     */
    static void printValidationReport(const ValidationResult& result, const std::string& configPath);

    /**
     * Quick check for common configuration issues
     * @param configPath Path to configuration file
     * @return true if config appears valid, false if issues found
     */
    static bool quickValidation(const std::string& configPath);

private:
    // Expected configuration paths that GameConfig uses
    static std::vector<std::string> getExpectedConfigPaths();
    
    // Expected color configuration paths
    static std::vector<std::string> getExpectedColorPaths();
    
    // Validate individual configuration path
    static bool validatePath(const nlohmann::json& config, const std::string& path, std::string& error);
    
    // Check if path exists with fallback variants
    static bool checkPathWithFallbacks(const nlohmann::json& config, const std::string& basePath, 
                                     const std::vector<std::string>& fallbacks, std::string& actualPath);
};
