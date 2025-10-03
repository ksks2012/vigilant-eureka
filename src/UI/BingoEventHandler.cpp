#include "UI/BingoEventHandler.h"
#include "Game/BingoCell.h"
#include <iostream>

BingoEventHandler::BingoEventHandler(std::shared_ptr<BingoGame> game, std::shared_ptr<BingoUI> ui, bool* running)
    : game_(game), ui_(ui), running_(running) {
    setupUICallbacks();
}

void BingoEventHandler::setupUICallbacks() {
    if (!ui_) return;
    
    ui_->setDrawNumberCallback([this]() { onDrawNumber(); });
    ui_->setUseRedrawCallback([this]() { onUseRedraw(); });
    ui_->setViewEnhancersCallback([this]() { onViewEnhancers(); });
    ui_->setViewNumberPoolCallback([this]() { onViewNumberPool(); });  // New callback
    ui_->setSaveGameCallback([this]() { onSaveGame(); });
    ui_->setLoadGameCallback([this]() { onLoadGame(); });
    ui_->setQuitCallback([this]() { onQuitGame(); });
    ui_->setBoardCellCallback([this](int row, int col) { onBoardCellClick(row, col); });
    ui_->setEnhancerClickCallback([this](int index) { onEnhancerClick(index); });
}

void BingoEventHandler::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            *running_ = false;
        } else if (event.type == SDL_KEYDOWN) {
            handleKeyboard(event.key);
        }
        
        // Pass events to UI
        if (ui_) {
            ui_->handleEvent(event);
        }
    }
}

void BingoEventHandler::handleKeyboard(const SDL_KeyboardEvent& key) {
    switch (key.keysym.sym) {
        case SDLK_q:
            if (key.keysym.mod & KMOD_CTRL) {
                *running_ = false;
            }
            break;
            
        case SDLK_r:
            if (game_ && (game_->isGameOver() || game_->isVictory())) {
                std::cout << "Restarting game...\n";
                game_->startNewGame();
                if (ui_) ui_->updateUI();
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
            
        case SDLK_F5:
            onSaveGame(); // Quick save
            break;
            
        case SDLK_F9:
            onLoadGame(); // Quick load
            break;
    }
}

void BingoEventHandler::onDrawNumber() {
    if (!game_) return;
    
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
            if (ui_) ui_->setDrawnNumberText(displayText);
        }
        
        // Force complete UI refresh after drawing a number
        if (ui_) {
            ui_->updateUI();
            
            // If a cell was selected, update its info display to reflect new matched state
            auto [selectedRow, selectedCol] = ui_->getSelectedCell();
            if (selectedRow >= 0 && selectedCol >= 0) {
                onBoardCellClick(selectedRow, selectedCol);
            }
            
            // Force layout refresh
            ui_->layoutAll();
        }
    }
}

void BingoEventHandler::onUseRedraw() {
    if (game_ && game_->useRedraw()) {
        if (ui_) ui_->updateUI();
    }
}

void BingoEventHandler::onViewEnhancers() {
    if (!game_) return;
    
    // Print enhancers to console for now
    std::cout << "\n=== ENHANCER SHOP ===\n";
    game_->getEnhancerManager()->printEnhancers();
    
    // Only show enhancers, don't add new ones automatically
    // The user can use the enhancer shop through other game mechanics
    std::cout << "View enhancers complete. Use game mechanics to purchase enhancers.\n";
}

void BingoEventHandler::onViewNumberPool() {
    if (!game_) return;
    
    // Display number pool status in console
    std::cout << "\n" << game_->getNumberPoolStatus() << "\n";
    
    // Also update UI status to show brief info
    if (ui_) {
        int remaining = game_->getRemainingNumbersCount();
        int drawn = game_->getDrawnNumbersCount();
        std::string statusText = "Pool Status: " + std::to_string(remaining) + 
                                " remaining, " + std::to_string(drawn) + " drawn";
        ui_->setStatusText(statusText);
    }
}

void BingoEventHandler::onSaveGame() {
    if (!game_) return;
    
    std::cout << "\n=== SAVING GAME ===\n";
    if (game_->quickSave()) {
        std::cout << "Game saved successfully!\n";
        if (ui_) {
            ui_->setStatusText("Game saved successfully!");
        }
    } else {
        std::cout << "Failed to save game!\n";
        if (ui_) {
            ui_->setStatusText("Failed to save game!");
        }
    }
}

void BingoEventHandler::onLoadGame() {
    if (!game_) return;
    
    std::cout << "\n=== LOADING GAME ===\n";
    if (game_->hasSaveFile("quicksave.json")) {
        if (game_->quickLoad()) {
            std::cout << "Game loaded successfully!\n";
            if (ui_) {
                ui_->setStatusText("Game loaded successfully!");
                ui_->updateUI(); // Refresh entire UI after loading
            }
        } else {
            std::cout << "Failed to load game!\n";
            if (ui_) {
                ui_->setStatusText("Failed to load game!");
            }
        }
    } else {
        std::cout << "No save file found!\n";
        if (ui_) {
            ui_->setStatusText("No save file found!");
        }
    }
}

void BingoEventHandler::onQuitGame() {
    *running_ = false;
}

void BingoEventHandler::onBoardCellClick(int row, int col) {
    if (!game_ || !ui_) return;
    
    // Update selected cell in UI
    ui_->setSelectedCell(row, col);
    
    // Get cell information and update display
    updateCellInfo(row, col);
    
    // Trigger board display update to show the selection highlight
    ui_->updateBoardDisplay();
    
    // Also print to console for debugging
    auto board = game_->getPlayerBoard();
    const auto& cell = board->getCell(row, col);
    
    std::cout << "\n=== CELL SELECTED ===\n";
    std::cout << "Position: " << "LUCKY"[row] << "BINGO"[col] << " (" << (row + 1) << "," << (col + 1) << ")\n";
    std::cout << "Number: " << (cell.getType() == CellType::FREE ? "FREE" : std::to_string(cell.getNumber())) << "\n";
    std::cout << "Matched: " << (cell.isMatched() ? "Yes" : "No") << "\n";
    std::cout << "==================\n";
}

void BingoEventHandler::onEnhancerClick(int index) {
    if (!game_ || !game_->getEnhancerManager()) return;
    
    const auto& enhancers = game_->getEnhancerManager()->getEnhancers();
    if (index >= 0 && index < static_cast<int>(enhancers.size())) {
        std::cout << "\n=== ENHANCER INFO ===\n";
        std::cout << "Name: " << enhancers[index]->getName() << "\n";
        std::cout << "Description: " << enhancers[index]->getDescription() << "\n";
        std::cout << "===================\n";
    }
}

void BingoEventHandler::updateCellInfo(int row, int col) {
    if (!game_) return;
    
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
    
    // Update cell info display
    if (ui_) ui_->setCellInfoText(cellInfo);
}

void BingoEventHandler::showHelp() {
    std::cout << "\n=== HELP ===\n";
    std::cout << "Controls:\n";
    std::cout << "- Click 'Draw Number' to draw a new number\n";
    std::cout << "- Click 'Use Redraw' to redraw (if available)\n";
    std::cout << "- Click 'View Enhancers' to see active enhancers\n";
    std::cout << "- Click any board cell to see its information\n";
    std::cout << "- Press Ctrl+Q to quit\n";
    std::cout << "- Press R to restart (when game over)\n";
    std::cout << "- Press F2 to show game stats\n";
    std::cout << "=============\n";
}
