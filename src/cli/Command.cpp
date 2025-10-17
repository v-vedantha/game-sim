#include "Command.h"
#include "Context.h"
#include "cli/UIDisplay.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <memory>

using namespace cli;

void HelpCommand::run(Context &context) {
    UIDisplay::displaySeparator("HELP");
    std::cout << R"(
🎰 TEXAS HOLD'EM POKER CLI - COMMAND REFERENCE

GAME MANAGEMENT:
  help                    - Show this help message
  create                  - Create a new poker game
  join <game_id>          - Join an existing game by ID
  list                    - List all available games
  status                  - Show current game and connection status
  clear                   - Clear the screen
  quit/exit/q             - Exit the CLI

POKER ACTIONS (when in a game):
  call                    - Call the current bet
  check                   - Check (when no bet to call)
  fold                    - Fold your hand and sit out this round
  raise <amount>          - Raise to the specified total amount
  all-in / allin          - Go all-in with all remaining chips

INFORMATION:
  rankings                - Show poker hand rankings reference
  demo                    - Show a demo of the poker table UI

EXAMPLES:
  > create                # Start a new game
  > join abc123           # Join game with ID "abc123"  
  > raise 100             # Raise the bet to $100 total
  > call                  # Call the current bet
  > fold                  # Fold your hand

TIP: Most commands have short aliases. Try 'h' for help, 'q' for quit.
)" << std::endl;
    UIDisplay::displaySeparator();
}

void CreateGameCommand::run(Context &context) {
    std::cout << "\n🎲 Creating new poker game...\n";
    if (context.connection) {
        try {
            context.connection->sendMessage("CREATE_GAME");
            std::cout << "✅ Game creation request sent to server\n";
        } catch (const std::exception& e) {
            std::cout << "❌ Failed to create game: " << e.what() << "\n";
        }
    } else {
        std::cout << "❌ No connection to server established\n";
    }
}

void JoinGameCommand::run(Context &context) {
    std::cout << "\n🚪 Joining game: " << gameId << "\n";
    if (context.connection) {
        try {
            std::string message = "JOIN_GAME:" + gameId;
            context.connection->sendMessage(message);
            std::cout << "✅ Join request sent for game " << gameId << "\n";
            context.currentGameId = gameId;
        } catch (const std::exception& e) {
            std::cout << "❌ Failed to join game: " << e.what() << "\n";
        }
    } else {
        std::cout << "❌ No connection to server established\n";
    }
}

void ListGamesCommand::run(Context &context) {
    std::cout << "\n📋 Fetching available games...\n";
    if (context.connection) {
        try {
            context.connection->sendMessage("LIST_GAMES");
            std::cout << "✅ Game list request sent\n";
        } catch (const std::exception& e) {
            std::cout << "❌ Failed to fetch games: " << e.what() << "\n";
        }
    } else {
        std::cout << "❌ No connection to server established\n";
    }
}

void GameActionCommand::run(Context &context) {
    if (context.currentGameId.empty()) {
        std::cout << "❌ You must join a game first. Use 'join <game_id>' command.\n";
        return;
    }
    
    std::cout << "\n🎯 Executing action: " << action;
    if (!args.empty()) {
        std::cout << " with args: ";
        for (const auto& arg : args) {
            std::cout << arg << " ";
        }
    }
    std::cout << "\n";
    
    if (context.connection) {
        try {
            std::string message = "GAME_ACTION:" + context.currentGameId + ":" + action;
            for (const auto& arg : args) {
                message += ":" + arg;
            }
            context.connection->sendMessage(message);
            std::cout << "✅ Action sent to server\n";
        } catch (const std::exception& e) {
            std::cout << "❌ Failed to execute action: " << e.what() << "\n";
        }
    } else {
        std::cout << "❌ No connection to server established\n";
    }
}

void QuitCommand::run(Context &context) {
    std::cout << "\n👋 Thanks for playing! Goodbye!\n";
    context.shouldExit = true;
}

void StatusCommand::run(Context &context) {
    UIDisplay::displaySeparator("STATUS");
    std::cout << "\n📊 CONNECTION & GAME STATUS\n\n";
    
    // Connection status
    if (context.connection) {
        std::cout << "🌐 Server Connection: ✅ Connected (localhost:8080)\n";
    } else {
        std::cout << "🌐 Server Connection: ❌ Disconnected\n";
    }
    
    // Game status
    if (context.currentGameId.empty()) {
        std::cout << "🎮 Current Game: Not in a game\n";
        std::cout << "   💡 Use 'create' to start a new game or 'list' to see available games\n";
    } else {
        std::cout << "🎮 Current Game: " << context.currentGameId << "\n";
        if (context.connection) {
            try {
                std::string message = "GET_STATUS:" + context.currentGameId;
                context.connection->sendMessage(message);
                std::cout << "   📡 Status request sent to server...\n";
            } catch (const std::exception& e) {
                std::cout << "   ❌ Failed to get game status: " << e.what() << "\n";
            }
        }
    }
    
    UIDisplay::displaySeparator();
}

void HandRankingsCommand::run(Context &context) {
    UIDisplay::displayHandRankings();
}

void ClearCommand::run(Context &context) {
    system("clear");
    std::cout << R"(
╔══════════════════════════════════════════════════════╗
║           🎰 TEXAS HOLD'EM POKER CLI 🎰              ║
╚══════════════════════════════════════════════════════╝

Screen cleared! Type 'help' for available commands.
)" << std::endl;
}

void DemoCommand::run(Context &context) {
    std::cout << "\n🎭 Displaying poker table demo...\n";
    
    // Create sample players
    std::vector<UIDisplay::PlayerStatus> players = {
        {"Alice", 1500},
        {"Bob", 1200}, 
        {"Charlie", 800},
        {"You", 1000}
    };
    
    players[0].isDealer = true;
    players[0].currentBet = 50;
    players[1].isSmallBlind = true;
    players[1].currentBet = 25;
    players[2].isBigBlind = true;
    players[2].currentBet = 50;
    players[2].hasFolded = true;
    players[3].isActive = true;
    players[3].currentBet = 50;
    
    // Create sample community cards (flop + turn)
    std::vector<UIDisplay::Card> communityCards = {
        {"A", "♠", false},
        {"K", "♥", false},
        {"Q", "♦", false},
        {"J", "♣", false}
    };
    
    // Display full table
    UIDisplay::displayFullTable(players, communityCards, 175, "TURN", "You");
    
    // Show your hole cards
    std::vector<UIDisplay::Card> yourCards = {
        {"10", "♠", false},
        {"9", "♠", false}
    };
    UIDisplay::displayYourCards(yourCards);
    
    // Show available actions
    std::vector<std::string> actions = {
        "call - Call the current bet of $50",
        "raise <amount> - Raise to a higher amount (min: $100)",
        "fold - Fold your hand",
        "all-in - Go all-in with your remaining $1000"
    };
    UIDisplay::displayAvailableActions(actions, 50, 1000);
    
    std::cout << "\n🎯 You have a straight draw! The river card could complete your straight.\n";
    std::cout << "💡 This is just a demo. Use 'create' to start a real game!\n";
}

std::unique_ptr<Command> cli::parseCommand(const std::string& input) {
    std::istringstream iss(input);
    std::vector<std::string> tokens;
    std::string token;
    
    while (iss >> token) {
        std::transform(token.begin(), token.end(), token.begin(), ::tolower);
        tokens.push_back(token);
    }
    
    if (tokens.empty()) {
        return std::make_unique<HelpCommand>();
    }
    
    const std::string& command = tokens[0];
    
    if (command == "help" || command == "h") {
        return std::make_unique<HelpCommand>();
    } else if (command == "create") {
        return std::make_unique<CreateGameCommand>();
    } else if (command == "join" && tokens.size() >= 2) {
        return std::make_unique<JoinGameCommand>(tokens[1]);
    } else if (command == "list") {
        return std::make_unique<ListGamesCommand>();
    } else if (command == "status" || command == "s") {
        return std::make_unique<StatusCommand>();
    } else if (command == "rankings" || command == "hands") {
        return std::make_unique<HandRankingsCommand>();
    } else if (command == "clear" || command == "cls") {
        return std::make_unique<ClearCommand>();
    } else if (command == "demo") {
        return std::make_unique<DemoCommand>();
    } else if (command == "quit" || command == "exit" || command == "q") {
        return std::make_unique<QuitCommand>();
    } else if (command == "call" || command == "check" || command == "fold" || 
               command == "all-in" || command == "allin") {
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        return std::make_unique<GameActionCommand>(command, args);
    } else if (command == "raise" && tokens.size() >= 2) {
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        return std::make_unique<GameActionCommand>(command, args);
    } else if (tokens.empty() || command.empty()) {
        // Just return empty command for empty input
        return nullptr;
    } else {
        std::cout << "❌ Unknown command: '" << command << "'. Type 'help' for available commands.\n";
        return nullptr;
    }
}
