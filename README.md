# Enhanced Bingo Game

A feature-rich C++ Bingo game built with SDL2 and a custom UI framework, featuring RPG-like mechanics, scoring systems, and visual enhancements.

## 🎮 Game Overview

Enhanced Bingo combines traditional Bingo gameplay with RPG elements, including battles, enhancers, health management, and progressive difficulty levels. Players navigate through different room types while managing resources and scoring points through strategic cell matching.

## ✨ Features

### Core Gameplay
- **5×5 Bingo Board**: Traditional bingo grid with FREE center cell
- **Number Drawing System**: Interactive button to draw random numbers (1-75)
- **Cell Matching**: Visual feedback when drawn numbers match board cells
- **Line Completion**: Win conditions based on completing lines, columns, or diagonals
- **Turn-based Mechanics**: Limited turns per game session

### Visual Interface
- **SDL2 Graphics**: Hardware-accelerated rendering with custom UI framework
- **Interactive Board**: Clickable cells with visual feedback and highlighting
- **Real-time Updates**: Dynamic score display, health bars, and game status
- **Color-coded States**: 
  - Gray: Normal cells
  - Blue: Selected cells (with highlight)
  - Orange: Matched cells
  - Purple: Matched + Selected cells
- **Information Panels**: Detailed cell information and game statistics

### RPG Elements
- **Health System**: Player health (100/100) with damage mechanics
- **Room Types**: Multiple battle scenarios (Normal, Elite, Boss, etc.)
- **Score System**: Points awarded for successful matches
- **Turn Management**: Strategic resource management with limited actions

### Enhancement System
- **Score Enhancers**: Power-ups that modify scoring mechanics
  - **Gold Coin**: Adds bonus points to matches
  - **Lucky Star**: Provides additional score multipliers
- **Redraw Mechanics**: Limited ability to redraw numbers
- **Progressive Difficulty**: Increasing challenge through game progression

### User Interface Components
- **Left Panel**: Game controls (Draw Number, Use Redraw, View Enhancers, Quit)
- **Center Panel**: Interactive 5×5 Bingo board
- **Right Panel**: Game statistics (Health, Score, Turns, Floor)
- **Information Display**: Selected cell details and match status
- **History Panel**: Recently drawn numbers with visual indicators

## 🏗️ Architecture

The game follows a clean, modular architecture with separated concerns:

### Core Classes
- **`BingoApplication`**: Main application controller and game loop
- **`BingoGame`**: Game logic, state management, and rules engine
- **`BingoBoard`**: 5×5 grid management and cell operations
- **`BingoCell`**: Individual cell properties and state tracking
- **`NumberDrawer`**: Random number generation and draw history

### UI Components
- **`BingoUI`**: Complete user interface management and rendering
- **`BingoEventHandler`**: Event processing and user interaction handling
- **`SDLManager`**: SDL2 system management and window operations

### Support Systems
- **`ScoreSystem`**: Point calculation and bonus application
- **`EnhancerManager`**: Power-up management and effects
- **`ScoreEnhancer`**: Base class for enhancement items

## 🛠️ Technical Details

### Requirements
- **C++17**: Modern C++ features and standards
- **SDL2**: Graphics rendering and window management
- **SDL_TTF**: Text rendering and font support
- **CMake**: Build system and dependency management

### Build System
```bash
# Build the project
cd build_sdl
make

# Run the game
./BingoSDL
```

### Supported Platforms
- Linux (tested on Ubuntu/Virtual environments)
- Cross-platform compatibility through SDL2

## 🎯 Game Modes

### Normal Battle
- Standard bingo gameplay with basic scoring
- Health: 100/100
- Turns: 10 per session
- Victory condition: Complete a line or reach target score

### Enhanced Features
- **Interactive Tooltips**: Hover information for UI elements
- **Keyboard Shortcuts**: 
  - `Ctrl+Q`: Quit game
  - `R`: Restart (when game over)
  - `F1`: Show help
  - `F2`: Display game statistics
- **Mouse Controls**: Click-to-select cells and buttons

## 📊 Scoring System

- **Base Points**: Standard points for matched cells
- **Enhancer Bonuses**: Additional points from active power-ups
- **Multiplier Effects**: Stacking bonuses from multiple enhancers
- **Progressive Scoring**: Increasing rewards for consecutive matches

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

## 📈 Future Enhancements

- Additional room types and battle scenarios
- Save/Load game state functionality
- Sound effects and background music
- Animated transitions and visual effects
- Multiplayer support
- Achievement system
- Customizable board themes

## 🏆 Code Quality

- **Clean Architecture**: Separated UI, game logic, and event handling
- **Modern C++**: Uses C++17 features and best practices
- **Maintainable Code**: Clear class responsibilities and interfaces
- **Extensible Design**: Easy to add new features and game modes

---