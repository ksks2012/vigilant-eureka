#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <memory>

#include "Game/BingoGame.h"
#include "Systems/SDLManager.h"
#include "Interface/ui/UIManager.h"
#include "Interface/ui/SimpleContainer.h"
#include "Interface/ui/UILayoutContainer.h"
#include "Interface/ui/UIButton.h"
#include "Interface/ui/UILabel.h"

constexpr int WINDOW_WIDTH = 1024;
constexpr int WINDOW_HEIGHT = 768;
constexpr int TARGET_FPS = 60;
constexpr int FRAME_DELAY = 1000 / TARGET_FPS;

class BingoApplication {
private:
    std::unique_ptr<SDLManager> sdlManager_;
    std::unique_ptr<UIManager> uiManager_;
    std::shared_ptr<BingoGame> game_;
    bool running_;
    
    Uint32 frameStart_;
    int frameTime_;
    
    // UI Components
    std::shared_ptr<UILayoutContainer> mainContainer_;
    std::shared_ptr<UILayoutContainer> leftPanel_;      // Controls panel
    std::shared_ptr<UILayoutContainer> rightPanel_;     // Bingo board panel
    std::shared_ptr<UILayoutContainer> boardContainer_; // Grid layout container
    std::shared_ptr<UILabel> titleLabel_;
    std::shared_ptr<UILabel> scoreLabel_;
    std::shared_ptr<UILabel> statusLabel_;
    std::shared_ptr<UIButton> drawButton_;
    std::shared_ptr<UIButton> redrawButton_;
    std::shared_ptr<UIButton> enhancersButton_;
    std::shared_ptr<UIButton> quitButton_;
    
    // Board cells (5x5 grid) - using labels for better display
    std::array<std::array<std::shared_ptr<UILabel>, 5>, 5> boardLabels_;

public:
    BingoApplication() 
        : running_(false), frameStart_(0), frameTime_(0) {
    }
    
    ~BingoApplication() {
        cleanup();
    }
    
    bool initialize() {
        // Initialize SDLManager
        sdlManager_ = std::make_unique<SDLManager>();
        if (!sdlManager_->initialize()) {
            std::cerr << "Failed to initialize SDLManager!" << std::endl;
            return false;
        }
        
        // Initialize UI Manager
        uiManager_ = std::make_unique<UIManager>();
        
        // Initialize game logic
        game_ = std::make_shared<BingoGame>();
        game_->initialize();
        game_->startNewGame();
        
        // Create UI components
        createUI();
        
        running_ = true;
        
        std::cout << "=== BINGO GAME UI STARTED ===\n";
        std::cout << "Enhanced Bingo with UI Framework\n\n";
        
        return true;
    }
    
    void run() {
        while (running_) {
            frameStart_ = SDL_GetTicks();
            
            handleEvents();
            update();
            render();
            
            // Cap the frame rate
            frameTime_ = SDL_GetTicks() - frameStart_;
            if (FRAME_DELAY > frameTime_) {
                SDL_Delay(FRAME_DELAY - frameTime_);
            }
        }
    }
    
private:
    void handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running_ = false;
            } else if (event.type == SDL_KEYDOWN) {
                handleKeyboard(event.key);
            }
            
            // Pass events to UI Manager
            if (uiManager_) {
                uiManager_->handleEvent(event);
            }
        }
    }
    
    void handleKeyboard(const SDL_KeyboardEvent& key) {
        switch (key.keysym.sym) {
            case SDLK_q:
                if (key.keysym.mod & KMOD_CTRL) {
                    running_ = false;
                }
                break;
                
            case SDLK_r:
                if (game_ && (game_->isGameOver() || game_->isVictory())) {
                    std::cout << "Restarting game...\n";
                    game_->startNewGame();
                    updateUI();
                }
                break;
                
            case SDLK_F1:
                showHelp();
                break;
                
            case SDLK_F2:
                if (game_) {
                    game_->printStats();
                }
                break;
        }
    }
    
    void update() {
        float deltaTime = frameTime_ / 1000.0f; // Convert to seconds
        
        if (game_) {
            game_->update(deltaTime);
            // Update UI if game state changed
            updateUI();
        }
    }
    
    void render() {
        // Clear screen with dark background
        SDL_SetRenderDrawColor(sdlManager_->getRenderer(), 32, 32, 32, 255);
        SDL_RenderClear(sdlManager_->getRenderer());
        
        // Layout and render UI components
        if (uiManager_) {
            uiManager_->layoutAll();
            uiManager_->renderAll();
        }
        
        // Present to screen
        SDL_RenderPresent(sdlManager_->getRenderer());
    }
    
    void showHelp() {
        std::cout << "\n=== BINGO GAME HELP ===\n";
        std::cout << "Objective: Complete lines on your bingo board to score points!\n\n";
        std::cout << "Game Mechanics:\n";
        std::cout << "- Draw numbers to match cells on your board\n";
        std::cout << "- Complete rows, columns, or diagonals for bonus multipliers\n";
        std::cout << "- Place items on your board for special effects\n";
        std::cout << "- Survive through multiple rooms and floors\n\n";
        std::cout << "Scoring:\n";
        std::cout << "- Each matched cell: 10 points\n";
        std::cout << "- Row/Column: x2 multiplier + 50 bonus\n";
        std::cout << "- Diagonal: x3 multiplier + 100 bonus\n";
        std::cout << "- Four corners: x4 multiplier + 200 bonus\n";
        std::cout << "- Full bingo: x10 multiplier + 1000 bonus\n\n";
        std::cout << "Controls:\n";
        std::cout << "  SPACE - Draw Number\n";
        std::cout << "  I - View Inventory\n";
        std::cout << "  R - Use Redraw (if available)\n";
        std::cout << "  ESC - Pause/Resume\n";
        std::cout << "  F1 - Show this help\n";
        std::cout << "  F2 - Show stats\n";
        std::cout << "  Ctrl+Q - Quit\n";
        std::cout << "======================\n\n";
    }
    
    void createUI() {
        // Create main horizontal layout container (left panel + right panel)
        mainContainer_ = std::make_shared<UILayoutContainer>(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, *sdlManager_);
        mainContainer_->setHorizontalLayout();
        
        // Create left panel for controls and info
        leftPanel_ = std::make_shared<UILayoutContainer>(0, 0, 250, WINDOW_HEIGHT, *sdlManager_);
        leftPanel_->setVerticalLayout();
        
        // Create title label
        titleLabel_ = std::make_shared<UILabel>(0, 0, 240, 40, *sdlManager_, "Bingo Game - Enhanced");
        titleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
        leftPanel_->addChild(titleLabel_);
        
        // Create score and status labels
        scoreLabel_ = std::make_shared<UILabel>(0, 0, 240, 30, *sdlManager_, "Score: 0");
        leftPanel_->addChild(scoreLabel_);
        
        statusLabel_ = std::make_shared<UILabel>(0, 0, 240, 50, *sdlManager_, "Ready to play!");
        leftPanel_->addChild(statusLabel_);
        
        // Create control buttons
        drawButton_ = std::make_shared<UIButton>(
            "Draw Number", 0, 0, 220, 40, *sdlManager_,
            [this]() { onDrawNumber(); }
        );
        leftPanel_->addChild(drawButton_);
        
        redrawButton_ = std::make_shared<UIButton>(
            "Use Redraw", 0, 0, 220, 40, *sdlManager_,
            [this]() { onUseRedraw(); }
        );
        leftPanel_->addChild(redrawButton_);
        
        enhancersButton_ = std::make_shared<UIButton>(
            "View Enhancers", 0, 0, 220, 40, *sdlManager_,
            [this]() { onViewEnhancers(); }
        );
        leftPanel_->addChild(enhancersButton_);
        
        quitButton_ = std::make_shared<UIButton>(
            "Quit Game", 0, 0, 220, 40, *sdlManager_,
            [this]() { running_ = false; }
        );
        leftPanel_->addChild(quitButton_);
        
        // Create right panel for bingo board
        rightPanel_ = std::make_shared<UILayoutContainer>(250, 0, WINDOW_WIDTH - 250, WINDOW_HEIGHT, *sdlManager_);
        rightPanel_->setGridLayout(5, 5);  // 5x5 grid for bingo board
        
        // Create 5x5 board labels with grid layout
        std::cout << "Creating 5x5 bingo board with grid layout...\n";
        for (int row = 0; row < 5; ++row) {
            for (int col = 0; col < 5; ++col) {
                std::cout << "Creating label at (" << row << "," << col << ")\n";
                
                boardLabels_[row][col] = std::make_shared<UILabel>(
                    0, 0, 80, 80, *sdlManager_, std::to_string(row * 5 + col + 1)
                );
                
                boardLabels_[row][col]->setTextAlignment(UILabel::TextAlignment::CENTER);
                
                // Note: UILabel doesn't have setColors method
                // Colors will be handled by the framework
                
                rightPanel_->addChild(boardLabels_[row][col]);
            }
        }
        
        // Add left and right panels to main container
        mainContainer_->addChild(leftPanel_);
        mainContainer_->addChild(rightPanel_);
        
        // Apply layout to organize components properly
        mainContainer_->layout();
        leftPanel_->layout();
        rightPanel_->layout();
        
        // DO NOT call layout() - we want absolute positioning
        
        // Add main container to UI manager
        uiManager_->addComponent(mainContainer_);
        
        // Update UI with current game state
        updateUI();
    }
    
    void updateUI() {
        if (!game_) return;
        
        // Update score label
        scoreLabel_->setText("Score: " + std::to_string(game_->getCurrentScore()));
        
        // Update status label
        std::string status = "Turns: " + std::to_string(game_->getTurnsRemaining()) + 
                           " | Floor: " + std::to_string(game_->getCurrentFloor()) +
                           " | Health: " + std::to_string(game_->getPlayerHealth());
        statusLabel_->setText(status);
        
        // Update board labels
        auto board = game_->getPlayerBoard();
        for (int row = 0; row < 5; ++row) {
            for (int col = 0; col < 5; ++col) {
                const auto& cell = board->getCell(row, col);
                std::string cellText;
                
                if (cell.getType() == CellType::FREE) {
                    cellText = "FREE";
                } else {
                    cellText = std::to_string(cell.getNumber());
                }
                
                // Add prefix to show matched state since we can't change colors easily
                if (cell.isMatched()) {
                    cellText = "[X] " + cellText;
                } else {
                    cellText = "[ ] " + cellText;
                }
                
                boardLabels_[row][col]->setText(cellText);
            }
        }
        
        // Update button states
        drawButton_->setEnabled(game_->getTurnsRemaining() > 0 && 
                               game_->getGameState() == GameState::PLAYING);
        redrawButton_->setEnabled(game_->getRedrawCharges() > 0);
    }
    
    // Event handlers
    void onDrawNumber() {
        if (game_->drawNumber()) {
            updateUI();
        }
    }
    
    void onUseRedraw() {
        if (game_->useRedraw()) {
            updateUI();
        }
    }
    
    void onViewEnhancers() {
        // Print enhancers to console for now
        std::cout << "\n=== ENHANCER SHOP ===\n";
        game_->getEnhancerManager()->printEnhancers();
        
        // Add a random enhancer if space available
        if (game_->getEnhancerManager()->canAddEnhancer()) {
            auto shopEnhancers = game_->getEnhancerManager()->generateShopEnhancers(1);
            if (!shopEnhancers.empty()) {
                game_->addEnhancer(shopEnhancers[0]);
                std::cout << "Added random enhancer: " << shopEnhancers[0]->getName() << "\n";
                updateUI();
            }
        } else {
            std::cout << "Maximum enhancers reached (5/5)\n";
        }
    }
    
    void onBoardCellClick(int row, int col) {
        auto board = game_->getPlayerBoard();
        const auto& cell = board->getCell(row, col);
        
        std::cout << "\n=== CELL (" << (row + 1) << "," << (col + 1) << ") ===\n";
        std::cout << "Number: " << cell.getNumber() << "\n";
        std::cout << "Matched: " << (cell.isMatched() ? "Yes" : "No") << "\n";
        std::cout << "Type: " << (cell.getType() == CellType::FREE ? "FREE" : "NUMBER") << "\n";
        std::cout << "=================\n";
    }
    
    void cleanup() {
        // Clean up UI components
        mainContainer_.reset();
        leftPanel_.reset();
        rightPanel_.reset();
        boardContainer_.reset();
        titleLabel_.reset();
        scoreLabel_.reset();
        statusLabel_.reset();
        drawButton_.reset();
        redrawButton_.reset();
        enhancersButton_.reset();
        quitButton_.reset();
        
        // Clean up board labels
        for (auto& row : boardLabels_) {
            for (auto& label : row) {
                label.reset();
            }
        }
        
        // Clean up managers
        uiManager_.reset();
        game_.reset();
        sdlManager_.reset();
    }
};

int main(int argc, char* argv[]) {
    BingoApplication app;
    
    if (!app.initialize()) {
        std::cerr << "Failed to initialize application!" << std::endl;
        return -1;
    }
    
    app.run();
    
    return 0;
}
