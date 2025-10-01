#include <iostream>
#include <memory>
#include <string>
#include <chrono>
#include <thread>
#include <functional>

#include "Game/BingoGame.h"

class ConsoleBingoApp {
private:
    std::shared_ptr<BingoGame> game_;
    bool running_;
    
    void showMenu();
    void showGameState();
    void processInput();
    void showHelp();
    void showEnhancerManagement();

public:
    ConsoleBingoApp() : game_(std::make_shared<BingoGame>()), running_(true) {}
    
    void run() {
        std::cout << "=== CONSOLE BINGO GAME - MVP ===\n\n";
        
        game_->initialize();
        game_->startNewGame();
        
        while (running_) {
            showGameState();
            showMenu();
            processInput();
            
            // Small delay to prevent spam
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

void ConsoleBingoApp::showGameState() {
    system("clear"); // Linux/Mac, use "cls" for Windows
    
    std::cout << game_->getGameStateString() << "\n";
    
    // Show current number if drawn
    auto numberDrawer = game_->getNumberDrawer();
    if (numberDrawer->hasCurrentNumber()) {
        std::cout << "Last drawn: " << numberDrawer->getCurrentNumberString() << "\n";
    }
    
    // Show basic stats
    std::cout << "\n=== GAME STATUS ===\n";
    std::cout << "Health: " << game_->getPlayerHealth() << "/" << game_->getMaxPlayerHealth();
    if (game_->getPlayerShield() > 0) {
        std::cout << " (+" << game_->getPlayerShield() << " shield)";
    }
    std::cout << "\n";
    std::cout << "Score: " << game_->getCurrentScore() << "\n";
    std::cout << "Turns Left: " << game_->getTurnsRemaining() << "/" << game_->getMaxTurns() << "\n";
    std::cout << "Room: " << game_->getRoomTypeString() << " (Floor " << game_->getCurrentFloor() << ")\n";
    std::cout << "Redraw Charges: " << game_->getRedrawCharges() << "\n\n";
}

void ConsoleBingoApp::showMenu() {
    std::cout << "=== ACTIONS ===\n";
    std::cout << "1. Draw Number\n";
    std::cout << "2. Use Redraw (charges: " << game_->getRedrawCharges() << ")\n";
    std::cout << "3. View Enhancers\n";
    std::cout << "4. Shop (Add Enhancers)\n";
    std::cout << "5. Show Help\n";
    std::cout << "6. Show Stats\n";
    std::cout << "0. Quit\n";
    std::cout << "Choice: ";
}

void ConsoleBingoApp::processInput() {
    int choice;
    std::cin >> choice;
    
    switch (choice) {
        case 1: {
            if (game_->getGameState() == GameState::PLAYING && game_->getTurnsRemaining() > 0) {
                std::cout << "\nDrawing number...\n";
                bool success = game_->drawNumber();
                if (success) {
                    std::cout << "Press Enter to continue...";
                    std::cin.ignore();
                    std::cin.get();
                }
            } else {
                std::cout << "Cannot draw number right now!\n";
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
            }
            break;
        }
        
        case 2: {
            if (game_->getRedrawCharges() > 0) {
                std::cout << "\nUsing redraw...\n";
                bool success = game_->useRedraw();
                if (success) {
                    std::cout << "New number drawn!\n";
                } else {
                    std::cout << "Redraw failed!\n";
                }
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
            } else {
                std::cout << "No redraw charges available!\n";
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
            }
            break;
        }
        
        case 3: {
            std::cout << "\n";
            game_->getEnhancerManager()->printEnhancers();
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            break;
        }
        
        case 4: {
            showEnhancerManagement();
            break;
        }
        
        case 5: {
            showHelp();
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            break;
        }
        
        case 6: {
            std::cout << "\n";
            game_->printStats();
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            break;
        }
        
        case 0: {
            running_ = false;
            std::cout << "Thanks for playing!\n";
            break;
        }
        
        default: {
            std::cout << "Invalid choice! Please try again.\n";
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            break;
        }
    }
}

void ConsoleBingoApp::showEnhancerManagement() {
    while (true) {
        std::cout << "\n=== ENHANCER SHOP ===\n";
        game_->getEnhancerManager()->printEnhancers();
        
        std::cout << "\n1. Buy Random Enhancer (simulate shop)\n";
        std::cout << "2. Remove Enhancer\n";
        std::cout << "3. View Enhancer Details\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choice: ";
        
        int choice;
        std::cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                if (game_->getEnhancerManager()->canAddEnhancer()) {
                    // Generate a random enhancer for demonstration
                    auto shopEnhancers = game_->getEnhancerManager()->generateShopEnhancers(1);
                    if (!shopEnhancers.empty()) {
                        bool success = game_->addEnhancer(shopEnhancers[0]);
                        if (success) {
                            std::cout << "Enhancer purchased!\n";
                        } else {
                            std::cout << "Failed to add enhancer!\n";
                        }
                    } else {
                        std::cout << "No enhancers generated!\n";
                    }
                } else {
                    std::cout << "Maximum enhancers reached (5/5)!\n";
                }
                
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
            
            case 2: {
                if (game_->getEnhancerManager()->getEnhancerCount() == 0) {
                    std::cout << "No enhancers to remove!\n";
                } else {
                    std::cout << "Enter enhancer number to remove (1-" 
                              << game_->getEnhancerManager()->getEnhancerCount() << "): ";
                    size_t index;
                    std::cin >> index;
                    
                    if (index >= 1 && index <= game_->getEnhancerManager()->getEnhancerCount()) {
                        bool success = game_->removeEnhancer(index - 1);
                        if (success) {
                            std::cout << "Enhancer removed successfully!\n";
                        } else {
                            std::cout << "Failed to remove enhancer!\n";
                        }
                    } else {
                        std::cout << "Invalid enhancer number!\n";
                    }
                }
                
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
            
            case 3: {
                const auto& enhancers = game_->getEnhancerManager()->getEnhancers();
                if (enhancers.empty()) {
                    std::cout << "No enhancers to view!\n";
                } else {
                    for (size_t i = 0; i < enhancers.size(); ++i) {
                        const auto& enhancer = enhancers[i];
                        std::cout << "\n=== ENHANCER " << (i + 1) << " ===\n";
                        std::cout << "Name: " << enhancer->getName() << "\n";
                        std::cout << "Description: " << enhancer->getDescription() << "\n";
                        std::cout << "Effect: " << enhancer->getEffectDescription() << "\n";
                        std::cout << "Type: " << static_cast<int>(enhancer->getType()) << "\n";
                        std::cout << "Rarity: " << static_cast<int>(enhancer->getRarity()) << "\n";
                        std::cout << "Cost: " << enhancer->getCost() << "\n";
                    }
                }
                
                std::cout << "\nPress Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
            
            default:
                std::cout << "Invalid choice!\n";
                break;
        }
    }
}

void ConsoleBingoApp::showHelp() {
    std::cout << "\n=== BINGO GAME HELP ===\n";
    std::cout << "Objective: Complete lines on your bingo board to score points!\n\n";
    std::cout << "Game Mechanics:\n";
    std::cout << "- Draw numbers to match cells on your board\n";
    std::cout << "- Complete rows, columns, or diagonals for bonus multipliers\n";
    std::cout << "- Collect enhancers to boost your scoring power\n";
    std::cout << "- Progress through multiple rooms and floors\n\n";
    std::cout << "Scoring:\n";
    std::cout << "- Base cell match: 10 points (enhanced by enhancers)\n";
    std::cout << "- Line completions get multiplier and bonus boosts\n";
    std::cout << "- Full bingo grants massive bonus points\n\n";
    std::cout << "Enhancers (Max 5):\n";
    std::cout << "- Score Boost: Increase points from matched cells\n";
    std::cout << "- Multipliers: Boost line completion multipliers\n";
    std::cout << "- Line Assist: Help complete lines faster\n";
    std::cout << "- Special: Unique effects like wild cards\n\n";
    std::cout << "Example Enhancers:\n";
    std::cout << "- Gold Coin: +20 points per matched cell\n";
    std::cout << "- Multiplier Mirror: +0.5x line multiplier\n";
    std::cout << "- Wild Card: Match any number for 10-30 points\n";
    std::cout << "- Line Gem: Randomly fills empty cells\n\n";
    std::cout << "Tips:\n";
    std::cout << "- Collect enhancers that synergize well together\n";
    std::cout << "- Save redraw charges for important moments\n";
    std::cout << "- Focus on completing multiple lines for maximum score\n";
    std::cout << "======================\n\n";
}

int main() {
    ConsoleBingoApp app;
    app.run();
    return 0;
}
