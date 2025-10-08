#include "../lib/catch2/catch.hpp"
#include "../include/Game/NumberDrawer.h"

/**
 * Simplified unit tests for NumberDrawer class
 * Tests basic functionality with correct API
 */

TEST_CASE("NumberDrawer Basic Functionality", "[NumberDrawer]") {
    NumberDrawer drawer;
    
    SECTION("Initial state") {
        REQUIRE_FALSE(drawer.hasCurrentNumber());
        REQUIRE(drawer.getRemainingCount() == 75);
        REQUIRE(drawer.getDrawnCount() == 0);
        REQUIRE_FALSE(drawer.isEmpty());
    }
    
    SECTION("Draw numbers") {
        int firstNumber = drawer.drawNumber();
        
        REQUIRE(firstNumber >= 1);
        REQUIRE(firstNumber <= 75);
        REQUIRE(drawer.hasCurrentNumber());
        REQUIRE(drawer.getCurrentNumber() == firstNumber);
        REQUIRE(drawer.getRemainingCount() == 74);
        REQUIRE(drawer.getDrawnCount() == 1);
    }
    
    SECTION("Draw all numbers") {
        int drawnCount = 0;
        
        while (!drawer.isEmpty()) {
            int number = drawer.drawNumber();
            drawnCount++;
            
            REQUIRE(number >= 1);
            REQUIRE(number <= 75);
        }
        
        REQUIRE(drawnCount == 75);
        REQUIRE(drawer.isEmpty());
        REQUIRE(drawer.getRemainingCount() == 0);
        REQUIRE(drawer.getDrawnCount() == 75);
    }
}

TEST_CASE("NumberDrawer History and Tracking", "[NumberDrawer]") {
    NumberDrawer drawer;
    
    SECTION("Drawn numbers history") {
        std::vector<int> drawnSequence;
        
        // Draw several numbers
        for (int i = 0; i < 10; ++i) {
            int number = drawer.drawNumber();
            drawnSequence.push_back(number);
        }
        
        // Check history
        const auto& history = drawer.getDrawnNumbers();
        REQUIRE(history.size() == 10);
        
        // Verify sequence matches
        for (size_t i = 0; i < drawnSequence.size(); ++i) {
            REQUIRE(history[i] == drawnSequence[i]);
        }
    }
    
    SECTION("Last drawn numbers") {
        // Draw some numbers first
        for (int i = 0; i < 5; ++i) {
            drawer.drawNumber();
        }
        
        auto lastThree = drawer.getLastDrawnNumbers(3);
        REQUIRE(lastThree.size() == 3);
        
        // Should match the last 3 from full history
        const auto& fullHistory = drawer.getDrawnNumbers();
        for (int i = 0; i < 3; ++i) {
            REQUIRE(lastThree[i] == fullHistory[fullHistory.size() - 3 + i]);
        }
    }
}

TEST_CASE("NumberDrawer Number Formatting", "[NumberDrawer]") {
    NumberDrawer drawer;
    
    SECTION("Column letter conversion") {
        REQUIRE(drawer.getColumnLetter(5) == 'B');   // B column: 1-15
        REQUIRE(drawer.getColumnLetter(20) == 'I');  // I column: 16-30
        REQUIRE(drawer.getColumnLetter(35) == 'N');  // N column: 31-45
        REQUIRE(drawer.getColumnLetter(50) == 'G');  // G column: 46-60
        REQUIRE(drawer.getColumnLetter(70) == 'O');  // O column: 61-75
    }
    
    SECTION("Number string formatting") {
        std::string numStr = drawer.getNumberString(25);
        REQUIRE_FALSE(numStr.empty());
        // Should contain both letter and number
        REQUIRE(numStr.find("I") != std::string::npos);
        REQUIRE(numStr.find("25") != std::string::npos);
    }
    
    SECTION("Current number string") {
        // Initially no current number
        std::string currentStr = drawer.getCurrentNumberString();
        // Should handle case where no number has been drawn yet
        
        // Draw a number and check formatting
        drawer.drawNumber();
        currentStr = drawer.getCurrentNumberString();
        REQUIRE_FALSE(currentStr.empty());
    }
}

TEST_CASE("NumberDrawer Special Operations", "[NumberDrawer]") {
    NumberDrawer drawer;
    
    SECTION("Reset functionality") {
        // Draw some numbers
        for (int i = 0; i < 10; ++i) {
            drawer.drawNumber();
        }
        
        REQUIRE(drawer.getDrawnCount() == 10);
        REQUIRE(drawer.getRemainingCount() == 65);
        
        // Reset
        drawer.reset();
        
        REQUIRE(drawer.getDrawnCount() == 0);
        REQUIRE(drawer.getRemainingCount() == 75);
        REQUIRE_FALSE(drawer.hasCurrentNumber());
        REQUIRE_FALSE(drawer.isEmpty());
    }
    
    SECTION("Manual number management") {
        int initialRemaining = drawer.getRemainingCount();
        
        // Remove a specific number
        drawer.removeNumber(42);
        REQUIRE(drawer.getRemainingCount() == initialRemaining - 1);
        
        // Add it back
        drawer.addNumber(42);
        REQUIRE(drawer.getRemainingCount() == initialRemaining);
    }
}

TEST_CASE("NumberDrawer Save/Load Support", "[NumberDrawer]") {
    NumberDrawer drawer;
    
    SECTION("State restoration") {
        // Set up a specific state
        std::vector<int> testDrawnNumbers = {1, 15, 32, 47, 68};
        drawer.setDrawnNumbers(testDrawnNumbers);
        drawer.setCurrentNumber(68, true);
        drawer.rebuildAvailableNumbers();
        
        // Verify state
        REQUIRE(drawer.getDrawnCount() == 5);
        REQUIRE(drawer.getRemainingCount() == 70);
        REQUIRE(drawer.hasCurrentNumber());
        REQUIRE(drawer.getCurrentNumber() == 68);
        
        const auto& history = drawer.getDrawnNumbers();
        REQUIRE(history.size() == 5);
        for (size_t i = 0; i < testDrawnNumbers.size(); ++i) {
            REQUIRE(history[i] == testDrawnNumbers[i]);
        }
    }
}
