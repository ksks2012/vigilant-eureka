#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include <functional>

#include "Game/BingoGame.h"
#include "UI/BingoUI.h"

class BingoEventHandler {
private:
    std::shared_ptr<BingoGame> game_;
    std::shared_ptr<BingoUI> ui_;
    bool* running_;

public:
    BingoEventHandler(std::shared_ptr<BingoGame> game, std::shared_ptr<BingoUI> ui, bool* running);
    
    // Event handling
    void handleEvents();
    void handleKeyboard(const SDL_KeyboardEvent& key);
    
    // Game actions (called by UI callbacks)
    void onDrawNumber();
    void onUseRedraw();
    void onViewEnhancers();
    void onViewNumberPool();    // New method for number pool status
    void onSaveGame();
    void onLoadGame();
    void onQuitGame();
    void onBoardCellClick(int row, int col);
    void onEnhancerClick(int index);
    
    // Utility
    void showHelp();
    void updateCellInfo(int row, int col);

private:
    void setupUICallbacks();
};
