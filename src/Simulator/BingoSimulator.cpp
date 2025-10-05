#include "Simulator/BingoSimulator.h"
#include "Game/BingoCell.h"
#include <chrono>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

BingoSimulator::BingoSimulator() 
    : simulationBoard_(std::make_unique<BingoBoard>()),
      numberDrawer_(std::make_unique<NumberDrawer>()),
      enhancerManager_(std::make_unique<EnhancerManager>()),
      rng_(std::random_device{}()),
      boardDist_(1, 75) {
    
    setDefaultConfig();
    initializePatterns();
    preallocateBuffers(config_.numSimulations);
}

BingoSimulator::BingoSimulator(const SimulationConfig& config)
    : BingoSimulator() {
    setConfig(config);
}

bool BingoSimulator::loadConfig(const std::string& configPath) {
    try {
        std::ifstream file(configPath);
        if (!file.is_open()) {
            std::cerr << "Failed to open config file: " << configPath << std::endl;
            return false;
        }
        
        json configJson;
        file >> configJson;
        
        // Parse basic simulation parameters
        if (configJson.contains("numSimulations")) {
            config_.numSimulations = configJson["numSimulations"];
        }
        if (configJson.contains("maxDraws")) {
            config_.maxDraws = configJson["maxDraws"];
        }
        if (configJson.contains("turnsLimit")) {
            config_.turnsLimit = configJson["turnsLimit"];
        }
        
        // Parse coin system settings
        if (configJson.contains("simulateCoins")) {
            config_.simulateCoins = configJson["simulateCoins"];
        }
        if (configJson.contains("initialCoins")) {
            config_.initialCoins = configJson["initialCoins"];
        }
        if (configJson.contains("drawCost")) {
            config_.drawCost = configJson["drawCost"];
        }
        
        // Parse enhancer settings
        if (configJson.contains("enhancers")) {
            config_.simulateEnhancers = configJson["enhancers"].get<bool>();
        }
        if (configJson.contains("enhancerTypes")) {
            config_.enhancerTypes = configJson["enhancerTypes"].get<std::vector<std::string>>();
        }
        
        // Parse patterns to analyze
        if (configJson.contains("patternsToAnalyze")) {
            config_.patternsToAnalyze.clear();
            for (const auto& patternName : configJson["patternsToAnalyze"]) {
                std::string name = patternName.get<std::string>();
                if (name == "HORIZONTAL_LINE") config_.patternsToAnalyze.push_back(PatternType::HORIZONTAL_LINE);
                else if (name == "VERTICAL_LINE") config_.patternsToAnalyze.push_back(PatternType::VERTICAL_LINE);
                else if (name == "DIAGONAL_LINE") config_.patternsToAnalyze.push_back(PatternType::DIAGONAL_LINE);
                else if (name == "ANY_LINE") config_.patternsToAnalyze.push_back(PatternType::ANY_LINE);
                else if (name == "FULL_HOUSE") config_.patternsToAnalyze.push_back(PatternType::FULL_HOUSE);
                else if (name == "FOUR_CORNERS") config_.patternsToAnalyze.push_back(PatternType::FOUR_CORNERS);
                else if (name == "CENTER_CROSS") config_.patternsToAnalyze.push_back(PatternType::CENTER_CROSS);
                else if (name == "X_PATTERN") config_.patternsToAnalyze.push_back(PatternType::X_PATTERN);
            }
        }
        
        return validateConfig(config_);
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading config: " << e.what() << std::endl;
        return false;
    }
}

bool BingoSimulator::saveConfig(const std::string& configPath) const {
    try {
        json configJson;
        
        configJson["numSimulations"] = config_.numSimulations;
        configJson["maxDraws"] = config_.maxDraws;
        configJson["turnsLimit"] = config_.turnsLimit;
        configJson["simulateCoins"] = config_.simulateCoins;
        configJson["initialCoins"] = config_.initialCoins;
        configJson["drawCost"] = config_.drawCost;
        configJson["enhancers"] = config_.simulateEnhancers;
        configJson["enhancerTypes"] = config_.enhancerTypes;
        
        // Convert pattern types to strings
        std::vector<std::string> patternNames;
        for (const auto& pattern : config_.patternsToAnalyze) {
            switch (pattern) {
                case PatternType::HORIZONTAL_LINE: patternNames.push_back("HORIZONTAL_LINE"); break;
                case PatternType::VERTICAL_LINE: patternNames.push_back("VERTICAL_LINE"); break;
                case PatternType::DIAGONAL_LINE: patternNames.push_back("DIAGONAL_LINE"); break;
                case PatternType::ANY_LINE: patternNames.push_back("ANY_LINE"); break;
                case PatternType::FULL_HOUSE: patternNames.push_back("FULL_HOUSE"); break;
                case PatternType::FOUR_CORNERS: patternNames.push_back("FOUR_CORNERS"); break;
                case PatternType::CENTER_CROSS: patternNames.push_back("CENTER_CROSS"); break;
                case PatternType::X_PATTERN: patternNames.push_back("X_PATTERN"); break;
                default: break;
            }
        }
        configJson["patternsToAnalyze"] = patternNames;
        
        std::ofstream file(configPath);
        file << configJson.dump(2);
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error saving config: " << e.what() << std::endl;
        return false;
    }
}

void BingoSimulator::setConfig(const SimulationConfig& config) {
    if (validateConfig(config)) {
        config_ = config;
        preallocateBuffers(config_.numSimulations);
    }
}

SimulationResult BingoSimulator::runSimulation() {
    return runSimulation(config_);
}

SimulationResult BingoSimulator::runSimulation(const SimulationConfig& config) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    SimulationResult result;
    result.config = config;
    result.totalSimulations = config.numSimulations;
    
    // Clear buffers
    scoreBuffer_.clear();
    drawCountBuffer_.clear();
    turnBuffer_.clear();
    coinsSpentBuffer_.clear();
    
    std::cout << "Running " << config.numSimulations << " simulations...\n";
    
    // Run simulations
    int successCount = 0;
    for (int i = 0; i < config.numSimulations; ++i) {
        if (i % (config.numSimulations / 10) == 0) {
            std::cout << "Progress: " << (i * 100 / config.numSimulations) << "%\n";
        }
        
        resetSimulationState();
        
        int finalScore;
        if (config.simulateEnhancers) {
            finalScore = runSingleSimulationWithEnhancers();
        } else {
            finalScore = runSingleSimulation();
        }
        
        scoreBuffer_.push_back(finalScore);
        drawCountBuffer_.push_back(numberDrawer_->getDrawnCount());
        
        if (finalScore > 0) {
            successCount++;
        }
    }
    
    result.successfulSimulations = successCount;
    
    // Calculate statistics
    calculateStatistics(result);
    
    // Analyze patterns if requested
    for (const auto& patternType : config.patternsToAnalyze) {
        PatternResult patternResult = analyzePattern(patternType, config.numSimulations);
        result.patternResults.push_back(patternResult);
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    result.simulationTime = duration.count() / 1000000.0;
    result.simulationsPerSecond = config.numSimulations / result.simulationTime;
    
    std::cout << "Simulation completed in " << result.simulationTime << " seconds\n";
    std::cout << "Performance: " << result.simulationsPerSecond << " simulations/second\n";
    
    return result;
}

PatternResult BingoSimulator::analyzePattern(PatternType type, int numSimulations) {
    PatternResult result;
    result.type = type;
    result.name = getPatternTypeName(type);
    
    std::vector<int> completionDraws;
    std::vector<int> completionScores;
    
    auto pattern = getPatternCells(type);
    if (pattern.empty()) {
        std::cerr << "Warning: Empty pattern for type " << static_cast<int>(type) << std::endl;
        return result;
    }
    
    int completedCount = 0;
    
    for (int i = 0; i < numSimulations; ++i) {
        resetSimulationState();
        generateRandomBoard();
        
        int drawCount = 0;
        int currentScore = 0;
        bool patternCompleted = false;
        
        while (drawCount < config_.maxDraws && !patternCompleted) {
            if (numberDrawer_->isEmpty()) break;
            
            int drawnNumber = numberDrawer_->drawNumber();
            drawCount++;
            
            if (simulationBoard_->matchNumber(drawnNumber)) {
                currentScore += 10; // Base score per match
            }
            
            patternCompleted = checkPatternCompletion(pattern);
            
            if (patternCompleted) {
                completedCount++;
                completionDraws.push_back(drawCount);
                completionScores.push_back(currentScore);
                break;
            }
        }
    }
    
    // Calculate pattern statistics
    updatePatternStats(result, completionDraws, completionScores);
    result.completionProbability = static_cast<double>(completedCount) / numSimulations;
    
    return result;
}

PatternResult BingoSimulator::analyzeCustomPattern(const std::vector<std::pair<int, int>>& pattern, 
                                                   const std::string& name, int numSimulations) {
    PatternResult result;
    result.type = PatternType::CUSTOM_PATTERN;
    result.name = name;
    
    std::vector<int> completionDraws;
    std::vector<int> completionScores;
    
    int completedCount = 0;
    
    for (int i = 0; i < numSimulations; ++i) {
        resetSimulationState();
        generateRandomBoard();
        
        int drawCount = 0;
        int currentScore = 0;
        bool patternCompleted = false;
        
        while (drawCount < config_.maxDraws && !patternCompleted) {
            if (numberDrawer_->isEmpty()) break;
            
            int drawnNumber = numberDrawer_->drawNumber();
            drawCount++;
            
            if (simulationBoard_->matchNumber(drawnNumber)) {
                currentScore += 10;
            }
            
            patternCompleted = checkPatternCompletion(pattern);
            
            if (patternCompleted) {
                completedCount++;
                completionDraws.push_back(drawCount);
                completionScores.push_back(currentScore);
                break;
            }
        }
    }
    
    updatePatternStats(result, completionDraws, completionScores);
    result.completionProbability = static_cast<double>(completedCount) / numSimulations;
    
    return result;
}

std::vector<PatternResult> BingoSimulator::comparePatterns(const std::vector<PatternType>& patterns,
                                                           int numSimulations) {
    std::vector<PatternResult> results;
    
    std::cout << "Comparing " << patterns.size() << " patterns...\n";
    
    for (size_t i = 0; i < patterns.size(); ++i) {
        std::cout << "Analyzing pattern " << (i + 1) << "/" << patterns.size() << "\n";
        PatternResult result = analyzePattern(patterns[i], numSimulations);
        results.push_back(result);
    }
    
    // Sort by expected value (descending)
    std::sort(results.begin(), results.end(), 
              [](const PatternResult& a, const PatternResult& b) {
                  return a.expectedValue > b.expectedValue;
              });
    
    return results;
}

void BingoSimulator::printResults(const SimulationResult& result) const {
    std::cout << "\n=== SIMULATION RESULTS ===\n";
    std::cout << "Total simulations: " << result.totalSimulations << "\n";
    std::cout << "Successful simulations: " << result.successfulSimulations << "\n";
    std::cout << "Win rate: " << (result.winRate * 100) << "%\n";
    std::cout << "Average score: " << result.averageScore << "\n";
    std::cout << "Average turns used: " << result.averageTurnsUsed << "\n";
    std::cout << "Average coins spent: " << result.averageCoinsSpent << "\n";
    std::cout << "Simulation time: " << result.simulationTime << " seconds\n";
    std::cout << "Performance: " << result.simulationsPerSecond << " sims/sec\n";
    
    if (!result.patternResults.empty()) {
        std::cout << "\n=== PATTERN ANALYSIS ===\n";
        for (const auto& pattern : result.patternResults) {
            std::cout << "Pattern: " << pattern.name << "\n";
            std::cout << "  Completion probability: " << (pattern.completionProbability * 100) << "%\n";
            std::cout << "  Average draws to complete: " << pattern.averageDrawsToComplete << "\n";
            std::cout << "  Expected value: " << pattern.expectedValue << "\n";
            std::cout << "  Efficiency (EV/draw): " << pattern.efficiency << "\n\n";
        }
    }
}

// Private implementation methods

int BingoSimulator::runSingleSimulation() {
    generateRandomBoard();
    
    int turnsUsed = 0;
    int totalScore = 0;
    int coinsSpent = 0;
    int availableCoins = config_.initialCoins;
    
    while (!numberDrawer_->isEmpty()) {
        bool needsCoins = (turnsUsed >= config_.turnsLimit);
        
        // Check if turns are exhausted
        if (needsCoins) {
            if (config_.simulateCoins) {
                // Coin system enabled: check if we can afford the draw
                if (availableCoins < config_.drawCost) {
                    // Out of coins, simulation ends
                    break;
                }
                // Spend coins for extra draw
                availableCoins -= config_.drawCost;
                coinsSpent += config_.drawCost;
            } else {
                // Coin system disabled: no extra draws allowed when turns exhausted
                break;
            }
        }
        
        int drawnNumber = numberDrawer_->drawNumber();
        
        if (simulationBoard_->matchNumber(drawnNumber)) {
            totalScore += 10; // Base score per match
        }
        
        if (!needsCoins) {
            turnsUsed++;
        }
        
        // Check for line completions
        auto newLines = simulationBoard_->checkForNewLines();
        for (const auto& line : newLines) {
            totalScore += 50; // Bonus for line completion
        }
        
        // Check for full house
        if (simulationBoard_->isBingo()) {
            totalScore += 500; // Full house bonus
            break;
        }
    }
    
    // Store coins spent for statistics
    coinsSpentBuffer_.push_back(coinsSpent);
    
    return totalScore;
}

int BingoSimulator::runSingleSimulationWithEnhancers() {
    generateRandomBoard();
    
    // Setup enhancers based on config
    enhancerManager_->clearEnhancers();
    for (const auto& enhancerType : config_.enhancerTypes) {
        auto enhancer = enhancerManager_->createEnhancer(enhancerType);
        if (enhancer) {
            enhancerManager_->addEnhancer(enhancer);
        }
    }
    
    int turnsUsed = 0;
    int totalScore = 0;
    int coinsSpent = 0;
    int availableCoins = config_.initialCoins;
    
    while (!numberDrawer_->isEmpty()) {
        bool needsCoins = (turnsUsed >= config_.turnsLimit);
        
        // Check if turns are exhausted
        if (needsCoins) {
            if (config_.simulateCoins) {
                // Coin system enabled: check if we can afford the draw
                if (availableCoins < config_.drawCost) {
                    // Out of coins, simulation ends
                    break;
                }
                // Spend coins for extra draw
                availableCoins -= config_.drawCost;
                coinsSpent += config_.drawCost;
            } else {
                // Coin system disabled: no extra draws allowed when turns exhausted
                break;
            }
        }
        
        enhancerManager_->processTurnStart();
        
        int drawnNumber = numberDrawer_->drawNumber();
        
        if (simulationBoard_->matchNumber(drawnNumber)) {
            int baseScore = 10;
            int enhancedScore = enhancerManager_->processCellMatched(baseScore);
            totalScore += enhancedScore;
        }
        
        if (!needsCoins) {
            turnsUsed++;
        }
        
        // Check for line completions
        auto newLines = simulationBoard_->checkForNewLines();
        for (const auto& line : newLines) {
            int lineBonus = 50;
            int enhancedBonus = enhancerManager_->processLineBonus(lineBonus);
            totalScore += enhancedBonus;
        }
        
        // Check for full house
        if (simulationBoard_->isBingo()) {
            int fullHouseBonus = 500;
            int enhancedBonus = enhancerManager_->processLineBonus(fullHouseBonus);
            totalScore += enhancedBonus;
            break;
        }
        
        enhancerManager_->processTurnEnd();
    }
    
    // Store coins spent for statistics
    coinsSpentBuffer_.push_back(coinsSpent);
    
    return totalScore;
}

bool BingoSimulator::checkPatternCompletion(const std::vector<std::pair<int, int>>& pattern) const {
    for (const auto& pos : pattern) {
        if (!simulationBoard_->getCell(pos.first, pos.second).isMatched()) {
            return false;
        }
    }
    return true;
}

void BingoSimulator::generateRandomBoard() {
    simulationBoard_->generateRandomBoard();
}

void BingoSimulator::resetSimulationState() {
    simulationBoard_->reset();
    numberDrawer_->reset();
}

void BingoSimulator::initializePatterns() {
    // Horizontal lines
    patterns_[PatternType::HORIZONTAL_LINE] = {{0,0}, {0,1}, {0,2}, {0,3}, {0,4}};
    
    // Vertical lines
    patterns_[PatternType::VERTICAL_LINE] = {{0,0}, {1,0}, {2,0}, {3,0}, {4,0}};
    
    // Diagonal lines
    patterns_[PatternType::DIAGONAL_LINE] = {{0,0}, {1,1}, {2,2}, {3,3}, {4,4}};
    
    // Four corners
    patterns_[PatternType::FOUR_CORNERS] = {{0,0}, {0,4}, {4,0}, {4,4}};
    
    // Center cross
    patterns_[PatternType::CENTER_CROSS] = {{2,2}, {1,2}, {3,2}, {2,1}, {2,3}};
    
    // X pattern
    patterns_[PatternType::X_PATTERN] = {{0,0}, {1,1}, {2,2}, {3,3}, {4,4}, {0,4}, {1,3}, {3,1}, {4,0}};
    
    // Full house (all cells)
    std::vector<std::pair<int, int>> fullHouse;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            fullHouse.push_back({i, j});
        }
    }
    patterns_[PatternType::FULL_HOUSE] = fullHouse;
}

std::vector<std::pair<int, int>> BingoSimulator::getPatternCells(PatternType type) const {
    auto it = patterns_.find(type);
    if (it != patterns_.end()) {
        return it->second;
    }
    return {};
}

void BingoSimulator::calculateStatistics(SimulationResult& result) const {
    if (scoreBuffer_.empty()) return;
    
    result.averageScore = calculateMean(scoreBuffer_);
    result.scoreStdDev = calculateStdDev(scoreBuffer_, result.averageScore);
    
    result.minScore = *std::min_element(scoreBuffer_.begin(), scoreBuffer_.end());
    result.maxScore = *std::max_element(scoreBuffer_.begin(), scoreBuffer_.end());
    
    result.winRate = static_cast<double>(result.successfulSimulations) / result.totalSimulations;
    
    if (!drawCountBuffer_.empty()) {
        result.averageTurnsUsed = calculateMean(drawCountBuffer_);
    }
    
    // Calculate average coins spent
    if (!coinsSpentBuffer_.empty()) {
        result.averageCoinsSpent = calculateMean(coinsSpentBuffer_);
    }
    
    // Create score histogram
    result.scoreHistogram = createHistogram(scoreBuffer_, 20);
}

void BingoSimulator::updatePatternStats(PatternResult& patternResult, 
                                        const std::vector<int>& completionDraws,
                                        const std::vector<int>& scores) const {
    if (!completionDraws.empty()) {
        patternResult.averageDrawsToComplete = calculateMean(completionDraws);
        patternResult.stdDevDrawsToComplete = calculateStdDev(completionDraws, patternResult.averageDrawsToComplete);
    }
    
    if (!scores.empty()) {
        patternResult.averageScore = calculateMean(scores);
    }
    
    patternResult.expectedValue = patternResult.completionProbability * patternResult.averageScore;
    
    if (patternResult.averageDrawsToComplete > 0) {
        patternResult.efficiency = patternResult.expectedValue / patternResult.averageDrawsToComplete;
    }
    
    patternResult.riskAdjustedValue = patternResult.expectedValue * patternResult.completionProbability;
}

double BingoSimulator::calculateMean(const std::vector<int>& data) const {
    if (data.empty()) return 0.0;
    return static_cast<double>(std::accumulate(data.begin(), data.end(), 0)) / data.size();
}

double BingoSimulator::calculateStdDev(const std::vector<int>& data, double mean) const {
    if (data.empty()) return 0.0;
    
    double squaredSum = 0.0;
    for (int value : data) {
        double diff = value - mean;
        squaredSum += diff * diff;
    }
    
    return std::sqrt(squaredSum / data.size());
}

std::vector<int> BingoSimulator::createHistogram(const std::vector<int>& data, int bins) const {
    if (data.empty()) return {};
    
    int minVal = *std::min_element(data.begin(), data.end());
    int maxVal = *std::max_element(data.begin(), data.end());
    
    if (minVal == maxVal) return {static_cast<int>(data.size())};
    
    std::vector<int> histogram(bins, 0);
    double binWidth = static_cast<double>(maxVal - minVal) / bins;
    
    for (int value : data) {
        int binIndex = static_cast<int>((value - minVal) / binWidth);
        if (binIndex >= bins) binIndex = bins - 1;
        histogram[binIndex]++;
    }
    
    return histogram;
}

bool BingoSimulator::validateConfig(const SimulationConfig& config) const {
    if (config.numSimulations <= 0 || config.numSimulations > 1000000) {
        std::cerr << "Invalid number of simulations: " << config.numSimulations << std::endl;
        return false;
    }
    
    if (config.maxDraws <= 0 || config.maxDraws > 75) {
        std::cerr << "Invalid max draws: " << config.maxDraws << std::endl;
        return false;
    }
    
    if (config.turnsLimit <= 0 || config.turnsLimit > 50) {
        std::cerr << "Invalid turns limit: " << config.turnsLimit << std::endl;
        return false;
    }
    
    return true;
}

void BingoSimulator::setDefaultConfig() {
    config_.numSimulations = 10000;
    config_.maxDraws = 75;
    config_.turnsLimit = 10;
    config_.simulateCoins = true;
    config_.initialCoins = 100;
    config_.drawCost = 10;
    config_.useRandomBoards = true;
    config_.simulateEnhancers = false;
    config_.enableDetailedLogging = false;
    config_.saveIntermediateResults = false;
    
    // Default patterns to analyze
    config_.patternsToAnalyze = {
        PatternType::HORIZONTAL_LINE,
        PatternType::VERTICAL_LINE,
        PatternType::DIAGONAL_LINE,
        PatternType::ANY_LINE,
        PatternType::FOUR_CORNERS
    };
}

void BingoSimulator::preallocateBuffers(int size) {
    scoreBuffer_.reserve(size);
    drawCountBuffer_.reserve(size);
    turnBuffer_.reserve(size);
    coinsSpentBuffer_.reserve(size);
}

double BingoSimulator::benchmarkSimulation(int numSimulations) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < numSimulations; ++i) {
        resetSimulationState();
        runSingleSimulation();
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    double seconds = duration.count() / 1000000.0;
    
    return numSimulations / seconds;
}

SimulationResult BingoSimulator::simulateWithEnhancers(const std::vector<std::string>& enhancerTypes) {
    SimulationConfig tempConfig = config_;
    tempConfig.simulateEnhancers = true;
    tempConfig.enhancerTypes = enhancerTypes;
    
    return runSimulation(tempConfig);
}

std::vector<SimulationResult> BingoSimulator::compareEnhancerEffects(
    const std::vector<std::vector<std::string>>& enhancerCombinations) {
    
    std::vector<SimulationResult> results;
    
    for (const auto& combination : enhancerCombinations) {
        std::cout << "Testing enhancer combination: ";
        if (combination.empty()) {
            std::cout << "None (baseline)";
        } else {
            for (size_t i = 0; i < combination.size(); ++i) {
                if (i > 0) std::cout << " + ";
                std::cout << combination[i];
            }
        }
        std::cout << std::endl;
        
        SimulationResult result = simulateWithEnhancers(combination);
        results.push_back(result);
    }
    
    return results;
}

void BingoSimulator::saveResults(const SimulationResult& result, const std::string& filename) const {
    try {
        json resultJson;
        
        // Basic simulation info
        resultJson["metadata"]["total_simulations"] = result.totalSimulations;
        resultJson["metadata"]["successful_simulations"] = result.successfulSimulations;
        resultJson["metadata"]["simulation_time"] = result.simulationTime;
        resultJson["metadata"]["simulations_per_second"] = result.simulationsPerSecond;
        
        // Overall statistics
        resultJson["statistics"]["win_rate"] = result.winRate;
        resultJson["statistics"]["average_score"] = result.averageScore;
        resultJson["statistics"]["average_turns_used"] = result.averageTurnsUsed;
        resultJson["statistics"]["score_std_dev"] = result.scoreStdDev;
        resultJson["statistics"]["min_score"] = result.minScore;
        resultJson["statistics"]["max_score"] = result.maxScore;
        
        // Pattern results
        for (const auto& pattern : result.patternResults) {
            json patternJson;
            patternJson["completion_probability"] = pattern.completionProbability;
            patternJson["average_draws_to_complete"] = pattern.averageDrawsToComplete;
            patternJson["average_score"] = pattern.averageScore;
            patternJson["expected_value"] = pattern.expectedValue;
            patternJson["efficiency"] = pattern.efficiency;
            
            resultJson["patterns"][pattern.name] = patternJson;
        }
        
        // Save to file
        std::ofstream file(filename);
        file << resultJson.dump(2);
        file.close();
        
    } catch (const std::exception& e) {
        std::cerr << "Error saving results: " << e.what() << std::endl;
    }
}

void BingoSimulator::exportToCsv(const SimulationResult& result, const std::string& filename) const {
    try {
        std::ofstream file(filename);
        
        // CSV header
        file << "Pattern,Completion_Probability,Average_Draws,Average_Score,Expected_Value,Efficiency\n";
        
        // Pattern data
        for (const auto& pattern : result.patternResults) {
            file << pattern.name << ","
                 << pattern.completionProbability << ","
                 << pattern.averageDrawsToComplete << ","
                 << pattern.averageScore << ","
                 << pattern.expectedValue << ","
                 << pattern.efficiency << "\n";
        }
        
        file.close();
        
    } catch (const std::exception& e) {
        std::cerr << "Error exporting to CSV: " << e.what() << std::endl;
    }
}

void BingoSimulator::profilePatternAnalysis() {
    std::cout << "\n=== PATTERN ANALYSIS PROFILING ===\n";
    
    std::vector<PatternType> patterns = {
        PatternType::HORIZONTAL_LINE,
        PatternType::VERTICAL_LINE,
        PatternType::DIAGONAL_LINE,
        PatternType::FOUR_CORNERS,
        PatternType::FULL_HOUSE
    };
    
    for (auto pattern : patterns) {
        auto startTime = std::chrono::high_resolution_clock::now();
        
        analyzePattern(pattern, 1000); // Use smaller sample for profiling
        
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        
        std::cout << "Pattern " << static_cast<int>(pattern) 
                  << " analysis time: " << duration.count() << " ms\n";
    }
}

std::string BingoSimulator::getPatternTypeName(PatternType type) const {
    switch (type) {
        case PatternType::SINGLE_CELL:
            return "SINGLE_CELL";
        case PatternType::ANY_NUMBER:
            return "ANY_NUMBER";
        case PatternType::HORIZONTAL_LINE:
            return "HORIZONTAL_LINE";
        case PatternType::VERTICAL_LINE:
            return "VERTICAL_LINE";
        case PatternType::DIAGONAL_LINE:
            return "DIAGONAL_LINE";
        case PatternType::ANY_LINE:
            return "ANY_LINE";
        case PatternType::TWO_LINES:
            return "TWO_LINES";
        case PatternType::FULL_HOUSE:
            return "FULL_HOUSE";
        case PatternType::FOUR_CORNERS:
            return "FOUR_CORNERS";
        case PatternType::CENTER_CROSS:
            return "CENTER_CROSS";
        case PatternType::X_PATTERN:
            return "X_PATTERN";
        case PatternType::OUTER_FRAME:
            return "OUTER_FRAME";
        case PatternType::CUSTOM_PATTERN:
            return "CUSTOM_PATTERN";
        default:
            return "UNKNOWN_PATTERN";
    }
}
