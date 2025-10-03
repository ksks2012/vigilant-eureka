# Bingo Pattern Simulator - User Guide

## Overview

The Bingo Pattern Simulator is a powerful statistical analysis tool designed to analyze various aspects of the Enhanced Bingo game. It provides comprehensive simulation capabilities for:

- Pattern completion probabilities
- Expected value calculations  
- Enhancer effect analysis
- Performance optimization studies
- Statistical modeling and forecasting

## Quick Start

### Basic Simulation
```bash
# Run 10,000 simulations with default settings
./BingoSimulator

# Run 50,000 simulations with 15 turn limit
./BingoSimulator -n 50000 -t 15
```

### Pattern Analysis
```bash
# Analyze specific patterns
./BingoSimulator -p horizontal,vertical,diagonal -n 10000

# Compare all patterns
./BingoSimulator --compare-patterns -n 20000
```

### Enhancer Analysis
```bash
# Test specific enhancer combinations
./BingoSimulator -e GoldCoin,LuckyStar -n 10000

# Compare all enhancer combinations
./BingoSimulator --compare-enhancers -n 15000
```

### Performance Testing
```bash
# Run performance benchmark
./BingoSimulator --benchmark

# Run with performance profiling
./BingoSimulator --benchmark -n 5000
```

## Command Line Options

### Basic Parameters
- `-n, --simulations <num>`: Number of simulations (default: 10000)
- `-t, --turns <num>`: Turn limit per game (default: 10)
- `-d, --draws <num>`: Maximum draws per simulation (default: 75)

### Configuration
- `-c, --config <file>`: Load settings from JSON configuration file
- `-o, --output <file>`: Save detailed results to JSON file
- `-v, --verbose`: Enable detailed logging and progress information

### Analysis Options
- `-p, --patterns <types>`: Analyze specific patterns (comma-separated)
- `-e, --enhancers <types>`: Simulate with enhancers (comma-separated)
- `--compare-patterns`: Run comprehensive pattern comparison
- `--compare-enhancers`: Run comprehensive enhancer comparison

### Performance Options
- `-b, --benchmark`: Run performance benchmark
- `--profile`: Enable detailed performance profiling

## Pattern Types

### Standard Patterns
- `horizontal`: Any horizontal line (5 cells)
- `vertical`: Any vertical line (5 cells)
- `diagonal`: Any diagonal line (5 cells)
- `any_line`: Any single line completion
- `two_lines`: Any two line completions

### Special Patterns
- `full_house`: All 25 cells matched
- `four_corners`: Corner cells (4 cells)
- `center_cross`: Plus shape around center (5 cells)
- `x_pattern`: Diagonal cross pattern (9 cells)

### Custom Patterns
Custom patterns can be defined in the configuration file with specific cell coordinates.

## Enhancer Types

### Available Enhancers
- `GoldCoin`: Bonus points per matched cell
- `LuckyStar`: Score multiplier effects
- `MultiplierMirror`: Line completion bonuses
- `LineGem`: Special line-based effects
- `ScoreBomb`: Explosive scoring effects

### Enhancer Combinations
The simulator supports testing multiple enhancers simultaneously:
- Single enhancer effects
- Dual enhancer synergies
- Triple+ enhancer combinations
- Optimization analysis

## Configuration Files

### Basic Configuration Structure
```json
{
  "simulation_settings": {
    "numSimulations": 50000,
    "turnsLimit": 10,
    "maxDraws": 75
  },
  "patterns_to_analyze": [
    "HORIZONTAL_LINE",
    "VERTICAL_LINE",
    "DIAGONAL_LINE"
  ],
  "enhancer_simulation": {
    "enabled": true,
    "enhancer_types": ["GoldCoin", "LuckyStar"]
  }
}
```

### Advanced Configuration
See `config/simulation_config.json` for complete configuration options including:
- Custom pattern definitions
- Performance optimization settings
- Statistical analysis parameters
- Output formatting options

## Output Analysis

### Simulation Results
- **Win Rate**: Percentage of successful games
- **Average Score**: Mean final score across all simulations
- **Average Turns Used**: Mean number of turns consumed
- **Performance Metrics**: Simulations per second, execution time

### Pattern Analysis
- **Completion Probability**: Chance of completing the pattern
- **Average Draws to Complete**: Expected number of draws needed
- **Expected Value**: Probability × Average Score
- **Efficiency**: Expected Value per draw

### Statistical Data
- **Standard Deviation**: Score variability measurements
- **Distribution Analysis**: Score and completion time histograms
- **Confidence Intervals**: Statistical significance testing

## Performance Optimization

### Simulation Scale Guidelines
- **1,000 simulations**: Quick testing and debugging
- **10,000 simulations**: Standard analysis with good accuracy
- **50,000 simulations**: High-accuracy research studies
- **100,000+ simulations**: Publication-quality statistical analysis

### Performance Benchmarks
Based on typical hardware performance:
- **Excellent (>10,000 sims/sec)**: Large-scale analysis suitable
- **Good (5,000-10,000 sims/sec)**: Regular analysis suitable
- **Moderate (1,000-5,000 sims/sec)**: Small-scale studies
- **Slow (<1,000 sims/sec)**: Optimization recommended

### Memory Usage
- Each simulation uses minimal memory (~1KB)
- Large-scale studies (100,000+ sims) may require 100MB+ RAM
- Intermediate results can be saved to disk for very large studies

## Use Cases

### Game Balance Analysis
```bash
# Analyze pattern difficulty balance
./BingoSimulator --compare-patterns -n 50000 -o pattern_balance.json

# Test enhancer power levels
./BingoSimulator --compare-enhancers -n 30000 -o enhancer_balance.json
```

### Strategy Optimization
```bash
# Find optimal turn limits
./BingoSimulator -t 8 -n 20000 > results_8turns.txt
./BingoSimulator -t 10 -n 20000 > results_10turns.txt
./BingoSimulator -t 12 -n 20000 > results_12turns.txt

# Compare enhancer strategies
./BingoSimulator -e GoldCoin -n 15000 > goldcoin_only.txt
./BingoSimulator -e GoldCoin,LuckyStar -n 15000 > combo_strategy.txt
```

### Research and Development
```bash
# Performance baseline establishment
./BingoSimulator --benchmark > performance_baseline.txt

# Comprehensive game analysis
./BingoSimulator -c research_config.json --verbose -o complete_analysis.json
```

## Advanced Features

### Batch Processing
For large-scale studies, create shell scripts to run multiple configurations:
```bash
#!/bin/bash
for turns in 8 10 12 15; do
    ./BingoSimulator -t $turns -n 50000 -o results_${turns}turns.json
done
```

### Data Export
Results can be exported in multiple formats:
- JSON: Complete structured data
- CSV: Spreadsheet-compatible format
- Text: Human-readable summaries

### Integration with Main Game
The simulator uses the same core game logic as the main Bingo game, ensuring:
- Identical probability calculations
- Consistent enhancer effects
- Accurate game state modeling
- Reliable predictive analysis

## Troubleshooting

### Common Issues
1. **Low Performance**: Reduce simulation count or enable optimization flags
2. **Memory Issues**: Use smaller batch sizes or enable disk-based intermediate storage
3. **Configuration Errors**: Validate JSON syntax and parameter ranges

### Error Messages
- "Invalid number of simulations": Check that -n parameter is positive and reasonable
- "Failed to load configuration": Verify JSON file exists and has valid syntax
- "Unknown pattern type": Check pattern names match supported types exactly

### Performance Tuning
- Use `-b` flag to benchmark your system
- Consider parallel execution for very large studies
- Monitor memory usage for 100,000+ simulation runs

## Technical Architecture

The simulator is built on the same core components as the main game:
- **BingoBoard**: Game board logic and state management
- **NumberDrawer**: Random number generation and drawing mechanics
- **EnhancerManager**: Power-up effects and calculations
- **BingoGame**: Core game logic and rule enforcement

This ensures that simulation results accurately reflect real game behavior and can be used for reliable game balance and strategy analysis.
