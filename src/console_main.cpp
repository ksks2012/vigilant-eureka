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
    std::cout << "Coins: " << game_->getPlayerCoins() << "/" << game_->getMaxPlayerCoins();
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
    std::cout << "3. View Relics\n";
    std::cout << "4. Shop (Add Relics)\n";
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
            game_->getRelicManager()->printRelics();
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
        game_->getRelicManager()->printRelics();
        
        std::cout << "\n1. Buy Random Relic (simulate shop)\n";
        std::cout << "2. Remove Relic\n";
        std::cout << "3. View Relic Details\n";
        std::cout << "0. Back to main menu\n";
        std::cout << "Choice: ";
        
        int choice;
        std::cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                if (game_->getRelicManager()->canAddRelic()) {
                    // Generate a random relic for demonstration
                    auto shopEnhancers = game_->getRelicManager()->generateShopRelics(1);
                    if (!shopEnhancers.empty()) {
                        bool success = game_->addRelic(shopEnhancers[0]);
                        if (success) {
                            std::cout << "Relic purchased!\n";
                        } else {
                            std::cout << "Failed to add relic!\n";
                        }
                    } else {
                        std::cout << "No relics generated!\n";
                    }
                } else {
                    std::cout << "Maximum relics reached (5/5)!\n";
                }
                
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
            
            case 2: {
                if (game_->getRelicManager()->getRelicCount() == 0) {
                    std::cout << "No relics to remove!\n";
                } else {
                    std::cout << "Enter relic number to remove (1-" 
                              << game_->getRelicManager()->getRelicCount() << "): ";
                    size_t index;
                    std::cin >> index;
                    
                    if (index >= 1 && index <= game_->getRelicManager()->getRelicCount()) {
                        bool success = game_->removeRelic(index - 1);
                        if (success) {
                            std::cout << "Relic removed successfully!\n";
                        } else {
                            std::cout << "Failed to remove relic!\n";
                        }
                    } else {
                        std::cout << "Invalid relic number!\n";
                    }
                }
                
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
            
            case 3: {
                const auto& relics = game_->getRelicManager()->getRelics();
                if (relics.empty()) {
                    std::cout << "No relics to view!\n";
                } else {
                    for (size_t i = 0; i < relics.size(); ++i) {
                        const auto& relic = relics[i];
                        std::cout << "\n=== RELIC " << (i + 1) << " ===\n";
                        std::cout << "Name: " << relic->getName() << "\n";
                        std::cout << "Description: " << relic->getDescription() << "\n";
                        std::cout << "Effect: " << relic->getEffectDescription() << "\n";
                        std::cout << "Type: " << static_cast<int>(relic->getType()) << "\n";
                        std::cout << "Rarity: " << static_cast<int>(relic->getRarity()) << "\n";
                        std::cout << "Cost: " << relic->getCost() << "\n";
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
    std::cout << "- Collect relics to boost your scoring power\n";
    std::cout << "- Progress through multiple rooms and floors\n\n";
    std::cout << "Scoring:\n";
    std::cout << "- Base cell match: 10 points (enhanced by relics)\n";
    std::cout << "- Line completions get multiplier and bonus boosts\n";
    std::cout << "- Full bingo grants massive bonus points\n\n";
    std::cout << "Relics (Max 5):\n";
    std::cout << "- Score Boost: Increase points from matched cells\n";
    std::cout << "- Multipliers: Boost line completion multipliers\n";
    std::cout << "- Line Assist: Help complete lines faster\n";
    std::cout << "- Special: Unique effects like wild cards\n\n";
    std::cout << "Example Relics:\n";
    std::cout << "- Gold Coin: +20 points per matched cell\n";
    std::cout << "- Multiplier Mirror: +0.5x line multiplier\n";
    std::cout << "- Wild Card: Match any number for 10-30 points\n";
    std::cout << "- Line Gem: Randomly fills empty cells\n\n";
    std::cout << "Tips:\n";
    std::cout << "- Collect relics that synergize well together\n";
    std::cout << "- Save redraw charges for important moments\n";
    std::cout << "- Focus on completing multiple lines for maximum score\n";
    std::cout << "======================\n\n";
}

int main() {
    ConsoleBingoApp app;
    app.run();
    return 0;
}
