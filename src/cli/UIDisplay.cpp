#include "cli/UIDisplay.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace cli;

const std::string UIDisplay::RESET_COLOR = "\033[0m";

std::string UIDisplay::getSuitColor(const std::string& suit) {
    if (suit == "♥" || suit == "♦") {
        return "\033[31m"; // Red
    } else if (suit == "♠" || suit == "♣") {
        return "\033[30m"; // Black
    }
    return "";
}

std::string UIDisplay::getSuitSymbol(const std::string& suit) {
    return getSuitColor(suit) + suit + RESET_COLOR;
}

std::vector<std::string> UIDisplay::displayCard(const Card& card) {
    std::vector<std::string> cardLines(7);
    
    if (card.isHidden) {
        cardLines[0] = "┌─────────┐";
        cardLines[1] = "│░░░░░░░░░│";
        cardLines[2] = "│░░░░░░░░░│";
        cardLines[3] = "│░░░░░░░░░│";
        cardLines[4] = "│░░░░░░░░░│";
        cardLines[5] = "│░░░░░░░░░│";
        cardLines[6] = "└─────────┘";
    } else if (card.rank.empty()) {
        // Empty slot
        cardLines[0] = "           ";
        cardLines[1] = "           ";
        cardLines[2] = "           ";
        cardLines[3] = "           ";
        cardLines[4] = "           ";
        cardLines[5] = "           ";
        cardLines[6] = "           ";
    } else {
        std::string suitSymbol = getSuitSymbol(card.suit);
        std::string rankStr = card.rank;
        if (rankStr.length() == 1) rankStr = " " + rankStr;
        
        cardLines[0] = "┌─────────┐";
        cardLines[1] = "│" + rankStr + "       │";
        cardLines[2] = "│         │";
        cardLines[3] = "│    " + suitSymbol + "    │";
        cardLines[4] = "│         │";
        cardLines[5] = "│       " + rankStr + "│";
        cardLines[6] = "└─────────┘";
    }
    
    return cardLines;
}

std::vector<std::string> UIDisplay::displayCards(const std::vector<Card>& cards) {
    if (cards.empty()) {
        return std::vector<std::string>(7, "");
    }
    
    std::vector<std::vector<std::string>> cardDisplays;
    for (const auto& card : cards) {
        cardDisplays.push_back(displayCard(card));
    }
    
    std::vector<std::string> result(7);
    for (int line = 0; line < 7; line++) {
        for (size_t cardIndex = 0; cardIndex < cardDisplays.size(); cardIndex++) {
            result[line] += cardDisplays[cardIndex][line];
            if (cardIndex < cardDisplays.size() - 1) {
                result[line] += " ";
            }
        }
    }
    
    return result;
}

void UIDisplay::displayCommunityCards(const std::vector<Card>& communityCards) {
    std::cout << "\n┌─ COMMUNITY CARDS ────────────────────────────────────┐\n";
    
    if (communityCards.empty()) {
        std::cout << "│                   (No cards dealt)                   │\n";
    } else {
        auto cardLines = displayCards(communityCards);
        for (const auto& line : cardLines) {
            std::cout << "│ " << std::left << std::setw(53) << line << " │\n";
        }
    }
    
    std::cout << "└───────────────────────────────────────────────────────┘\n";
}

void UIDisplay::displayPlayersTable(const std::vector<PlayerStatus>& players, const std::string& currentPlayer) {
    std::cout << "\n┌─ PLAYERS ─────────────────────────────────────────────┐\n";
    
    for (const auto& player : players) {
        std::string indicator = " ";
        if (player.name == currentPlayer) indicator = "👉";
        else if (player.isDealer) indicator = "🎩";
        else if (player.isSmallBlind) indicator = "SB";
        else if (player.isBigBlind) indicator = "BB";
        
        std::string status = player.hasFolded ? "(FOLDED)" : player.isActive ? "(ACTIVE)" : "";
        
        std::cout << "│ " << std::left << std::setw(2) << indicator 
                  << " " << std::setw(15) << player.name
                  << " Chips: $" << std::setw(8) << player.chips
                  << " Bet: $" << std::setw(6) << player.currentBet
                  << " " << std::setw(8) << status << " │\n";
    }
    
    std::cout << "└───────────────────────────────────────────────────────┘\n";
}

void UIDisplay::displayPot(int mainPot, const std::vector<int>& sidePots) {
    std::cout << "\n💰 POT INFORMATION:\n";
    std::cout << "   Main Pot: $" << mainPot << "\n";
    
    for (size_t i = 0; i < sidePots.size(); i++) {
        std::cout << "   Side Pot " << (i + 1) << ": $" << sidePots[i] << "\n";
    }
}

void UIDisplay::displayBettingAction(const std::vector<std::string>& actions) {
    if (actions.empty()) return;
    
    std::cout << "\n📜 RECENT ACTIONS:\n";
    for (const auto& action : actions) {
        std::cout << "   " << action << "\n";
    }
}

void UIDisplay::displayGamePhase(const std::string& phase) {
    std::cout << "\n🎯 CURRENT PHASE: " << phase << "\n";
}

void UIDisplay::displayYourCards(const std::vector<Card>& holeCards) {
    std::cout << "\n┌─ YOUR CARDS ──────────────────────────────────────────┐\n";
    
    if (holeCards.size() >= 2) {
        auto cardLines = displayCards({holeCards[0], holeCards[1]});
        for (const auto& line : cardLines) {
            std::cout << "│ " << std::left << std::setw(53) << line << " │\n";
        }
    } else {
        std::cout << "│                   (No cards dealt)                   │\n";
    }
    
    std::cout << "└───────────────────────────────────────────────────────┘\n";
}

void UIDisplay::displayAvailableActions(const std::vector<std::string>& actions, int currentBet, int yourChips) {
    std::cout << "\n┌─ AVAILABLE ACTIONS ───────────────────────────────────┐\n";
    std::cout << "│ Current bet to call: $" << std::left << std::setw(25) << currentBet << " │\n";
    std::cout << "│ Your chips: $" << std::left << std::setw(34) << yourChips << " │\n";
    std::cout << "│                                                       │\n";
    std::cout << "│ Available actions:                                    │\n";
    
    for (const auto& action : actions) {
        std::cout << "│   • " << std::left << std::setw(46) << action << " │\n";
    }
    
    std::cout << "└───────────────────────────────────────────────────────┘\n";
}

void UIDisplay::displayFullTable(const std::vector<PlayerStatus>& players,
                                const std::vector<Card>& communityCards,
                                int pot,
                                const std::string& phase,
                                const std::string& currentPlayer) {
    system("clear");
    
    std::cout << R"(
╔══════════════════════════════════════════════════════╗
║              🎰 TEXAS HOLD'EM TABLE 🎰               ║
╚══════════════════════════════════════════════════════╝)" << std::endl;
    
    displayGamePhase(phase);
    displayPot(pot);
    displayCommunityCards(communityCards);
    displayPlayersTable(players, currentPlayer);
}

void UIDisplay::displaySeparator(const std::string& title) {
    if (title.empty()) {
        std::cout << "\n" << std::string(55, '-') << "\n";
    } else {
        int padding = (55 - title.length() - 2) / 2;
        std::cout << "\n" << std::string(padding, '-') << " " << title << " " 
                  << std::string(55 - padding - title.length() - 2, '-') << "\n";
    }
}

void UIDisplay::displayHandRankings() {
    std::cout << R"(
┌─ HAND RANKINGS (Highest to Lowest) ───────────────────┐
│ 1. Royal Flush     - A♠ K♠ Q♠ J♠ 10♠                 │
│ 2. Straight Flush  - 9♥ 8♥ 7♥ 6♥ 5♥                  │
│ 3. Four of a Kind  - K♣ K♦ K♥ K♠ 3♦                  │
│ 4. Full House      - Q♠ Q♥ Q♦ 7♣ 7♠                  │
│ 5. Flush           - A♦ J♦ 9♦ 5♦ 3♦                  │
│ 6. Straight        - 10♠ 9♥ 8♦ 7♣ 6♠                 │
│ 7. Three of a Kind - 8♥ 8♠ 8♦ K♣ 4♥                  │
│ 8. Two Pair        - A♠ A♦ 5♣ 5♠ K♥                  │
│ 9. One Pair        - 10♥ 10♣ A♠ 5♦ 4♣                │
│ 10. High Card      - A♣ Q♦ 10♠ 5♥ 3♠                 │
└────────────────────────────────────────────────────────┘
)" << std::endl;
}