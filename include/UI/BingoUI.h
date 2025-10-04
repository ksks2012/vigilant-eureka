#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include <array>
#include <vector>
#include <string>

#include "Game/BingoGame.h"
#include "Systems/SDLManager.h"
#include "Interface/ui/UIManager.h"
#include "Interface/ui/UILayoutContainer.h"
#include "Interface/ui/UIButton.h"
#include "Interface/ui/UILabel.h"

class BingoUI {
private:
    // Core UI systems
    SDLManager& sdlManager_;
    std::unique_ptr<UIManager> uiManager_;
    std::shared_ptr<BingoGame> game_;
    
    // UI Layout containers
    std::shared_ptr<UILayoutContainer> mainContainer_;
    std::shared_ptr<UILayoutContainer> leftPanel_;      // Controls panel
    std::shared_ptr<UILayoutContainer> rightPanel_;     // Game area panel
    std::shared_ptr<UILayoutContainer> boardPanel_;     // Bingo board container
    std::shared_ptr<UILayoutContainer> enhancerPanel_;  // Enhancer display area
    std::shared_ptr<UILayoutContainer> historyPanel_;
    std::shared_ptr<UILayoutContainer> historyContainer_;
    std::shared_ptr<UILayoutContainer> enhancerContainer_;
    
    // UI Labels
    std::shared_ptr<UILabel> titleLabel_;
    std::shared_ptr<UILabel> floorStageLabel_;         // Floor-Stage information display
    std::shared_ptr<UILabel> scoreLabel_;
    std::shared_ptr<UILabel> statusLabel_;
    std::shared_ptr<UILabel> cellInfoLabel_;           // Cell information display
    std::shared_ptr<UILabel> drawnNumberLabel_;        // Last drawn number display
    std::shared_ptr<UILabel> historyTitleLabel_;
    
    // UI Buttons
    std::shared_ptr<UIButton> drawButton_;
    std::shared_ptr<UIButton> redrawButton_;
    std::shared_ptr<UIButton> enhancersButton_;
    std::shared_ptr<UIButton> numberPoolButton_;    // New button for number pool status
    std::shared_ptr<UIButton> saveButton_;
    std::shared_ptr<UIButton> loadButton_;
    std::shared_ptr<UIButton> quitButton_;
    
    // Board cells (5x5 grid) - using buttons for interaction
    std::array<std::array<std::shared_ptr<UIButton>, 5>, 5> boardButtons_;
    
    // Column and row headers
    std::array<std::shared_ptr<UILabel>, 5> columnHeaders_;  // B-I-N-G-O
    std::array<std::shared_ptr<UILabel>, 5> rowHeaders_;     // L-U-C-K-Y
    
    // Dynamic UI elements
    std::vector<std::shared_ptr<UILabel>> historyLabels_;
    std::vector<std::shared_ptr<UIButton>> enhancerButtons_;
    
    // History tracking for performance optimization
    size_t lastDrawnCount_;
    
    // Selection state
    int selectedRow_;
    int selectedCol_;
    
    // Tooltip system
    int mouseX_, mouseY_;
    bool showingTooltip_;
    std::string tooltipText_;

public:
    // Callback function types
    using DrawNumberCallback = std::function<void()>;
    using UseRedrawCallback = std::function<void()>;
    using ViewEnhancersCallback = std::function<void()>;
    using ViewNumberPoolCallback = std::function<void()>;     // New callback type
    using SaveGameCallback = std::function<void()>;
    using LoadGameCallback = std::function<void()>;
    using QuitCallback = std::function<void()>;
    using BoardCellCallback = std::function<void(int, int)>;
    using EnhancerClickCallback = std::function<void(int)>;

    BingoUI(SDLManager& sdlManager, std::shared_ptr<BingoGame> game);
    ~BingoUI();
    
    // Initialization
    bool initialize();
    void createUI();
    
    // Event handling
    void handleEvent(const SDL_Event& event);
    void updateMousePosition(int x, int y);
    
    // UI Updates
    void updateUI();
    void updateBoardDisplay();
    void updateDrawHistory();
    void updateEnhancerDisplay();
    void updateTooltip();
    
    // History management helpers
    void rebuildHistoryDisplay(const std::vector<int>& drawnNumbers);
    void addHistoryEntry(int number, size_t index, size_t totalCount);
    void updateHistoryColors(size_t totalCount);
    std::string formatDrawnNumber(int number);
    
    // Rendering
    void render();
    void renderTooltip();
    
    // Layout management
    void layoutAll();
    
    // Callback setters
    void setDrawNumberCallback(DrawNumberCallback callback);
    void setUseRedrawCallback(UseRedrawCallback callback);
    void setViewEnhancersCallback(ViewEnhancersCallback callback);
    void setViewNumberPoolCallback(ViewNumberPoolCallback callback);  // New callback setter
    void setSaveGameCallback(SaveGameCallback callback);
    void setLoadGameCallback(LoadGameCallback callback);
    void setQuitCallback(QuitCallback callback);
    void setBoardCellCallback(BoardCellCallback callback);
    void setEnhancerClickCallback(EnhancerClickCallback callback);
    
    // Getters
    UIManager* getUIManager() const { return uiManager_.get(); }
    
    // Selection management
    void setSelectedCell(int row, int col);
    std::pair<int, int> getSelectedCell() const;
    
    // Text updates
    void setCellInfoText(const std::string& text);
    void setStatusText(const std::string& text);
    void setDrawnNumberText(const std::string& text);
    
private:
    // UI Creation helpers
    void createLeftPanel();
    void createRightPanel();
    void createBoardPanel();
    void createEnhancerPanel();
    void createHistoryPanel();
    
    // Board management
    void updateBoardColors();
    SDL_Color getCellColor(int row, int col, bool& isMatched, bool& isSelected) const;
    
    // Callbacks (will be set from outside)
    DrawNumberCallback onDrawNumber_;
    UseRedrawCallback onUseRedraw_;
    ViewEnhancersCallback onViewEnhancers_;
    ViewNumberPoolCallback onViewNumberPool_;    // New callback member
    SaveGameCallback onSaveGame_;
    LoadGameCallback onLoadGame_;
    QuitCallback onQuit_;
    BoardCellCallback onBoardCellClick_;
    EnhancerClickCallback onEnhancerClick_;
};
