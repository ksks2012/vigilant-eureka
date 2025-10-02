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
    std::shared_ptr<UILayoutContainer> rightPanel_;     // Game area panel
    std::shared_ptr<UILayoutContainer> boardPanel_;     // Bingo board container
    std::shared_ptr<UILayoutContainer> enhancerPanel_;  // Enhancer display area
    std::shared_ptr<UILabel> titleLabel_;
    std::shared_ptr<UILabel> scoreLabel_;
    std::shared_ptr<UILabel> statusLabel_;
    std::shared_ptr<UILabel> cellInfoLabel_;           // Cell information display
    std::shared_ptr<UILabel> drawnNumberLabel_;        // Last drawn number display
    std::shared_ptr<UIButton> drawButton_;
    std::shared_ptr<UIButton> redrawButton_;
    std::shared_ptr<UIButton> enhancersButton_;
    std::shared_ptr<UIButton> quitButton_;
    
    // Board cells (5x5 grid) - using buttons for interaction
    std::array<std::array<std::shared_ptr<UIButton>, 5>, 5> boardButtons_;
    
    // Column and row headers
    std::array<std::shared_ptr<UILabel>, 5> columnHeaders_;  // B-I-N-G-O
    std::array<std::shared_ptr<UILabel>, 5> rowHeaders_;     // L-U-C-K-Y
    
    // Selected cell tracking
    int selectedRow_;
    int selectedCol_;
    
    // Draw history display
    std::shared_ptr<UILayoutContainer> historyPanel_;
    std::shared_ptr<UILayoutContainer> historyContainer_;
    std::shared_ptr<UILabel> historyTitleLabel_;
    std::vector<std::shared_ptr<UILabel>> historyLabels_;
    
    // Enhancer display
    std::shared_ptr<UILayoutContainer> enhancerContainer_;
    std::vector<std::shared_ptr<UIButton>> enhancerButtons_;
    
    // Mouse tracking for tooltips
    int mouseX_, mouseY_;
    bool showingTooltip_;
    std::string tooltipText_;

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
            } else if (event.type == SDL_MOUSEMOTION) {
                mouseX_ = event.motion.x;
                mouseY_ = event.motion.y;
                updateTooltip();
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
            // Only update UI when needed, not every frame for better performance
            // UI updates are triggered by specific actions like drawing numbers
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
        
        // Render tooltip if showing
        if (showingTooltip_ && !tooltipText_.empty()) {
            renderTooltip();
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
        selectedRow_ = -1;
        selectedCol_ = -1;
        mouseX_ = 0;
        mouseY_ = 0;
        showingTooltip_ = false;
        
        // Create main horizontal layout container (left panel + center panel + right panel)
        mainContainer_ = std::make_shared<UILayoutContainer>(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, *sdlManager_);
        mainContainer_->setHorizontalLayout();
        
        // Create left panel for controls and info (width: 280px)
        leftPanel_ = std::make_shared<UILayoutContainer>(0, 0, 280, WINDOW_HEIGHT, *sdlManager_);
        leftPanel_->setVerticalLayout();
        
        // Create title label
        titleLabel_ = std::make_shared<UILabel>(0, 0, 270, 40, *sdlManager_, "Enhanced Bingo Game");
        titleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
        leftPanel_->addChild(titleLabel_);
        
        // Create score and status labels
        scoreLabel_ = std::make_shared<UILabel>(0, 0, 270, 30, *sdlManager_, "Score: 0");
        leftPanel_->addChild(scoreLabel_);
        
        statusLabel_ = std::make_shared<UILabel>(0, 0, 270, 50, *sdlManager_, "Ready to play!");
        leftPanel_->addChild(statusLabel_);
        
        // Create drawn number display
        drawnNumberLabel_ = std::make_shared<UILabel>(0, 0, 270, 50, *sdlManager_, "Last Number: --");
        drawnNumberLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
        leftPanel_->addChild(drawnNumberLabel_);
        
        // Create control buttons
        drawButton_ = std::make_shared<UIButton>(
            "Draw Number", 0, 0, 250, 40, *sdlManager_,
            [this]() { onDrawNumber(); }
        );
        leftPanel_->addChild(drawButton_);
        
        redrawButton_ = std::make_shared<UIButton>(
            "Use Redraw", 0, 0, 250, 40, *sdlManager_,
            [this]() { onUseRedraw(); }
        );
        leftPanel_->addChild(redrawButton_);
        
        enhancersButton_ = std::make_shared<UIButton>(
            "View Enhancers", 0, 0, 250, 40, *sdlManager_,
            [this]() { onViewEnhancers(); }
        );
        leftPanel_->addChild(enhancersButton_);
        
        // Create cell info display
        cellInfoLabel_ = std::make_shared<UILabel>(0, 0, 270, 120, *sdlManager_, "Select a cell to see info");
        cellInfoLabel_->setWordWrap(true);  // Enable multi-line text display
        cellInfoLabel_->setTextAlignment(UILabel::TextAlignment::LEFT);
        leftPanel_->addChild(cellInfoLabel_);
        
        quitButton_ = std::make_shared<UIButton>(
            "Quit Game", 0, 0, 250, 40, *sdlManager_,
            [this]() { running_ = false; }
        );
        leftPanel_->addChild(quitButton_);
        
        // Create center panel for game area (enhancer + board)
        rightPanel_ = std::make_shared<UILayoutContainer>(280, 0, 420, WINDOW_HEIGHT, *sdlManager_);
        rightPanel_->setVerticalLayout();
        
        // Create board panel (compact size)
        boardPanel_ = std::make_shared<UILayoutContainer>(0, 0, 420, 420, *sdlManager_);
        boardPanel_->setGridLayout(6, 6); // 6x6 grid (headers + 5x5 board)
        
        // Create column headers (B-I-N-G-O)
        std::array<std::string, 5> columnNames = {"B", "I", "N", "G", "O"};
        
        // Top-left corner (empty)
        auto cornerLabel = std::make_shared<UILabel>(0, 0, 60, 60, *sdlManager_, "");
        boardPanel_->addChild(cornerLabel);
        
        // Column headers
        for (int col = 0; col < 5; ++col) {
            columnHeaders_[col] = std::make_shared<UILabel>(0, 0, 60, 60, *sdlManager_, columnNames[col]);
            columnHeaders_[col]->setTextAlignment(UILabel::TextAlignment::CENTER);
            boardPanel_->addChild(columnHeaders_[col]);
        }
        
        // Row headers and board cells
        std::array<std::string, 5> rowNames = {"L", "U", "C", "K", "Y"};
        
        for (int row = 0; row < 5; ++row) {
            // Row header
            rowHeaders_[row] = std::make_shared<UILabel>(0, 0, 60, 60, *sdlManager_, rowNames[row]);
            rowHeaders_[row]->setTextAlignment(UILabel::TextAlignment::CENTER);
            boardPanel_->addChild(rowHeaders_[row]);
            
            // Board cells
            for (int col = 0; col < 5; ++col) {
                std::cout << "Creating button at (" << row << "," << col << ")\n";
                
                boardButtons_[row][col] = std::make_shared<UIButton>(
                    std::to_string(row * 5 + col + 1), 0, 0, 60, 60, *sdlManager_,
                    [this, row, col]() { onBoardCellClick(row, col); }
                );
                
                // Set default colors
                boardButtons_[row][col]->setColors(
                    {100, 100, 100, 255}, // Gray background
                    {255, 255, 255, 255}, // White text
                    {50, 50, 50, 255}     // Dark border
                );
                
                boardPanel_->addChild(boardButtons_[row][col]);
            }
        }
        
        // Create enhancer panel above the bingo board
        enhancerPanel_ = std::make_shared<UILayoutContainer>(0, 0, 420, 100, *sdlManager_);
        enhancerPanel_->setVerticalLayout();
        
        auto enhancerTitle = std::make_shared<UILabel>(0, 0, 400, 25, *sdlManager_, "Active Enhancers");
        enhancerTitle->setTextAlignment(UILabel::TextAlignment::CENTER);
        enhancerPanel_->addChild(enhancerTitle);
        
        // Create container for enhancer blocks (horizontal flow)
        enhancerContainer_ = std::make_shared<UILayoutContainer>(0, 0, 400, 70, *sdlManager_);
        enhancerContainer_->setHorizontalLayout();
        enhancerPanel_->addChild(enhancerContainer_);
        
        rightPanel_->addChild(enhancerPanel_);
        rightPanel_->addChild(boardPanel_);
        
        // Create history panel for drawn numbers (rightmost panel)
        historyPanel_ = std::make_shared<UILayoutContainer>(700, 0, 324, WINDOW_HEIGHT, *sdlManager_);
        historyPanel_->setVerticalLayout();
        
        historyTitleLabel_ = std::make_shared<UILabel>(0, 0, 300, 30, *sdlManager_, "Draw History");
        historyTitleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
        historyPanel_->addChild(historyTitleLabel_);
        
        // Create container for history numbers (vertical flow for better space usage)
        historyContainer_ = std::make_shared<UILayoutContainer>(0, 0, 300, WINDOW_HEIGHT - 50, *sdlManager_);
        historyContainer_->setVerticalLayout();
        historyPanel_->addChild(historyContainer_);
        
        // Add all three panels to main container
        mainContainer_->addChild(leftPanel_);
        mainContainer_->addChild(rightPanel_);
        mainContainer_->addChild(historyPanel_);
        
        // Apply layout to organize components properly
        mainContainer_->layout();
        leftPanel_->layout();
        rightPanel_->layout();
        boardPanel_->layout();
        enhancerPanel_->layout();
        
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
        
        // Update board buttons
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
                
                // Change button color based on matched state and selection
                SDL_Color backgroundColor, textColor, borderColor;
                
                if (cell.isMatched() && row == selectedRow_ && col == selectedCol_) {
                    // Matched AND selected cell - bright purple to show both states
                    backgroundColor = {200, 50, 200, 255}; // Purple background for matched+selected
                    textColor = {255, 255, 255, 255};      // White text
                    borderColor = {255, 215, 0, 255};      // Gold border to indicate matched
                } else if (cell.isMatched()) {
                    // Matched cells - bright orange/gold background with white text for high visibility
                    backgroundColor = {255, 165, 0, 255};   // Orange background (more visible than green)
                    textColor = {255, 255, 255, 255};       // White text for high contrast
                    borderColor = {255, 215, 0, 255};       // Gold border for extra visibility
                } else if (row == selectedRow_ && col == selectedCol_) {
                    // Selected cell - blue
                    backgroundColor = {50, 100, 200, 255}; // Blue background
                    textColor = {255, 255, 255, 255};      // White text
                    borderColor = {20, 60, 150, 255};      // Dark blue border
                } else {
                    // Normal cells - gray
                    backgroundColor = {100, 100, 100, 255}; // Gray background
                    textColor = {255, 255, 255, 255};       // White text
                    borderColor = {50, 50, 50, 255};        // Dark border
                }
                
                // Set text and colors for the button
                boardButtons_[row][col]->setText(cellText);
                boardButtons_[row][col]->setColors(backgroundColor, textColor, borderColor);
            }
        }
        
        // Update button states
        drawButton_->setEnabled(game_->getTurnsRemaining() > 0 && 
                               game_->getGameState() == GameState::PLAYING);
        redrawButton_->setEnabled(game_->getRedrawCharges() > 0);
        
        // Update draw history
        updateDrawHistory();
        
        // Update enhancer display
        updateEnhancerDisplay();
        
        // Force layout refresh after all UI updates
        if (boardPanel_) {
            boardPanel_->layout();
        }
        if (leftPanel_) {
            leftPanel_->layout();
        }
        if (rightPanel_) {
            rightPanel_->layout();
        }
        if (historyPanel_) {
            historyPanel_->layout();
        }
    }
    
    // Event handlers
    void onDrawNumber() {
        int drawnNumber = -1;
        
        // Capture the drawn number before calling drawNumber
        if (game_->drawNumber()) {
            // Get the last drawn number from the NumberDrawer
            auto numberDrawer = game_->getNumberDrawer();
            if (numberDrawer && !numberDrawer->getDrawnNumbers().empty()) {
                drawnNumber = numberDrawer->getDrawnNumbers().back();
                
                // Add column prefix for better display
                std::string displayText = "Last Number: ";
                if (drawnNumber >= 1 && drawnNumber <= 15) displayText += "B-" + std::to_string(drawnNumber);
                else if (drawnNumber >= 16 && drawnNumber <= 30) displayText += "I-" + std::to_string(drawnNumber);
                else if (drawnNumber >= 31 && drawnNumber <= 45) displayText += "N-" + std::to_string(drawnNumber);
                else if (drawnNumber >= 46 && drawnNumber <= 60) displayText += "G-" + std::to_string(drawnNumber);
                else if (drawnNumber >= 61 && drawnNumber <= 75) displayText += "O-" + std::to_string(drawnNumber);
                else displayText += std::to_string(drawnNumber);
                
                // Update the drawn number display
                drawnNumberLabel_->setText(displayText);
            }
            
            // Force complete UI refresh after drawing a number
            updateUI();
            
            // If a cell was selected, update its info display to reflect new matched state
            if (selectedRow_ >= 0 && selectedCol_ >= 0) {
                // Re-trigger cell click to update the cell info display
                onBoardCellClick(selectedRow_, selectedCol_);
            }
            
            // Force layout refresh for all UI components
            if (mainContainer_) {
                mainContainer_->layout();
            }
            if (leftPanel_) {
                leftPanel_->layout();
            }
            if (rightPanel_) {
                rightPanel_->layout();
            }
            if (boardPanel_) {
                boardPanel_->layout();
            }
            if (historyPanel_) {
                historyPanel_->layout();
            }
            if (enhancerPanel_) {
                enhancerPanel_->layout();
            }
            
            // Force UI manager to re-layout all components
            if (uiManager_) {
                uiManager_->layoutAll();
            }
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
        
        // Only show enhancers, don't add new ones automatically
        // The user can use the enhancer shop through other game mechanics
        std::cout << "View enhancers complete. Use game mechanics to purchase enhancers.\n";
    }
    
    void onBoardCellClick(int row, int col) {
        // Update selected cell
        selectedRow_ = row;
        selectedCol_ = col;
        
        // Get cell information
        auto board = game_->getPlayerBoard();
        const auto& cell = board->getCell(row, col);
        
        // Display cell info in the left panel
        std::string cellInfo = "=== Selected Cell ===\n";
        cellInfo += "Position: " + std::string(1, "LUCKY"[row]) + "-" + std::string(1, "BINGO"[col]) + "\n";
        cellInfo += "Coordinates: (" + std::to_string(row + 1) + "," + std::to_string(col + 1) + ")\n";
        cellInfo += "Number: ";
        
        if (cell.getType() == CellType::FREE) {
            cellInfo += "FREE (Center)\n";
        } else {
            cellInfo += std::to_string(cell.getNumber()) + "\n";
        }
        
        cellInfo += "Status: " + std::string(cell.isMatched() ? "Matched ✓" : "Available") + "\n";
        
        if (cell.isMatched()) {
            cellInfo += "Score: Contributing\n";
        } else {
            cellInfo += "Score: Not yet scored\n";
        }
        
        cellInfo += "====================";
        
        cellInfoLabel_->setText(cellInfo);
        
        // Update only the board display to show selection, without full UI refresh
        // Full UI updates can interfere with selection state
        auto gameBoard = game_->getPlayerBoard();
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                const auto& cellRef = gameBoard->getCell(r, c);
                std::string cellText;
                
                if (cellRef.getType() == CellType::FREE) {
                    cellText = "FREE";
                } else {
                    cellText = std::to_string(cellRef.getNumber());
                }
                
                // Apply colors based on matched state and selection
                SDL_Color backgroundColor, textColor, borderColor;
                
                if (cellRef.isMatched() && r == selectedRow_ && c == selectedCol_) {
                    // Matched AND selected cell - bright purple to show both states
                    backgroundColor = {200, 50, 200, 255}; // Purple background for matched+selected
                    textColor = {255, 255, 255, 255};      // White text
                    borderColor = {255, 215, 0, 255};      // Gold border to indicate matched
                } else if (cellRef.isMatched()) {
                    // Matched cells - bright orange background (no stars)
                    backgroundColor = {255, 165, 0, 255};
                    textColor = {255, 255, 255, 255};
                    borderColor = {255, 215, 0, 255};
                } else if (r == selectedRow_ && c == selectedCol_) {
                    // Selected cell - blue
                    backgroundColor = {50, 100, 200, 255};
                    textColor = {255, 255, 255, 255};
                    borderColor = {20, 60, 150, 255};
                } else {
                    // Normal cells - gray
                    backgroundColor = {100, 100, 100, 255};
                    textColor = {255, 255, 255, 255};
                    borderColor = {50, 50, 50, 255};
                }
                
                boardButtons_[r][c]->setText(cellText);
                boardButtons_[r][c]->setColors(backgroundColor, textColor, borderColor);
            }
        }
        
        // Also print to console for debugging
        std::cout << "\n=== CELL SELECTED ===\n";
        std::cout << "Position: " << "LUCKY"[row] << "BINGO"[col] << " (" << (row + 1) << "," << (col + 1) << ")\n";
        std::cout << "Number: " << (cell.getType() == CellType::FREE ? "FREE" : std::to_string(cell.getNumber())) << "\n";
        std::cout << "Matched: " << (cell.isMatched() ? "Yes" : "No") << "\n";
        std::cout << "==================\n";
    }
    
    void updateDrawHistory() {
        if (!game_ || !historyContainer_) return;
        
        auto numberDrawer = game_->getNumberDrawer();
        if (!numberDrawer) return;
        
        const auto& drawnNumbers = numberDrawer->getDrawnNumbers();
        
        // Clear existing history labels from container and vector
        historyContainer_->clearChildren();
        historyLabels_.clear();
        
        // Get the last 10 drawn numbers
        int startIndex = std::max(0, static_cast<int>(drawnNumbers.size()) - 10);
        
        for (int i = startIndex; i < static_cast<int>(drawnNumbers.size()); ++i) {
            int number = drawnNumbers[i];
            std::string numberText = std::to_string(number);
            
            // Add column prefix for clarity
            if (number >= 1 && number <= 15) numberText = "B-" + numberText;
            else if (number >= 16 && number <= 30) numberText = "I-" + numberText;
            else if (number >= 31 && number <= 45) numberText = "N-" + numberText;
            else if (number >= 46 && number <= 60) numberText = "G-" + numberText;
            else if (number >= 61 && number <= 75) numberText = "O-" + numberText;
            
            auto historyLabel = std::make_shared<UILabel>(0, 0, 280, 25, *sdlManager_, numberText);
            historyLabel->setTextAlignment(UILabel::TextAlignment::CENTER);
            
            // Color code based on recency (newer = brighter)
            if (i == static_cast<int>(drawnNumbers.size()) - 1) {
                // Most recent - bright yellow
                historyLabel->setBackgroundColor({255, 255, 0, 255});
                historyLabel->setTextColor({0, 0, 0, 255});
            } else if (i >= static_cast<int>(drawnNumbers.size()) - 3) {
                // Recent - light yellow
                historyLabel->setBackgroundColor({255, 255, 150, 255});
                historyLabel->setTextColor({0, 0, 0, 255});
            } else {
                // Older - light gray
                historyLabel->setBackgroundColor({200, 200, 200, 255});
                historyLabel->setTextColor({0, 0, 0, 255});
            }
            
            // Add to container and track in vector
            historyContainer_->addChild(historyLabel);
            historyLabels_.push_back(historyLabel);
        }
        
        // Trigger layout update
        if (historyContainer_) {
            historyContainer_->layout();
        }
    }
    
    void updateEnhancerDisplay() {
        if (!game_ || !enhancerContainer_) return;
        
        auto enhancerManager = game_->getEnhancerManager();
        if (!enhancerManager) return;
        
        // Clear existing enhancer buttons from container and vector
        enhancerContainer_->clearChildren();
        enhancerButtons_.clear();
        
        // Get active enhancers - display all enhancers
        const auto& enhancers = enhancerManager->getEnhancers();
        
        for (size_t i = 0; i < enhancers.size() && i < 5; ++i) {
            const auto& enhancer = enhancers[i];
            
            // Create enhancer buttons to fit multiple buttons nicely
            auto enhancerButton = std::make_shared<UIButton>(
                enhancer->getName().substr(0, 6), // Show first 6 characters for compact display
                0, 0, 80, 60, *sdlManager_, // Compact size: 80x60 to fit up to 5 enhancers
                [this, i]() { onEnhancerClick(i); }
            );
            
            // Enhanced color coding based on enhancer type
            SDL_Color bgColor = {100, 100, 200, 255}; // Default blue
            SDL_Color textColor = {255, 255, 255, 255}; // White text
            
            if (enhancer->getName().find("Gold") != std::string::npos) {
                bgColor = {255, 215, 0, 255}; // Gold
                textColor = {0, 0, 0, 255};   // Black text for gold background
            } else if (enhancer->getName().find("Lucky") != std::string::npos) {
                bgColor = {50, 255, 50, 255}; // Bright green
                textColor = {0, 0, 0, 255};   // Black text for green background
            } else if (enhancer->getName().find("Score") != std::string::npos) {
                bgColor = {255, 100, 100, 255}; // Red
            } else if (enhancer->getName().find("Multiplier") != std::string::npos) {
                bgColor = {200, 100, 255, 255}; // Purple
            }
            
            enhancerButton->setColors(bgColor, textColor, {50, 50, 50, 255});
            
            // Add to container and track in vector
            enhancerContainer_->addChild(enhancerButton);
            enhancerButtons_.push_back(enhancerButton);
        }
        
        // Trigger layout update
        if (enhancerContainer_) {
            enhancerContainer_->layout();
        }
    }
    
    void updateTooltip() {
        showingTooltip_ = false;
        tooltipText_ = "";
        
        // Only show tooltip in enhancer area (above bingo board)
        // Enhancer panel is at position (280, 25) with size (420, 75) for enhancer container
        if (mouseX_ >= 280 && mouseX_ <= 700 && mouseY_ >= 25 && mouseY_ <= 100) {
            if (game_ && game_->getEnhancerManager()) {
                const auto& enhancers = game_->getEnhancerManager()->getEnhancers();
                
                // Calculate which enhancer button the mouse is over
                // Updated for compact 80x60 buttons with horizontal layout
                int enhancerStartX = 290; // Start position with padding
                int enhancerWidth = 80;   // Each enhancer button width (matching button size)
                int enhancerSpacing = 5;  // Spacing between buttons
                
                for (size_t i = 0; i < enhancers.size() && i < 5; ++i) {
                    int blockX = enhancerStartX + i * (enhancerWidth + enhancerSpacing);
                    int blockY = 35; // Y position of enhancer buttons (adjusted for title)
                    
                    if (mouseX_ >= blockX && mouseX_ <= blockX + enhancerWidth &&
                        mouseY_ >= blockY && mouseY_ <= blockY + 60) { // Height matches button height
                        showingTooltip_ = true;
                        tooltipText_ = enhancers[i]->getName() + "\n" + enhancers[i]->getDescription();
                        break;
                    }
                }
            }
        }
    }
    
    void onEnhancerClick(int index) {
        if (!game_ || !game_->getEnhancerManager()) return;
        
        const auto& enhancers = game_->getEnhancerManager()->getEnhancers();
        if (index >= 0 && index < static_cast<int>(enhancers.size())) {
            std::cout << "\n=== ENHANCER INFO ===\n";
            std::cout << "Name: " << enhancers[index]->getName() << "\n";
            std::cout << "Description: " << enhancers[index]->getDescription() << "\n";
            std::cout << "===================\n";
        }
    }
    
    void renderTooltip() {
        if (tooltipText_.empty() || !showingTooltip_) return;
        
        // Create a temporary tooltip label for text rendering
        int tooltipX = mouseX_ + 10;
        int tooltipY = mouseY_ - 80;
        int tooltipWidth = 250;
        int tooltipHeight = 80;
        
        // Ensure tooltip stays within screen bounds
        if (tooltipX + tooltipWidth > WINDOW_WIDTH) {
            tooltipX = mouseX_ - tooltipWidth - 10;
        }
        if (tooltipY < 0) {
            tooltipY = mouseY_ + 10;
        }
        
        // Create a temporary UILabel for tooltip text rendering
        auto tooltipLabel = std::make_shared<UILabel>(
            tooltipX, tooltipY, tooltipWidth, tooltipHeight, 
            *sdlManager_, tooltipText_
        );
        
        // Style the tooltip
        tooltipLabel->setBackgroundColor({255, 255, 200, 240}); // Light yellow with transparency
        tooltipLabel->setTextColor({0, 0, 0, 255}); // Black text
        tooltipLabel->setWordWrap(true);
        tooltipLabel->setTextAlignment(UILabel::TextAlignment::LEFT);
        
        // Render the tooltip
        tooltipLabel->layout();
        tooltipLabel->render();
    }
    
    void cleanup() {
        // Clean up UI components
        mainContainer_.reset();
        leftPanel_.reset();
        rightPanel_.reset();
        boardPanel_.reset();
        enhancerPanel_.reset();
        titleLabel_.reset();
        scoreLabel_.reset();
        statusLabel_.reset();
        cellInfoLabel_.reset();
        drawnNumberLabel_.reset();
        drawButton_.reset();
        redrawButton_.reset();
        enhancersButton_.reset();
        quitButton_.reset();
        
        // Clean up board buttons
        for (auto& row : boardButtons_) {
            for (auto& button : row) {
                button.reset();
            }
        }
        
        // Clean up headers
        for (auto& header : columnHeaders_) {
            header.reset();
        }
        for (auto& header : rowHeaders_) {
            header.reset();
        }
        
        // Clean up history and enhancer components
        historyPanel_.reset();
        historyContainer_.reset();
        historyTitleLabel_.reset();
        historyLabels_.clear();
        enhancerContainer_.reset();
        enhancerButtons_.clear();
        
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
