#include "UI/BingoUI.h"
#include "Game/BingoGame.h"
#include "Game/BingoCell.h"
#include "Config/GameConfig.h"
#include <iostream>

BingoUI::BingoUI(SDLManager& sdlManager, std::shared_ptr<BingoGame> game)
    : sdlManager_(sdlManager), game_(game), lastDrawnCount_(0), selectedRow_(-1), selectedCol_(-1),
      mouseX_(0), mouseY_(0), showingTooltip_(false) {
}

BingoUI::~BingoUI() = default;

bool BingoUI::initialize() {
    // Initialize UI Manager
    uiManager_ = std::make_unique<UIManager>();

    sdlManager_.setWindowTitle("Enhanced Bingo Game");
    
    // Create UI components
    createUI();
    
    return true;
}

void BingoUI::createUI() {
    auto& config = GameConfig::getInstance();
    
    // Create main container that holds all UI elements
    mainContainer_ = std::make_shared<UILayoutContainer>(0, 0, config.getWindowWidth(), config.getWindowHeight(), sdlManager_);
    mainContainer_->setAbsoluteLayout(); // Use absolute positioning for manual control
    
    // Create global floor-stage display at the top
    floorStageLabel_ = std::make_shared<UILabel>(0, 0, config.getWindowWidth(), 60, sdlManager_, "Floor 1-1 (Training Grounds - First Steps)");
    floorStageLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
    floorStageLabel_->setWordWrap(true); // Enable multi-line for long stage names
    floorStageLabel_->setBackgroundColor({30, 30, 30, 255}); // Dark background
    mainContainer_->addChild(floorStageLabel_);
    
    // Create UI panels (adjusted Y positions to account for top bar)
    createLeftPanel();
    createRightPanel();
    createHistoryPanel();
    
    // Add panels to main container
    mainContainer_->addChild(leftPanel_);
    mainContainer_->addChild(rightPanel_);
    mainContainer_->addChild(historyPanel_);
    
    // Apply layout to organize components properly
    mainContainer_->layout();
    leftPanel_->layout();
    rightPanel_->layout();
    historyPanel_->layout();
    
    // Add main container to UI manager
    uiManager_->addComponent(mainContainer_);
    
    // Update UI with current game state
    updateUI();
}

void BingoUI::createLeftPanel() {
    auto& config = GameConfig::getInstance();
    
    // Create left panel for controls and info (width: 280px, starting below top bar)
    leftPanel_ = std::make_shared<UILayoutContainer>(0, 60, 280, config.getWindowHeight() - 60, sdlManager_);
    leftPanel_->setVerticalLayout();
    
    // Create status title label
    titleLabel_ = std::make_shared<UILabel>(0, 0, 270, 40, sdlManager_, "Status");
    titleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
    titleLabel_->setBackgroundColor({50, 50, 150, 255}); // Blue background for visibility
    leftPanel_->addChild(titleLabel_);
    
    // Create score and status labels
    scoreLabel_ = std::make_shared<UILabel>(0, 0, 270, 30, sdlManager_, "Score: 0");
    leftPanel_->addChild(scoreLabel_);
    
    statusLabel_ = std::make_shared<UILabel>(0, 0, 270, 50, sdlManager_, "Status");
    leftPanel_->addChild(statusLabel_);
    
    // Create drawn number display
    drawnNumberLabel_ = std::make_shared<UILabel>(0, 0, 270, 50, sdlManager_, "Last Number: --");
    drawnNumberLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
    leftPanel_->addChild(drawnNumberLabel_);
    
    // Create control buttons
    drawButton_ = std::make_shared<UIButton>(
        "Draw Number", 0, 0, 250, 40, sdlManager_,
        [this]() { if (onDrawNumber_) onDrawNumber_(); }
    );
    leftPanel_->addChild(drawButton_);
    
    redrawButton_ = std::make_shared<UIButton>(
        "Use Redraw", 0, 0, 250, 40, sdlManager_,
        [this]() { if (onUseRedraw_) onUseRedraw_(); }
    );
    leftPanel_->addChild(redrawButton_);
    
    enhancersButton_ = std::make_shared<UIButton>(
        "View Enhancers", 0, 0, 250, 40, sdlManager_,
        [this]() { if (onViewEnhancers_) onViewEnhancers_(); }
    );
    leftPanel_->addChild(enhancersButton_);
    
    // Number Pool Status button
    numberPoolButton_ = std::make_shared<UIButton>(
        "Number Pool Status", 0, 0, 250, 40, sdlManager_,
        [this]() { if (onViewNumberPool_) onViewNumberPool_(); }
    );
    leftPanel_->addChild(numberPoolButton_);
    
    // Save and Load buttons
    saveButton_ = std::make_shared<UIButton>(
        "Save Game", 0, 0, 120, 40, sdlManager_,
        [this]() { if (onSaveGame_) onSaveGame_(); }
    );
    leftPanel_->addChild(saveButton_);
    
    loadButton_ = std::make_shared<UIButton>(
        "Load Game", 0, 0, 120, 40, sdlManager_,
        [this]() { if (onLoadGame_) onLoadGame_(); }
    );
    leftPanel_->addChild(loadButton_);
    
    // Create cell info display
    cellInfoLabel_ = std::make_shared<UILabel>(0, 0, 270, 120, sdlManager_, "Select a cell to see info");
    cellInfoLabel_->setWordWrap(true);  // Enable multi-line text display
    cellInfoLabel_->setTextAlignment(UILabel::TextAlignment::LEFT);
    leftPanel_->addChild(cellInfoLabel_);
    
    quitButton_ = std::make_shared<UIButton>(
        "Quit Game", 0, 0, 250, 40, sdlManager_,
        [this]() { if (onQuit_) onQuit_(); }
    );
    leftPanel_->addChild(quitButton_);
}

void BingoUI::createRightPanel() {
    auto& config = GameConfig::getInstance();
    
    // Create center panel for game area (enhancer + board), starting below top bar
    rightPanel_ = std::make_shared<UILayoutContainer>(280, 60, 420, config.getWindowHeight() - 60, sdlManager_);
    rightPanel_->setVerticalLayout();
    
    createEnhancerPanel();
    createBoardPanel();
    
    rightPanel_->addChild(enhancerPanel_);
    rightPanel_->addChild(boardPanel_);
}

void BingoUI::createBoardPanel() {
    // Create board panel (compact size)
    boardPanel_ = std::make_shared<UILayoutContainer>(0, 0, 420, 420, sdlManager_);
    boardPanel_->setGridLayout(6, 6); // 6x6 grid (headers + 5x5 board)
    
    // Create column headers (B-I-N-G-O)
    std::array<std::string, 5> columnNames = {"B", "I", "N", "G", "O"};
    
    // Top-left corner (empty)
    auto cornerLabel = std::make_shared<UILabel>(0, 0, 60, 60, sdlManager_, "");
    boardPanel_->addChild(cornerLabel);
    
    // Column headers
    for (int col = 0; col < 5; ++col) {
        columnHeaders_[col] = std::make_shared<UILabel>(0, 0, 60, 60, sdlManager_, columnNames[col]);
        columnHeaders_[col]->setTextAlignment(UILabel::TextAlignment::CENTER);
        boardPanel_->addChild(columnHeaders_[col]);
    }
    
    // Row headers and board cells
    std::array<std::string, 5> rowNames = {"L", "U", "C", "K", "Y"};
    
    for (int row = 0; row < 5; ++row) {
        // Row header
        rowHeaders_[row] = std::make_shared<UILabel>(0, 0, 60, 60, sdlManager_, rowNames[row]);
        rowHeaders_[row]->setTextAlignment(UILabel::TextAlignment::CENTER);
        boardPanel_->addChild(rowHeaders_[row]);
        
        // Board cells
        for (int col = 0; col < 5; ++col) {
            std::cout << "Creating button at (" << row << "," << col << ")\n";
            
            boardButtons_[row][col] = std::make_shared<UIButton>(
                std::to_string(row * 5 + col + 1), 0, 0, 60, 60, sdlManager_,
                [this, row, col]() { if (onBoardCellClick_) onBoardCellClick_(row, col); }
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
}

void BingoUI::createEnhancerPanel() {
    // Create enhancer panel above the bingo board
    enhancerPanel_ = std::make_shared<UILayoutContainer>(0, 0, 420, 100, sdlManager_);
    enhancerPanel_->setVerticalLayout();
    
    auto enhancerTitle = std::make_shared<UILabel>(0, 0, 400, 25, sdlManager_, "Active Enhancers");
    enhancerTitle->setTextAlignment(UILabel::TextAlignment::CENTER);
    enhancerPanel_->addChild(enhancerTitle);
    
    // Create container for enhancer blocks (horizontal flow)
    enhancerContainer_ = std::make_shared<UILayoutContainer>(0, 0, 400, 70, sdlManager_);
    enhancerContainer_->setHorizontalLayout();
    enhancerPanel_->addChild(enhancerContainer_);
}

void BingoUI::createHistoryPanel() {
    auto& config = GameConfig::getInstance();
    
    // Create history panel for drawn numbers (rightmost panel), starting below top bar
    historyPanel_ = std::make_shared<UILayoutContainer>(700, 60, 324, config.getWindowHeight() - 60, sdlManager_);
    historyPanel_->setVerticalLayout();
    
    historyTitleLabel_ = std::make_shared<UILabel>(0, 0, 300, 30, sdlManager_, "Draw History");
    historyTitleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
    historyPanel_->addChild(historyTitleLabel_);
    
    // Create container for history numbers (vertical flow for better space usage)
    historyContainer_ = std::make_shared<UILayoutContainer>(0, 0, 300, config.getWindowHeight() - 110, sdlManager_);
    historyContainer_->setVerticalLayout();
    historyPanel_->addChild(historyContainer_);
}

void BingoUI::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_MOUSEMOTION) {
        updateMousePosition(event.motion.x, event.motion.y);
    }
    
    // Pass events to UI Manager
    if (uiManager_) {
        uiManager_->handleEvent(event);
    }
}

void BingoUI::updateMousePosition(int x, int y) {
    mouseX_ = x;
    mouseY_ = y;
    updateTooltip();
}

void BingoUI::render() {
    // Layout and render UI components
    if (uiManager_) {
        uiManager_->layoutAll();
        uiManager_->renderAll();
    }
    
    // Render tooltip if showing
    if (showingTooltip_ && !tooltipText_.empty()) {
        renderTooltip();
    }
}

void BingoUI::layoutAll() {
    if (uiManager_) {
        uiManager_->layoutAll();
    }
}

// Callback setters
void BingoUI::setDrawNumberCallback(DrawNumberCallback callback) {
    onDrawNumber_ = callback;
}

void BingoUI::setUseRedrawCallback(UseRedrawCallback callback) {
    onUseRedraw_ = callback;
}

void BingoUI::setViewEnhancersCallback(ViewEnhancersCallback callback) {
    onViewEnhancers_ = callback;
}

void BingoUI::setViewNumberPoolCallback(ViewNumberPoolCallback callback) {
    onViewNumberPool_ = callback;
}

void BingoUI::setSaveGameCallback(SaveGameCallback callback) {
    onSaveGame_ = callback;
}

void BingoUI::setLoadGameCallback(LoadGameCallback callback) {
    onLoadGame_ = callback;
}

void BingoUI::setQuitCallback(QuitCallback callback) {
    onQuit_ = callback;
}

void BingoUI::setBoardCellCallback(BoardCellCallback callback) {
    onBoardCellClick_ = callback;
}

void BingoUI::setEnhancerClickCallback(EnhancerClickCallback callback) {
    onEnhancerClick_ = callback;
}

void BingoUI::setSelectedCell(int row, int col) {
    selectedRow_ = row;
    selectedCol_ = col;
}

std::pair<int, int> BingoUI::getSelectedCell() const {
    return {selectedRow_, selectedCol_};
}

void BingoUI::updateUI() {
    if (!game_) return;
    
    // Update score label
    scoreLabel_->setText("Score: " + std::to_string(game_->getCurrentScore()));
    
    // Update floor-stage label with full display
    floorStageLabel_->setText(game_->getFloorStageFullDisplay());
    
    // Update status label with game status
    std::string status = "Turns: " + std::to_string(game_->getTurnsRemaining()) + 
                       " | Coins: " + std::to_string(game_->getPlayerCoins()) +
                       "/" + std::to_string(game_->getMaxPlayerCoins()) +
                       " (Cost: " + std::to_string(game_->getDrawCost()) + ")";
    statusLabel_->setText(status);
    
    // Update board display
    updateBoardDisplay();
    
    // Update button states
    // Draw button is enabled if: (has turns) OR (no turns but can afford draw)
    bool canDraw = (game_->getTurnsRemaining() > 0) || 
                   (game_->getTurnsRemaining() <= 0 && game_->canAffordDraw());
    drawButton_->setEnabled(canDraw && game_->getGameState() == GameState::PLAYING);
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

void BingoUI::updateBoardDisplay() {
    if (!game_) return;
    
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
            auto& config = GameConfig::getInstance();
            SDL_Color backgroundColor, textColor, borderColor;
            
            if (cell.isMatched() && row == selectedRow_ && col == selectedCol_) {
                // Matched AND selected cell
                backgroundColor = config.getCellMatchedSelectedColor();
                textColor = config.getTextPrimaryColor();
                borderColor = config.getBorderMatchedColor();
            } else if (cell.isMatched()) {
                // Matched cells
                backgroundColor = config.getCellMatchedColor();
                textColor = config.getTextPrimaryColor();
                borderColor = config.getBorderMatchedColor();
            } else if (row == selectedRow_ && col == selectedCol_) {
                // Selected cell
                backgroundColor = config.getCellSelectedColor();
                textColor = config.getTextPrimaryColor();
                borderColor = config.getBorderSelectedColor();
            } else {
                // Normal cells
                backgroundColor = config.getCellNormalColor();
                textColor = config.getTextPrimaryColor();
                borderColor = config.getBorderNormalColor();
            }
            
            // Set text and colors for the button
            boardButtons_[row][col]->setText(cellText);
            boardButtons_[row][col]->setColors(backgroundColor, textColor, borderColor);
        }
    }
}

void BingoUI::updateDrawHistory() {
    if (!game_ || !historyContainer_) return;
    
    auto numberDrawer = game_->getNumberDrawer();
    if (!numberDrawer) return;
    
    const auto& drawnNumbers = numberDrawer->getDrawnNumbers();
    size_t currentDrawnCount = drawnNumbers.size();
    
    // Early return if no new numbers have been drawn (Performance optimization)
    if (currentDrawnCount == lastDrawnCount_) {
        return;
    }
    
    // If this is the first time or we need to rebuild (e.g., game restart)
    if (lastDrawnCount_ == 0 || currentDrawnCount < lastDrawnCount_) {
        rebuildHistoryDisplay(drawnNumbers);
        lastDrawnCount_ = currentDrawnCount;
        return;
    }
    
    // Add only new numbers (efficient incremental update)
    for (size_t i = lastDrawnCount_; i < currentDrawnCount; ++i) {
        addHistoryEntry(drawnNumbers[i], i, currentDrawnCount);
    }
    
    // Remove old entries if we exceed the maximum display count
    // Since newest are at the front, remove from the back (oldest)
    auto& config = GameConfig::getInstance();
    int maxDisplay = config.getMaxHistoryDisplay();
    while (historyLabels_.size() > static_cast<size_t>(maxDisplay)) {
        auto oldestLabel = historyLabels_.back();
        historyContainer_->removeChild(oldestLabel);
        historyLabels_.pop_back();
    }
    
    // Update colors for all entries to reflect new recency
    updateHistoryColors(currentDrawnCount);
    
    lastDrawnCount_ = currentDrawnCount;
    
    // Trigger layout update
    if (historyContainer_) {
        historyContainer_->layout();
    }
}

void BingoUI::updateEnhancerDisplay() {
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
            0, 0, 80, 60, sdlManager_, // Compact size: 80x60 to fit up to 5 enhancers
            [this, i]() { if (onEnhancerClick_) onEnhancerClick_(i); }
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

void BingoUI::updateTooltip() {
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

void BingoUI::renderTooltip() {
    if (tooltipText_.empty() || !showingTooltip_) return;
    
    // Create a temporary tooltip label for text rendering
    int tooltipX = mouseX_ + 10;
    int tooltipY = mouseY_ - 80;
    int tooltipWidth = 250;
    int tooltipHeight = 80;
    
    // Ensure tooltip stays within screen bounds
    auto& config = GameConfig::getInstance();
    if (tooltipX + tooltipWidth > config.getWindowWidth()) {
        tooltipX = mouseX_ - tooltipWidth - 10;
    }
    if (tooltipY < 0) {
        tooltipY = mouseY_ + 10;
    }
    
    // Create a temporary UILabel for tooltip text rendering
    auto tooltipLabel = std::make_shared<UILabel>(
        tooltipX, tooltipY, tooltipWidth, tooltipHeight, 
        sdlManager_, tooltipText_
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

void BingoUI::setCellInfoText(const std::string& text) {
    if (cellInfoLabel_) {
        cellInfoLabel_->setText(text);
    }
}

void BingoUI::setStatusText(const std::string& text) {
    if (statusLabel_) {
        statusLabel_->setText(text);
    }
}

void BingoUI::setDrawnNumberText(const std::string& text) {
    if (drawnNumberLabel_) {
        drawnNumberLabel_->setText(text);
    }
}

// History management helper methods

void BingoUI::rebuildHistoryDisplay(const std::vector<int>& drawnNumbers) {
    // Clear existing history completely
    historyContainer_->clearChildren();
    historyLabels_.clear();
    
    // Calculate how many numbers to show (up to configured maximum)
    auto& config = GameConfig::getInstance();
    int maxDisplay = config.getMaxHistoryDisplay();
    size_t totalNumbers = drawnNumbers.size();
    size_t startIndex = (totalNumbers > static_cast<size_t>(maxDisplay)) ? 
                       totalNumbers - maxDisplay : 0;
    
    // Build labels in reverse order for stack display (newest first in vector)
    for (size_t i = totalNumbers; i > startIndex; --i) {
        size_t actualIndex = i - 1;  // Convert to 0-based index
        std::string numberText = formatDrawnNumber(drawnNumbers[actualIndex]);
        
        auto historyLabel = std::make_shared<UILabel>(0, 0, 280, 25, sdlManager_, numberText);
        historyLabel->setTextAlignment(UILabel::TextAlignment::CENTER);
        
        historyLabels_.push_back(historyLabel);
    }
    
    // Add all labels to container (this will display newest at top, oldest at bottom)
    for (const auto& label : historyLabels_) {
        historyContainer_->addChild(label);
    }
    
    // Update colors based on recency
    updateHistoryColors(totalNumbers);
}

void BingoUI::addHistoryEntry(int number, size_t /*index*/, size_t /*totalCount*/) {
    std::string numberText = formatDrawnNumber(number);
    
    auto historyLabel = std::make_shared<UILabel>(0, 0, 280, 25, sdlManager_, numberText);
    historyLabel->setTextAlignment(UILabel::TextAlignment::CENTER);
    
    // Add to the beginning of vector (newest first for stack display)
    historyLabels_.insert(historyLabels_.begin(), historyLabel);
    
    // Rebuild container to achieve stack order (newest at top)
    historyContainer_->clearChildren();
    for (const auto& label : historyLabels_) {
        historyContainer_->addChild(label);
    }
}

void BingoUI::updateHistoryColors(size_t /*totalCount*/) {
    // Update colors for all history labels based on their position
    // Index 0 = newest (top), higher indices = older (bottom)
    auto& config = GameConfig::getInstance();
    
    for (size_t i = 0; i < historyLabels_.size(); ++i) {
        auto& label = historyLabels_[i];
        
        if (i == 0) {
            // Most recent (top of stack)
            label->setBackgroundColor(config.getHistoryNewestColor());
            label->setTextColor(config.getTextSecondaryColor());
        } else if (i <= 2) {
            // Recent entries
            label->setBackgroundColor(config.getHistoryRecentColor());
            label->setTextColor(config.getTextSecondaryColor());
        } else {
            // Older entries
            label->setBackgroundColor(config.getHistoryOldColor());
            label->setTextColor(config.getTextSecondaryColor());
        }
    }
}

std::string BingoUI::formatDrawnNumber(int number) {
    std::string numberText = std::to_string(number);
    
    // Add column prefix for clarity
    if (number >= 1 && number <= 15) numberText = "B-" + numberText;
    else if (number >= 16 && number <= 30) numberText = "I-" + numberText;
    else if (number >= 31 && number <= 45) numberText = "N-" + numberText;
    else if (number >= 46 && number <= 60) numberText = "G-" + numberText;
    else if (number >= 61 && number <= 75) numberText = "O-" + numberText;
    
    return numberText;
}
