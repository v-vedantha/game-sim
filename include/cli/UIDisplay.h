#pragma once

#include <string>
#include <vector>
#include <map>

namespace cli {

/**
 * @brief Utilities for displaying poker game elements in a nice ASCII format
 */
class UIDisplay {
public:
    /**
     * @brief Represents a playing card for display purposes
     */
    struct Card {
        std::string rank;  // "2", "3", ..., "J", "Q", "K", "A"
        std::string suit;  // "♠", "♥", "♦", "♣"
        bool isHidden;     // For face-down cards
        
        Card(const std::string& r = "", const std::string& s = "", bool hidden = false) 
            : rank(r), suit(s), isHidden(hidden) {}
    };

    /**
     * @brief Represents a player's status for display
     */
    struct PlayerStatus {
        std::string name;
        int chips;
        int currentBet;
        bool isActive;
        bool isDealer;
        bool isSmallBlind;
        bool isBigBlind;
        bool hasFolded;
        std::vector<Card> holeCards;
        
        PlayerStatus(const std::string& n = "", int c = 0) 
            : name(n), chips(c), currentBet(0), isActive(false), 
              isDealer(false), isSmallBlind(false), isBigBlind(false), hasFolded(false) {}
    };

    /**
     * @brief Displays a single card in ASCII art
     */
    static std::vector<std::string> displayCard(const Card& card);

    /**
     * @brief Displays multiple cards side by side
     */
    static std::vector<std::string> displayCards(const std::vector<Card>& cards);

    /**
     * @brief Displays the community cards (flop, turn, river)
     */
    static void displayCommunityCards(const std::vector<Card>& communityCards);

    /**
     * @brief Displays all players around the table
     */
    static void displayPlayersTable(const std::vector<PlayerStatus>& players, 
                                  const std::string& currentPlayer = "");

    /**
     * @brief Displays the current pot information
     */
    static void displayPot(int mainPot, const std::vector<int>& sidePots = {});

    /**
     * @brief Displays betting action history for current round
     */
    static void displayBettingAction(const std::vector<std::string>& actions);

    /**
     * @brief Displays the current game phase (preflop, flop, turn, river)
     */
    static void displayGamePhase(const std::string& phase);

    /**
     * @brief Displays your hole cards prominently
     */
    static void displayYourCards(const std::vector<Card>& holeCards);

    /**
     * @brief Displays available actions for the current player
     */
    static void displayAvailableActions(const std::vector<std::string>& actions, 
                                      int currentBet, int yourChips);

    /**
     * @brief Displays a complete game table view
     */
    static void displayFullTable(const std::vector<PlayerStatus>& players,
                               const std::vector<Card>& communityCards,
                               int pot,
                               const std::string& phase,
                               const std::string& currentPlayer);

    /**
     * @brief Creates a decorative separator line
     */
    static void displaySeparator(const std::string& title = "");

    /**
     * @brief Displays hand rankings reference
     */
    static void displayHandRankings();

private:
    /**
     * @brief Gets the appropriate suit symbol with color
     */
    static std::string getSuitSymbol(const std::string& suit);

    /**
     * @brief Gets ANSI color code for card suit
     */
    static std::string getSuitColor(const std::string& suit);

    /**
     * @brief Resets ANSI color formatting
     */
    static const std::string RESET_COLOR;
};

} // namespace cli