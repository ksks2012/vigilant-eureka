#include "Simulator/BingoSimulator.h"
#include "Config/GameConfig.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

void printUsage() {
    std::cout << "Bingo Pattern Simulator - Advanced Statistical Analysis Tool\n\n";
    std::cout << "Usage: BingoSimulator [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -n, --simulations <num>     Number of simulations to run (default: 10000)\n";
    std::cout << "  -t, --turns <num>           Turn limit per game (default: 10)\n";
    std::cout << "  -d, --draws <num>           Maximum draws per simulation (default: 75)\n";
    std::cout << "  --coins <num>               Initial coins per simulation (default: 100)\n";
    std::cout << "  --draw-cost <num>           Cost per extra draw (default: 10)\n";
    std::cout << "  --no-coins                  Disable coin system simulation\n";
    std::cout << "  -c, --config <file>         Load configuration from JSON file\n";
    std::cout << "  -e, --relics <types>     Simulate with relics (comma-separated)\n";
    std::cout << "  -p, --patterns <types>      Analyze specific patterns (comma-separated)\n";
    std::cout << "  -o, --output <file>         Save results to file\n";
    std::cout << "  -v, --verbose               Enable detailed output\n";
    std::cout << "  -b, --benchmark             Run performance benchmark\n";
    std::cout << "  --compare-patterns          Compare all pattern types\n";
    std::cout << "  --compare-relics         Compare relic combinations\n";
    std::cout << "  -h, --help                  Show this help message\n\n";
    
    std::cout << "Pattern Types (short/full names):\n";
    std::cout << "  single_cell/SINGLE_CELL, any_number/ANY_NUMBER\n";
    std::cout << "  horizontal/HORIZONTAL_LINE, vertical/VERTICAL_LINE, diagonal/DIAGONAL_LINE\n";
    std::cout << "  any_line/ANY_LINE, two_lines/TWO_LINES, full_house/FULL_HOUSE\n";
    std::cout << "  four_corners/FOUR_CORNERS, center_cross/CENTER_CROSS\n";
    std::cout << "  x_pattern/X_PATTERN, outer_frame/OUTER_FRAME\n";
    std::cout << "  custom_pattern/CUSTOM_PATTERN\n\n";
    
    std::cout << "Enhancer Types:\n";
    std::cout << "  GoldCoin, LuckyStar, MultiplierMirror, LineGem, ScoreBomb\n\n";
    
    std::cout << "Examples:\n";
    std::cout << "  BingoSimulator -n 50000 -t 15\n";
    std::cout << "  BingoSimulator -p horizontal,vertical,diagonal -o results.json\n";
    std::cout << "  BingoSimulator -e GoldCoin,LuckyStar --compare-relics\n";
    std::cout << "  BingoSimulator -c config/simulation.json --verbose\n";
}

void printBenchmarkResults(double simulationsPerSecond) {
    std::cout << "\n=== PERFORMANCE BENCHMARK ===\n";
    std::cout << "Performance: " << simulationsPerSecond << " simulations/second\n";
    
    // Provide performance context
    if (simulationsPerSecond > 10000) {
        std::cout << "Performance: Excellent - suitable for large-scale analysis\n";
    } else if (simulationsPerSecond > 5000) {
        std::cout << "Performance: Good - suitable for regular analysis\n";
    } else if (simulationsPerSecond > 1000) {
        std::cout << "Performance: Moderate - consider optimizing for large studies\n";
    } else {
        std::cout << "Performance: Slow - optimization recommended\n";
    }
    
    // Estimate time for common simulation sizes
    std::cout << "\nEstimated time for common simulation sizes:\n";
    std::vector<int> sizes = {1000, 10000, 50000, 100000};
    for (int size : sizes) {
        double timeSeconds = size / simulationsPerSecond;
        if (timeSeconds < 60) {
            std::cout << "  " << size << " simulations: " << timeSeconds << " seconds\n";
        } else if (timeSeconds < 3600) {
            std::cout << "  " << size << " simulations: " << (timeSeconds / 60) << " minutes\n";
        } else {
            std::cout << "  " << size << " simulations: " << (timeSeconds / 3600) << " hours\n";
        }
    }
}

PatternType parsePatternType(const std::string& patternName) {
    // Support both short names and full enum names
    if (patternName == "single_cell" || patternName == "SINGLE_CELL") return PatternType::SINGLE_CELL;
    if (patternName == "any_number" || patternName == "ANY_NUMBER") return PatternType::ANY_NUMBER;
    if (patternName == "horizontal" || patternName == "HORIZONTAL_LINE") return PatternType::HORIZONTAL_LINE;
    if (patternName == "vertical" || patternName == "VERTICAL_LINE") return PatternType::VERTICAL_LINE;
    if (patternName == "diagonal" || patternName == "DIAGONAL_LINE") return PatternType::DIAGONAL_LINE;
    if (patternName == "any_line" || patternName == "ANY_LINE") return PatternType::ANY_LINE;
    if (patternName == "two_lines" || patternName == "TWO_LINES") return PatternType::TWO_LINES;
    if (patternName == "full_house" || patternName == "FULL_HOUSE") return PatternType::FULL_HOUSE;
    if (patternName == "four_corners" || patternName == "FOUR_CORNERS") return PatternType::FOUR_CORNERS;
    if (patternName == "center_cross" || patternName == "CENTER_CROSS") return PatternType::CENTER_CROSS;
    if (patternName == "x_pattern" || patternName == "X_PATTERN") return PatternType::X_PATTERN;
    if (patternName == "outer_frame" || patternName == "OUTER_FRAME") return PatternType::OUTER_FRAME;
    if (patternName == "custom_pattern" || patternName == "CUSTOM_PATTERN") return PatternType::CUSTOM_PATTERN;
    
    std::cerr << "Warning: Unknown pattern type '" << patternName << "'\n";
    return PatternType::HORIZONTAL_LINE; // Default fallback
}

std::vector<std::string> splitString(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    
    return tokens;
}

void runPatternComparison(BingoSimulator& simulator, int numSimulations) {
    std::cout << "\n=== PATTERN COMPARISON ANALYSIS ===\n";
    
    std::vector<PatternType> patterns = {
        PatternType::HORIZONTAL_LINE,
        PatternType::VERTICAL_LINE,
        PatternType::DIAGONAL_LINE,
        PatternType::FOUR_CORNERS,
        PatternType::CENTER_CROSS,
        PatternType::X_PATTERN,
        PatternType::FULL_HOUSE
    };
    
    auto results = simulator.comparePatterns(patterns, numSimulations);
    
    std::cout << "\nPattern Comparison Results (sorted by Expected Value):\n";
    std::cout << std::setw(20) << "Pattern" 
              << std::setw(15) << "Probability"
              << std::setw(15) << "Avg Draws"
              << std::setw(15) << "Expected Value"
              << std::setw(15) << "Efficiency\n";
    std::cout << std::string(80, '-') << "\n";
    
    for (const auto& result : results) {
        std::cout << std::setw(20) << result.name
                  << std::setw(15) << std::fixed << std::setprecision(3) << (result.completionProbability * 100) << "%"
                  << std::setw(15) << std::fixed << std::setprecision(1) << result.averageDrawsToComplete
                  << std::setw(15) << std::fixed << std::setprecision(1) << result.expectedValue
                  << std::setw(15) << std::fixed << std::setprecision(3) << result.efficiency << "\n";
    }
}

void runRelicComparison(BingoSimulator& simulator, int numSimulations) {
    std::cout << "\n=== ENHANCER COMPARISON ANALYSIS ===\n";
    
    std::vector<std::vector<std::string>> relicCombinations = {
        {},                                    // No relics (baseline)
        {"GoldCoin"},                         // Single relics
        {"LuckyStar"},
        {"MultiplierMirror"},
        {"GoldCoin", "LuckyStar"},           // Popular combinations
        {"GoldCoin", "MultiplierMirror"},
        {"LuckyStar", "MultiplierMirror"},
        {"GoldCoin", "LuckyStar", "MultiplierMirror"} // Triple combination
    };
    
    std::cout << "\nTesting " << relicCombinations.size() << " relic combinations...\n";
    
    auto results = simulator.compareEnhancerEffects(relicCombinations);
    
    std::cout << "\nEnhancer Comparison Results:\n";
    std::cout << std::setw(30) << "Combination"
              << std::setw(15) << "Win Rate"
              << std::setw(15) << "Avg Score"
              << std::setw(15) << "Score Improve"
              << std::setw(15) << "Efficiency\n";
    std::cout << std::string(90, '-') << "\n";
    
    double baselineScore = results.empty() ? 0 : results[0].averageScore;
    
    for (size_t i = 0; i < results.size(); ++i) {
        const auto& result = results[i];
        
        std::string combinationName;
        if (relicCombinations[i].empty()) {
            combinationName = "None (Baseline)";
        } else {
            combinationName = "";
            for (size_t j = 0; j < relicCombinations[i].size(); ++j) {
                if (j > 0) combinationName += "+";
                combinationName += relicCombinations[i][j];
            }
        }
        
        double improvement = (baselineScore > 0) ? 
            ((result.averageScore - baselineScore) / baselineScore * 100) : 0;
        
        double efficiency = result.averageScore / result.averageTurnsUsed;
        
        std::cout << std::setw(30) << combinationName
                  << std::setw(15) << std::fixed << std::setprecision(1) << (result.winRate * 100) << "%"
                  << std::setw(15) << std::fixed << std::setprecision(1) << result.averageScore
                  << std::setw(15) << std::fixed << std::setprecision(1) << improvement << "%"
                  << std::setw(15) << std::fixed << std::setprecision(2) << efficiency << "\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "Bingo Pattern Simulator v1.0\n";
    std::cout << "Advanced Statistical Analysis Tool\n\n";
    
    // Initialize game configuration
    GameConfig::getInstance();
    
    // Default simulation parameters
    SimulationConfig config;
    config.numSimulations = 10000;
    config.turnsLimit = 10;
    config.maxDraws = 75;
    
    std::string outputFile;
    std::string configFile;
    bool verbose = false;
    bool benchmark = false;
    bool comparePatterns = false;
    bool compareEnhancers = false;
    std::vector<std::string> relicTypes;
    std::vector<std::string> patternTypes;
    
    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage();
            return 0;
        }
        else if (arg == "-n" || arg == "--simulations") {
            if (i + 1 < argc) {
                config.numSimulations = std::stoi(argv[++i]);
            }
        }
        else if (arg == "-t" || arg == "--turns") {
            if (i + 1 < argc) {
                config.turnsLimit = std::stoi(argv[++i]);
            }
        }
        else if (arg == "-d" || arg == "--draws") {
            if (i + 1 < argc) {
                config.maxDraws = std::stoi(argv[++i]);
            }
        }
        else if (arg == "-c" || arg == "--config") {
            if (i + 1 < argc) {
                configFile = argv[++i];
            }
        }
        else if (arg == "-e" || arg == "--relics") {
            if (i + 1 < argc) {
                relicTypes = splitString(argv[++i], ',');
                config.simulateEnhancers = true;
            }
        }
        else if (arg == "-p" || arg == "--patterns") {
            if (i + 1 < argc) {
                patternTypes = splitString(argv[++i], ',');
            }
        }
        else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                outputFile = argv[++i];
            }
        }
        else if (arg == "-v" || arg == "--verbose") {
            verbose = true;
            config.enableDetailedLogging = true;
        }
        else if (arg == "-b" || arg == "--benchmark") {
            benchmark = true;
        }
        else if (arg == "--compare-patterns") {
            comparePatterns = true;
        }
        else if (arg == "--compare-relics") {
            compareEnhancers = true;
        }
    }

    if (verbose) {
        std::cout << "Verbose mode enabled. Detailed logs will be shown.\n";
    }
    
    // Setup relic types
    if (!relicTypes.empty()) {
        config.relicTypes = relicTypes;
    }
    
    // Setup pattern types
    if (!patternTypes.empty()) {
        config.patternsToAnalyze.clear();
        for (const auto& patternName : patternTypes) {
            config.patternsToAnalyze.push_back(parsePatternType(patternName));
        }
    }
    
    // Create simulator
    BingoSimulator simulator(config);
    
    // Load config file if specified
    if (!configFile.empty()) {
        if (!simulator.loadConfig(configFile)) {
            std::cerr << "Failed to load configuration file: " << configFile << std::endl;
            return 1;
        }
        std::cout << "Configuration loaded from: " << configFile << std::endl;
    }
    
    // Run benchmark if requested
    if (benchmark) {
        std::cout << "Running performance benchmark...\n";
        double performance = simulator.benchmarkSimulation(1000);
        printBenchmarkResults(performance);
        
        if (!comparePatterns && !compareEnhancers) {
            return 0; // Exit after benchmark if no other operations requested
        }
    }
    
    // Run pattern comparison
    if (comparePatterns) {
        runPatternComparison(simulator, config.numSimulations);
        return 0;
    }
    
    // Run relic comparison
    if (compareEnhancers) {
        runRelicComparison(simulator, config.numSimulations);
        return 0;
    }
    
    // Run standard simulation
    std::cout << "Starting simulation with parameters:\n";
    std::cout << "- Simulations: " << config.numSimulations << "\n";
    std::cout << "- Turn limit: " << config.turnsLimit << "\n";
    std::cout << "- Max draws: " << config.maxDraws << "\n";
    std::cout << "- Coin system: " << (config.simulateCoins ? "Enabled" : "Disabled") << "\n";
    if (config.simulateCoins) {
        std::cout << "  - Initial coins: " << config.initialCoins << "\n";
        std::cout << "  - Draw cost: " << config.drawCost << "\n";
    }
    std::cout << "- Enhancers: " << (config.simulateEnhancers ? "Enabled" : "Disabled") << "\n";
    std::cout << "- Patterns to analyze: " << config.patternsToAnalyze.size() << "\n\n";
    
    auto result = simulator.runSimulation();
    
    // Print results
    simulator.printResults(result);
    
    // Save results if output file specified
    if (!outputFile.empty()) {
        simulator.saveResults(result, outputFile);
        std::cout << "\nResults saved to: " << outputFile << std::endl;
    }
    
    std::cout << "\nSimulation completed successfully!\n";
    
    return 0;
}
