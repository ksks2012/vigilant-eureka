#pragma once

#include "Game/BingoBoard.h"
#include "Game/NumberDrawer.h" 
#include "Items/EnhancerManager.h"
#include "Config/GameConfig.h"
#include <random>
#include <vector>
#include <unordered_map>
#include <string>

// Forward declarations
struct SimulationConfig;
struct SimulationResult;
struct PatternResult;
struct LineTypeStats;

enum class PatternType {
    SINGLE_CELL,         // Single cell match
    ANY_NUMBER,          // Any specific number
    HORIZONTAL_LINE,     // Any horizontal line
    VERTICAL_LINE,       // Any vertical line  
    DIAGONAL_LINE,       // Any diagonal line
    ANY_LINE,            // Any single line
    TWO_LINES,           // Any two lines
    FULL_HOUSE,          // All cells matched
    FOUR_CORNERS,        // Corner cells
    CENTER_CROSS,        // Plus shape around center
    X_PATTERN,           // Diagonal cross pattern
    OUTER_FRAME,         // Border cells
    CUSTOM_PATTERN       // User-defined pattern
};

struct SimulationConfig {
    // Basic simulation parameters
    int numSimulations = 10000;
    int maxDraws = 75;           // Maximum number draws per simulation
    int turnsLimit = 10;         // Game turns limit (affects strategy)
    
    // Coin system simulation
    bool simulateCoins = true;   // Enable coin system simulation
    int initialCoins = 100;      // Starting coins per simulation
    int drawCost = 10;           // Cost per draw when out of turns
    
    // Board generation settings
    bool useRandomBoards = true;
    std::vector<std::vector<int>> fixedBoard; // If not using random boards
    
    // Enhancer effects simulation
    std::vector<std::string> enhancerTypes;
    bool simulateEnhancers = false;
    
    // Pattern analysis settings
    std::vector<PatternType> patternsToAnalyze;
    std::vector<std::vector<std::pair<int, int>>> customPatterns;
    
    // Performance settings
    bool enableDetailedLogging = false;
    bool saveIntermediateResults = false;
    
    // Configuration file paths
    std::string configFilePath = "config/simulation_config.json";
    std::string enhancerConfigPath = "config/enhancer_effects.json";
};

struct PatternResult {
    PatternType type;
    std::string name;
    
    // Probability statistics
    double completionProbability = 0.0;    // P(pattern completed)
    double averageDrawsToComplete = 0.0;    // E[draws to complete]
    double stdDevDrawsToComplete = 0.0;     // Standard deviation
    
    // Score analysis
    double averageScore = 0.0;              // E[score when completed]
    double expectedValue = 0.0;             // P(complete) * E[score]
    
    // Distribution analysis
    std::vector<int> drawsDistribution;     // Histogram of draws needed
    std::vector<int> scoreDistribution;     // Histogram of scores achieved
    
    // Advanced metrics
    double efficiency = 0.0;                // EV per draw
    double riskAdjustedValue = 0.0;         // EV adjusted for probability
};

struct LineTypeStats {
    int totalLines = 0;
    int completedLines = 0;
    double completionRate = 0.0;
    double averageScore = 0.0;
    double averageDraws = 0.0;
};

struct SimulationResult {
    // Simulation metadata
    SimulationConfig config;
    int totalSimulations = 0;
    int successfulSimulations = 0;
    double simulationTime = 0.0;            // Time in seconds
    
    // Overall statistics
    double winRate = 0.0;                   // P(any win condition met)
    double averageScore = 0.0;              // E[final score]
    double averageTurnsUsed = 0.0;          // E[turns consumed]
    double averageCoinsSpent = 0.0;         // E[coins spent]
    
    // Pattern analysis results
    std::vector<PatternResult> patternResults;
    std::unordered_map<std::string, PatternResult> namedPatterns;
    
    // Line type analysis
    LineTypeStats horizontalLines;
    LineTypeStats verticalLines;
    LineTypeStats diagonalLines;
    LineTypeStats allLines;
    
    // Score distribution
    std::vector<int> scoreHistogram;
    int minScore = 0;
    int maxScore = 0;
    double scoreStdDev = 0.0;
    
    // Performance metrics
    double simulationsPerSecond = 0.0;
    
    // Raw data (if enabled)
    std::vector<std::vector<int>> rawScores;
    std::vector<std::vector<int>> rawDrawCounts;
};

class BingoSimulator {
private:
    // Core components
    std::unique_ptr<BingoBoard> simulationBoard_;
    std::unique_ptr<NumberDrawer> numberDrawer_;
    std::unique_ptr<EnhancerManager> enhancerManager_;
    
    // Random number generation
    std::mt19937 rng_;
    std::uniform_int_distribution<int> boardDist_;
    
    // Configuration
    SimulationConfig config_;
    
    // Statistics tracking
    SimulationResult currentResult_;
    std::vector<int> scoreBuffer_;
    std::vector<int> drawCountBuffer_;
    std::vector<int> turnBuffer_;
    std::vector<int> coinsSpentBuffer_;
    
    // Pattern definitions
    std::unordered_map<PatternType, std::vector<std::pair<int, int>>> patterns_;
    std::unordered_map<std::string, std::vector<std::pair<int, int>>> namedPatterns_;
    
public:
    BingoSimulator();
    explicit BingoSimulator(const SimulationConfig& config);
    ~BingoSimulator() = default;
    
    // Configuration management
    bool loadConfig(const std::string& configPath);
    bool saveConfig(const std::string& configPath) const;
    void setConfig(const SimulationConfig& config);
    const SimulationConfig& getConfig() const { return config_; }
    
    // Simulation execution
    SimulationResult runSimulation();
    SimulationResult runSimulation(const SimulationConfig& config);
    
    // Pattern analysis
    PatternResult analyzePattern(PatternType type, int numSimulations = 10000);
    PatternResult analyzeCustomPattern(const std::vector<std::pair<int, int>>& pattern, 
                                       const std::string& name, int numSimulations = 10000);
    
    // Multi-pattern comparison
    std::vector<PatternResult> comparePatterns(const std::vector<PatternType>& patterns,
                                               int numSimulations = 10000);
    
    // Enhancer effect analysis
    SimulationResult simulateWithEnhancers(const std::vector<std::string>& enhancerTypes);
    std::vector<SimulationResult> compareEnhancerEffects(
        const std::vector<std::vector<std::string>>& enhancerCombinations);
    
    // Utility functions
    void printResults(const SimulationResult& result) const;
    void saveResults(const SimulationResult& result, const std::string& filename) const;
    void exportToCsv(const SimulationResult& result, const std::string& filename) const;
    
    // Performance testing
    double benchmarkSimulation(int numSimulations = 1000);
    void profilePatternAnalysis();

private:
    // Core simulation logic
    int runSingleSimulation();
    int runSingleSimulationWithEnhancers();
    bool checkPatternCompletion(const std::vector<std::pair<int, int>>& pattern) const;
    
    // Board management
    void generateRandomBoard();
    void setupBoard(const std::vector<std::vector<int>>& boardData);
    void resetSimulationState();
    
    // Pattern definitions
    void initializePatterns();
    std::vector<std::pair<int, int>> getPatternCells(PatternType type) const;
    
    // Statistics calculation
    void calculateStatistics(SimulationResult& result) const;
    void updatePatternStats(PatternResult& patternResult, 
                           const std::vector<int>& completionDraws,
                           const std::vector<int>& scores) const;
    
    // Data analysis helpers
    double calculateMean(const std::vector<int>& data) const;
    double calculateStdDev(const std::vector<int>& data, double mean) const;
    std::vector<int> createHistogram(const std::vector<int>& data, int bins) const;
    
    // Pattern name conversion
    std::string getPatternTypeName(PatternType type) const;
    
    // Configuration helpers
    bool validateConfig(const SimulationConfig& config) const;
    void setDefaultConfig();
    
    // Performance optimization
    void optimizeForBatch();
    void preallocateBuffers(int size);
};
