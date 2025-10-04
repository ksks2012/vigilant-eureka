#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <memory>

#include "Game/BingoGame.h"
#include "Systems/SDLManager.h"
#include "UI/BingoUI.h"
#include "UI/BingoEventHandler.h"
#include "Config/GameConfig.h"

class BingoApplication {
private:
    // Core systems
    std::unique_ptr<SDLManager> sdlManager_;
    std::shared_ptr<BingoGame> game_;
    std::shared_ptr<BingoUI> ui_;
    std::shared_ptr<BingoEventHandler> eventHandler_;
    
    // Application state
    bool running_;
    Uint32 frameStart_;
    int frameTime_;

public:
    BingoApplication() : running_(false), frameStart_(0), frameTime_(0) {}
    
    ~BingoApplication() {
        cleanup();
    }
    
    bool initialize() {
        // Load game configuration
        auto& config = GameConfig::getInstance();
        if (!config.loadFromFile("config/game_config.json")) {
            std::cerr << "Warning: Could not load config file, using defaults" << std::endl;
        }
        
        // Initialize SDLManager
        sdlManager_ = std::make_unique<SDLManager>();
        if (!sdlManager_->initialize()) {
            std::cerr << "Failed to initialize SDLManager!" << std::endl;
            return false;
        }
        
        // Initialize game logic
        game_ = std::make_shared<BingoGame>();
        game_->initialize();
        game_->startNewGame();
        
        // Initialize UI
        ui_ = std::make_shared<BingoUI>(*sdlManager_, game_);
        if (!ui_->initialize()) {
            std::cerr << "Failed to initialize UI!" << std::endl;
            return false;
        }
        
        // Initialize event handler
        eventHandler_ = std::make_shared<BingoEventHandler>(game_, ui_, &running_);
        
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
            auto& config = GameConfig::getInstance();
            int frameDelay = 1000 / config.getTargetFPS();
            if (frameDelay > frameTime_) {
                SDL_Delay(frameDelay - frameTime_);
            }
        }
    }

private:
    void handleEvents() {
        if (eventHandler_) {
            eventHandler_->handleEvents();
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
        
        // Render UI
        if (ui_) {
            ui_->render();
        }
        
        // Present to screen
        SDL_RenderPresent(sdlManager_->getRenderer());
    }
    
    void cleanup() {
        // Cleanup is handled by smart pointers
        ui_.reset();
        eventHandler_.reset();
        game_.reset();
        sdlManager_.reset();
    }
};

int main(int /*argc*/, char* /*argv*/[]) {
    BingoApplication app;
    
    if (!app.initialize()) {
        std::cerr << "Failed to initialize Bingo application!" << std::endl;
        return -1;
    }
    
    app.run();
    
    return 0;
}
