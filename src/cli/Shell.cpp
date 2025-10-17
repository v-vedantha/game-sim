#include "Shell.h"
#include "Command.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <memory>
#include <iomanip>

using namespace cli;

void Shell::refresh() { 
    system("clear"); 
    displayWelcome();
}

std::unique_ptr<Command> Shell::getUserCommand() {
    std::string input = getInputLine();
    return parseCommand(input);
}

void Shell::displayWelcome() {
    std::cout << R"(
╔══════════════════════════════════════════════════════╗
║                                                      ║
║           🎰 TEXAS HOLD'EM POKER CLI 🎰              ║
║                                                      ║
║               Welcome to the table!                  ║
║                                                      ║
╚══════════════════════════════════════════════════════╝

Type 'help' to see available commands or 'create' to start a new game.

)" << std::endl;
}

void Shell::displayPrompt(const std::string& gameId) {
    if (gameId.empty()) {
        std::cout << "\n🎲 poker-cli> ";
    } else {
        std::cout << "\n🎮 [" << gameId << "]> ";
    }
    std::cout.flush();
}

void Shell::displayGameState(const std::string& gameInfo) {
    std::cout << "\n┌─ GAME STATE ─────────────────────────────────────────┐\n";
    std::cout << "│ " << std::left << std::setw(52) << gameInfo << " │\n";
    std::cout << "└──────────────────────────────────────────────────────┘\n";
}

std::string Shell::getInputLine() {
    std::string input;
    std::getline(std::cin, input);
    
    // Handle the case where getline might fail (e.g., EOF)
    if (std::cin.fail()) {
        std::cin.clear();
        return "quit";
    }
    
    return input;
}
