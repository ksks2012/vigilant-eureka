# Enhanced Bingo Game

A comprehensive C++ Bingo game built with SDL2 and a custom UI framework, featuring RPG-like mechanics, multi-floor progression, resource management, and extensive configuration systems.

## 🎮 Game Overview

Enhanced Bingo combines traditional Bingo gameplay with RPG-inspired progression mechanics, including multi-floor challenges, coin economy, shield system, and strategic enhancer management. Players advance through floors and stages while managing resources and completing various victory conditions.

## ✨ Features

### Core Gameplay
- **5×5 Bingo Board**: Traditional bingo grid with FREE center cell
- **Number Drawing System**: Interactive button to draw random numbers (1-75) with coin cost
- **Cell Matching**: Visual feedback when drawn numbers match board cells
- **Victory Conditions**: Multiple win conditions including lines, patterns, and score targets
- **Turn-based Mechanics**: Strategic turn management with limited actions

### Multi-Floor Progression System
- **Floor Structure**: 3-floor progression with multiple stages per floor
- **Stage Types**: Normal, Elite, Boss, and Final Boss encounters
- **Board Persistence**: Board state can carry over between stages (configurable)
- **Number Pool Persistence**: Previously drawn numbers maintained across stages
- **Victory Patterns**: Stage-specific completion requirements and alternative conditions

### Resource Management
- **Coin System**: Earn and spend coins for number draws (cost: 5 coins per draw)
- **Shield System**: Protective barrier that absorbs damage
- **Redraw Charges**: Limited ability to redraw the current number
- **Turn Limits**: Each stage has specific turn restrictions

### Visual Interface
- **SDL2 Graphics**: Hardware-accelerated rendering with custom UI framework
- **Interactive Board**: Clickable cells with visual feedback and highlighting
- **Real-time Updates**: Dynamic score, coin, shield, and game status displays
- **Color-coded States**: 
  - Gray: Normal cells
  - Blue: Selected cells (with highlight)
  - Orange: Matched cells
  - Purple: Matched + Selected cells
- **Multi-panel Layout**: Organized information display and game controls

### Enhancement System
- **Score Enhancers**: Collectible power-ups that modify scoring mechanics
  - **Gold Coin**: Adds bonus points to matches
  - **Lucky Star**: Provides additional score multipliers
  - **Dynamic Collection**: Enhancers gained through stage rewards
- **Enhancer Management**: Add, remove, and view active enhancers
- **Stacking Effects**: Multiple enhancers can work simultaneously

### Configuration System
- **JSON-based Configuration**: Centralized game settings and balance
- **Floor Configuration**: Customizable floor layouts, stages, and victory conditions
- **Game Balance**: Adjustable coin costs, turn limits, and score requirements
- **Pattern Definitions**: Configurable victory patterns and descriptions

### Multiple Game Modes
- **BingoSDL**: Full graphical interface with SDL2
- **BingoConsole**: Text-based interface for console play
- **BingoDemo**: Demonstration version with preset scenarios
- **BingoSimulator**: Automated simulation for testing and analysis

## 🏗️ Architecture

The game follows a clean, modular architecture with separated concerns:

### Core Game Systems
- **`BingoGame`**: Central game logic, state management, and coordination
- **`BingoBoard`**: 5×5 grid management and cell operations
- **`BingoCell`**: Individual cell properties and state tracking
- **`NumberDrawer`**: Random number generation and draw history
- **`FloorManager`**: Multi-floor progression and stage management

### Resource Management
- **`EnhancerManager`**: Power-up collection and effect application
- **`ScoreEnhancer`**: Base class for enhancement items with specialized implementations
- **`ScoreSystem`**: Point calculation and bonus application

### Configuration Systems
- **`GameConfig`**: JSON-based configuration management with singleton pattern
- **`GameSaveManager`**: Save/load functionality for game state persistence
- **Floor Configuration**: JSON-driven floor, stage, and victory condition definitions

### UI Framework (SDL Version)
- **`BingoUI`**: Complete user interface management and rendering
- **`UIFramework`**: Custom UI component library
- **`SDLManager`**: SDL2 system management and window operations

### Multiple Interfaces
- **Console Interface**: Text-based gameplay for terminal environments
- **SDL Interface**: Full graphical interface with interactive elements
- **Simulation Interface**: Automated testing and analysis tools

## 🛠️ Technical Details

### Requirements
- **C++17**: Modern C++ features and standards
- **SDL2**: Graphics rendering and window management (for graphical versions)
- **SDL_TTF**: Text rendering and font support
- **CMake**: Build system and dependency management
- **nlohmann/json**: JSON parsing for configuration files

### Build System
```bash
# Build all versions
mkdir build && cd build
cmake ..
make

# Alternative: Build specific versions
make BingoSDL      # Full graphical version
make BingoConsole  # Console version
make BingoDemo     # Demo version
make BingoSimulator # Simulation version
```

### Running the Game
```bash
# Graphical version (requires SDL2)
./build/BingoSDL

# Console version (no graphics required)
./build/BingoConsole

# Demo version
./build/BingoDemo

# Simulator for testing
./build/BingoSimulator
```

### Supported Platforms
- Linux (primary development and testing environment)
- Cross-platform compatibility through SDL2 and standard C++
- Console versions work on any system with C++17 compiler

## 🎯 Game Progression

### Floor System
- **3 Floors Total**: Progressive difficulty with unique challenges
- **3 Stages per Floor**: Normal → Elite → Boss progression
- **Victory Conditions**: Varied objectives including:
  - Score requirements
  - Line completion patterns
  - Special pattern matching
  - Turn-based challenges

### Stage Types
- **Normal Stages**: Standard gameplay with basic objectives
- **Elite Stages**: Enhanced difficulty with better rewards
- **Boss Stages**: Special mechanics and ultimate challenges
- **Final Boss**: Ultimate challenge with enhanced everything

### Resource Economy
- **Starting Resources**: 100 coins, configurable turns
- **Coin Management**: 5 coins per number draw, earn through progression
- **Shield System**: Protective barrier against damage
- **Redraw System**: Limited charges for strategic number redraws

### Enhanced Features
- **Interactive Tooltips**: Hover information for UI elements
- **Keyboard Shortcuts**: 
  - `Ctrl+Q`: Quit game
  - `R`: Restart (when game over)
  - `F1`: Show help
  - `F2`: Display game statistics
- **Mouse Controls**: Click-to-select cells and buttons

## 📊 Scoring & Rewards System

### Scoring Mechanics
- **Base Points**: Configurable points per matched cell
- **Enhancer Bonuses**: Additional points from active power-ups
- **Multiplier Effects**: Stacking bonuses from multiple enhancers
- **Pattern Bonuses**: Special rewards for completing specific patterns

### Stage Rewards
- **Score Bonuses**: Additional points for stage completion
- **Coin Rewards**: Resource bonuses for successful progression
- **Enhancer Collection**: New power-ups as stage rewards
- **Special Items**: Unique rewards for challenging stages

### Save System
- **Game State Persistence**: Complete save/load functionality
- **Quick Save/Load**: Rapid state management
- **Progress Tracking**: Floor and stage progression saved

## 🎨 Visual Design

### Color Scheme
- **Background**: Dark theme (32, 32, 32)
- **UI Elements**: Contrasting grays and highlights
- **Cell States**: Intuitive color coding for game states
- **Text**: High contrast white text for readability

### Layout
- **Responsive Design**: Adapts to 1024×768 window size
- **Panel Organization**: Logical grouping of related controls
- **Visual Hierarchy**: Clear distinction between primary and secondary elements

## 🚀 Performance

- **60 FPS Target**: Smooth gameplay with frame rate limiting
- **Efficient Rendering**: Only updates changed elements
- **Memory Management**: Smart pointers and RAII principles
- **Event-driven Updates**: Minimal CPU usage during idle states

## � Configuration Files

### Game Configuration (`config/game_config.json`)
- Display settings (window size, FPS, colors)
- Gameplay balance (coins, turns, scoring)
- BINGO number ranges per column
- Enhancer settings and bonuses

### Floor Configuration (`config/floors_config.json`)
- Floor and stage definitions
- Victory conditions and patterns
- Boss effects and special mechanics
- Reward structures

### Simulation Configuration (`config/simulation_config.json`)
- Testing parameters and scenarios
- Automated gameplay configurations

## 📈 Future Enhancements

- Sound effects and background music integration
- Animated transitions and visual effects
- Enhanced UI themes and customization
- Additional victory patterns and mechanics
- Multiplayer support and networking
- Achievement system and statistics tracking
- Advanced AI opponents and challenges

## 🧪 Testing & Development

### Testing Framework
- **Catch2 Integration**: Unit testing framework for core functionality
- **BingoSimulator**: Automated gameplay testing and balance analysis
- **Multiple Build Configurations**: Separate console/SDL/demo versions
- **Validation Systems**: Configuration file validation and error handling

### Development Tools
- **CMake Build System**: Cross-platform build configuration
- **JSON Configuration**: Easy tweaking of game balance and content
- **Modular Architecture**: Clear separation of concerns for maintainability
- **Smart Memory Management**: RAII principles and smart pointers

## 🏆 Code Quality

- **Clean Architecture**: Separated concerns with well-defined interfaces
- **Modern C++**: C++17 features, smart pointers, and best practices
- **Comprehensive Configuration**: JSON-driven game content and balance
- **Extensible Design**: Easy addition of new floors, stages, and mechanics
- **Multi-Interface Support**: Console, graphical, and simulation versions
- **Robust Error Handling**: Configuration validation and graceful fallbacks

---