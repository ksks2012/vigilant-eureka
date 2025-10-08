#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <memory>

#include "Game/EnhancedBingoGame.h"
#include "Systems/SDLManager.h"
#include "UI/BingoUI.h"
#include "Config/GameConfig.h"

int main() {
    std::cout << "=== ENHANCED BINGO UI RENDERING TEST ===" << std::endl;
    
    // Load configuration
    auto& config = GameConfig::getInstance();
    if (!config.loadFromFile("../config/game_config.json")) {
        std::cerr << "Failed to load config!" << std::endl;
        return 1;
    }
    
    // Initialize SDL
    auto sdlManager = std::make_unique<SDLManager>();
    if (!sdlManager->initialize()) {
        std::cerr << "Failed to initialize SDL!" << std::endl;
        return 1;
    }
    
    // Create and initialize game
    auto game = std::make_shared<EnhancedBingoGame>();
    game->initialize();
    game->startNewGame();
    game->enablePhase2(true);
    
    std::cout << "=== Initial Game State ===" << std::endl;
    game->printGameState();
    
    // Create UI
    auto ui = std::make_shared<BingoUI>(*sdlManager, game);
    if (!ui->initialize()) {
        std::cerr << "Failed to initialize UI!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Testing Manual Number Draws ===" << std::endl;
    
    // Test drawing several numbers
    for (int i = 0; i < 5; i++) {
        std::cout << "\n--- Draw " << (i+1) << " ---" << std::endl;
        
        // Draw a number
        int drawnNumber = game->drawNumber();
        std::cout << "Drew number: " << drawnNumber << std::endl;
        
        // Force UI update
        ui->updateUI();
        
        // Print current board state
        auto board = game->getPlayerBoard();
        std::cout << "Board state after draw:" << std::endl;
        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 5; col++) {
                const auto& cell = board->getCell(row, col);
                if (cell.isMatched()) {
                    std::cout << "[" << cell.getNumber() << "] ";
                } else {
                    std::cout << " " << cell.getNumber() << "  ";
                }
            }
            std::cout << std::endl;
        }
        
        // Check draw history
        auto numberDrawer = game->getNumberDrawer();
        const auto& drawnNumbers = numberDrawer->getDrawnNumbers();
        std::cout << "Draw history (" << drawnNumbers.size() << " numbers): ";
        for (size_t j = 0; j < drawnNumbers.size(); j++) {
            std::cout << drawnNumbers[j];
            if (j < drawnNumbers.size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;
        
        std::cout << "Current score: " << game->getCurrentScore() << std::endl;
    }
    
    std::cout << "\n=== Test Complete ===" << std::endl;
    
    // Quick SDL event loop to keep window open briefly
    SDL_Event event;
    Uint32 startTime = SDL_GetTicks();
    bool testRunning = true;
    
    std::cout << "Window will stay open for 3 seconds for visual inspection..." << std::endl;
    
    while (testRunning && (SDL_GetTicks() - startTime) < 3000) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                testRunning = false;
            }
        }
        
        // Render UI
        auto renderer = sdlManager->getRenderer();
        SDL_SetRenderDrawColor(renderer, 32, 32, 32, 255);
        SDL_RenderClear(renderer);
        ui->render();
        SDL_RenderPresent(renderer);
        
        SDL_Delay(16); // ~60 FPS
    }
    
    return 0;
}
