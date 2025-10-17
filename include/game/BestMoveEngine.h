#pragma once

#include "Game.h"
#include "WinningProbabilities.h"
#include "Potential.h"
#include "Strength.h"
#include "PlayerId.h"
#include "TableCards.h"
#include "Hand.h"
#include <memory>
#include <string>

/**
 * @brief Represents the possible actions a player can take in a poker game.
 */
enum class Action {
    FOLD,
    CHECK,
    CALL,
    RAISE,
    ALL_IN
};

/**
 * @brief Contains the recommendation for the best move along with supporting analysis.
 */
struct MoveRecommendation {
    Action action;
    int raiseAmount;  // Only relevant if action is RAISE
    double confidence;  // 0.0 to 1.0, how confident we are in this decision
    std::string reasoning;  // Human-readable explanation of the decision
    double expectedValue;  // Expected value of this action
    double winProbability;  // Probability of winning the hand
    double potOdds;  // Current pot odds
};

/**
 * @brief Analyzes game state and determines the best move for a given player.
 * 
 * This class implements a comprehensive poker decision engine that considers:
 * - Hand strength and potential
 * - Win probabilities via Monte Carlo simulation
 * - Pot odds and expected value calculations
 * - Opponent modeling and betting patterns
 * - Position and game theory optimal play
 */
class BestMoveEngine {
public:
    /**
     * @brief Constructs a BestMoveEngine with configurable parameters.
     * 
     * @param monteCarloSamples Number of simulations for win probability calculation
     * @param aggressionFactor How aggressive the engine should be (0.0 = passive, 1.0 = aggressive)
     */
    BestMoveEngine(int monteCarloSamples = 10000, double aggressionFactor = 0.5);

    /**
     * @brief Analyzes the current game state and returns the best move recommendation.
     * 
     * @param game The current game state
     * @param playerId The player for whom to determine the best move
     * @return MoveRecommendation containing the optimal action and analysis
     */
    MoveRecommendation getBestMove(const Game& game, PlayerId playerId) const;

    /**
     * @brief Calculates win probabilities using Monte Carlo simulation.
     * 
     * @param tableCards The current board cards
     * @param holeCards The player's hole cards  
     * @param numOpponents Number of opponents still in the hand
     * @return WinningProbabilities object with calculated odds
     */
    WinningProbabilities calculateWinProbabilities(const TableCards& tableCards, 
                                                 const std::vector<Card>& holeCards,
                                                 int numOpponents) const;

    /**
     * @brief Calculates hand potential (odds of improving).
     * 
     * @param tableCards The current board cards
     * @param holeCards The player's hole cards
     * @return Potential object with improvement odds
     */
    Potential calculateHandPotential(const TableCards& tableCards,
                                   const std::vector<Card>& holeCards) const;

    /**
     * @brief Calculates the expected value of a specific action.
     * 
     * @param action The action to evaluate
     * @param betAmount The bet amount (for RAISE actions)
     * @param winProbability Probability of winning the hand
     * @param potSize Current pot size
     * @param costToCall Cost to call current bet
     * @param stackSize Player's remaining stack
     * @return Expected value of the action
     */
    double calculateExpectedValue(Action action, int betAmount, double winProbability,
                                int potSize, int costToCall, int stackSize) const;

private:
    int m_monteCarloSamples;
    double m_aggressionFactor;

    /**
     * @brief Determines if folding is the optimal action.
     */
    bool shouldFold(double winProbability, double potOdds, int costToCall, int stackSize) const;

    /**
     * @brief Determines optimal bet sizing for raises.
     */
    int calculateOptimalRaiseSize(int potSize, double winProbability, 
                                int stackSize, double aggressionLevel) const;

    /**
     * @brief Calculates current pot odds.
     */
    double calculatePotOdds(int potSize, int costToCall) const;

    /**
     * @brief Evaluates hand strength relative to board texture.
     */
    double evaluateHandStrength(const Strength& handStrength, const TableCards& tableCards) const;

    /**
     * @brief Determines aggression level based on position and game state.
     */
    double calculateAggressionLevel(const Game& game, PlayerId playerId) const;

    /**
     * @brief Generates human-readable reasoning for the decision.
     */
    std::string generateReasoning(const MoveRecommendation& recommendation,
                                const Strength& handStrength,
                                const TableCards& tableCards) const;

    /**
     * @brief Finds the best 5-card hand from a set of available cards.
     */
    Hand findBestHand(const std::vector<Card>& availableCards) const;
};

/**
 * @brief Utility function to convert Action enum to string.
 */
std::string actionToString(Action action);

/**
 * @brief Utility function to convert Rank enum to readable string.
 */
std::string rankToString(Rank rank);