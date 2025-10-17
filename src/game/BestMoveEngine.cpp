#include "BestMoveEngine.h"
#include "Combinations.h"
#include "Hand.h"
#include "Deck.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <stdexcept>

BestMoveEngine::BestMoveEngine(int monteCarloSamples, double aggressionFactor)
    : m_monteCarloSamples(monteCarloSamples), m_aggressionFactor(aggressionFactor) {
}

MoveRecommendation BestMoveEngine::getBestMove(const Game& game, PlayerId playerId) const {
    // Get current game state information
    const TableCards& tableCards = game.getTableCards();
    std::vector<Card> holeCards = tableCards.getHoleCards(playerId);
    int potSize = game.getPotSize();
    int stackSize = game.stack(playerId);
    int costToCall = game.getCostToCall(playerId);
    int numOpponents = game.getNumActiveOpponents(playerId);
    
    // Calculate hand strength - need to combine hole cards with board cards
    std::vector<Card> allCards = holeCards;
    std::vector<Card> boardCards = tableCards.getBoardCards();
    allCards.insert(allCards.end(), boardCards.begin(), boardCards.end());
    
    Strength handStrength;
    if (allCards.size() >= 5) {
        // Find best 5-card hand from available cards
        Hand currentHand = findBestHand(allCards);
        handStrength = currentHand.evaluate();
    } else {
        // Not enough cards yet - use a default weak strength
        handStrength = Strength();
    }
    
    // Calculate win probability using existing Monte Carlo simulation
    std::mt19937 rng(std::random_device{}());
    WinningProbabilities winProbs = tableCards.winningProbabilities(rng);
    double winProbability = winProbs.getProbabilityOfWinning(playerId);
    
    // Calculate hand potential for draws (if not on river)
    Potential potential(std::make_unique<std::map<Rank, double>>());
    if (game.getCurrentStreet() != Street::RIVER && holeCards.size() == 2) {
        // Use existing potential calculation if possible
        // For now, create a simple potential estimate
        auto potentialMap = std::make_unique<std::map<Rank, double>>();
        potentialMap->emplace(handStrength.rank, 1.0);
        potential = Potential(std::move(potentialMap));
    }
    
    // Calculate pot odds
    double potOdds = calculatePotOdds(potSize, costToCall);
    
    // Determine aggression level based on position and game state  
    double aggressionLevel = calculateAggressionLevel(game, playerId);
    
    MoveRecommendation recommendation;
    recommendation.winProbability = winProbability;
    recommendation.potOdds = potOdds;
    
    // Decision tree based on hand strength and pot odds
    if (shouldFold(winProbability, potOdds, costToCall, stackSize)) {
        recommendation.action = Action::FOLD;
        recommendation.raiseAmount = 0;
        recommendation.confidence = 0.8;
        recommendation.expectedValue = -costToCall;
    }
    else if (costToCall == 0) {
        // No cost to see next card - check or bet for value
        if (winProbability > 0.6 && aggressionLevel > 0.5) {
            recommendation.action = Action::RAISE;
            recommendation.raiseAmount = calculateOptimalRaiseSize(potSize, winProbability, stackSize, aggressionLevel);
            recommendation.confidence = 0.7;
        } else {
            recommendation.action = Action::CHECK;
            recommendation.raiseAmount = 0;
            recommendation.confidence = 0.6;
        }
    }
    else {
        // There's a bet to call
        double callEV = calculateExpectedValue(Action::CALL, 0, winProbability, potSize, costToCall, stackSize);
        
        if (winProbability > 0.65 || (winProbability > 0.45 && potOdds < winProbability)) {
            // Strong hand or good pot odds - consider raising
            if (winProbability > 0.7 && stackSize > costToCall * 3) {
                recommendation.action = Action::RAISE;
                recommendation.raiseAmount = calculateOptimalRaiseSize(potSize, winProbability, stackSize, aggressionLevel);
                recommendation.confidence = 0.8;
            } else {
                recommendation.action = Action::CALL;
                recommendation.raiseAmount = 0;
                recommendation.confidence = 0.7;
            }
        }
        else if (winProbability > potOdds) {
            // Marginally profitable call
            recommendation.action = Action::CALL;
            recommendation.raiseAmount = 0;
            recommendation.confidence = 0.5;
        }
        else {
            // Unprofitable - fold
            recommendation.action = Action::FOLD;
            recommendation.raiseAmount = 0;
            recommendation.confidence = 0.8;
        }
    }
    
    // Calculate expected value for the recommended action
    recommendation.expectedValue = calculateExpectedValue(
        recommendation.action, recommendation.raiseAmount, 
        winProbability, potSize, costToCall, stackSize);
    
    // Generate human-readable reasoning
    recommendation.reasoning = generateReasoning(recommendation, handStrength, tableCards);
    
    return recommendation;
}

WinningProbabilities BestMoveEngine::calculateWinProbabilities(const TableCards& tableCards, 
                                                             const std::vector<Card>& holeCards,
                                                             int numOpponents) const {
    WinningProbabilitiesBuilder builder({PlayerId(0)}); // Simplified for single player analysis
    
    std::mt19937 rng(std::random_device{}());
    
    // Create a deck and remove known cards
    Deck simulationDeck;
    simulationDeck.shuffle(rng);
    
    // Remove hole cards and board cards from deck
    std::vector<Card> knownCards = holeCards;
    std::vector<Card> boardCards = tableCards.getAllCards();
    knownCards.insert(knownCards.end(), boardCards.begin(), boardCards.end());
    
    for (const Card& card : knownCards) {
        simulationDeck.removeCard(card);
    }
    
    int wins = 0;
    
    for (int i = 0; i < m_monteCarloSamples; i++) {
        // Create a fresh deck for this simulation
        Deck simDeck = simulationDeck;
        simDeck.shuffle(rng);
        
        // Complete the board if needed
        TableCards simBoard = tableCards;
        while (simBoard.getAllCards().size() < 5) {
            simBoard.addCard(simDeck.dealCard());
        }
        
        // Create our hand
        Hand ourHand(holeCards, simBoard.getAllCards());
        Strength ourStrength = ourHand.strength();
        
        // Simulate opponent hands
        bool weWin = true;
        for (int j = 0; j < numOpponents; j++) {
            std::vector<Card> oppHoleCards = {simDeck.dealCard(), simDeck.dealCard()};
            Hand oppHand(oppHoleCards, simBoard.getAllCards());
            Strength oppStrength = oppHand.strength();
            
            if (oppStrength > ourStrength) {
                weWin = false;
                break;
            }
        }
        
        if (weWin) {
            wins++;
        }
    }
    
    double winProbability = static_cast<double>(wins) / m_monteCarloSamples;
    
    auto probMap = std::make_unique<std::unordered_map<PlayerId, double>>();
    probMap->emplace(PlayerId(0), winProbability);
    
    return WinningProbabilities(std::move(probMap));
}

Potential BestMoveEngine::calculateHandPotential(const TableCards& tableCards,
                                               const std::vector<Card>& holeCards) const {
    PotentialBuilder builder;
    std::mt19937 rng(std::random_device{}());
    
    // Create deck and remove known cards
    Deck simulationDeck;
    std::vector<Card> knownCards = holeCards;
    std::vector<Card> boardCards = tableCards.getAllCards();
    knownCards.insert(knownCards.end(), boardCards.begin(), boardCards.end());
    
    for (const Card& card : knownCards) {
        simulationDeck.removeCard(card);
    }
    
    int simulations = std::min(1000, m_monteCarloSamples / 10); // Fewer sims for potential
    
    for (int i = 0; i < simulations; i++) {
        Deck simDeck = simulationDeck;
        simDeck.shuffle(rng);
        
        // Complete the board
        TableCards simBoard = tableCards;
        while (simBoard.getAllCards().size() < 5) {
            simBoard.addCard(simDeck.dealCard());
        }
        
        Hand finalHand(holeCards, simBoard.getAllCards());
        builder.addRunout(finalHand.strength().rank);
    }
    
    return builder.buildPotential();
}

double BestMoveEngine::calculateExpectedValue(Action action, int betAmount, double winProbability,
                                            int potSize, int costToCall, int stackSize) const {
    switch (action) {
        case Action::FOLD:
            return 0.0;  // No loss beyond what's already invested
            
        case Action::CHECK:
            return winProbability * potSize;  // Win pot with no additional investment
            
        case Action::CALL:
            return winProbability * (potSize + costToCall) - costToCall;
            
        case Action::RAISE: {
            // Simplified EV calculation for raises
            double foldEquity = 0.3;  // Assume 30% fold equity
            double totalInvestment = costToCall + betAmount;
            double potIfCalled = potSize + totalInvestment * 2;  // Assume opponent calls
            
            return foldEquity * potSize + 
                   (1 - foldEquity) * (winProbability * potIfCalled - totalInvestment);
        }
        
        case Action::ALL_IN: {
            double totalInvestment = stackSize;
            double potIfCalled = potSize + totalInvestment * 2;
            double foldEquity = 0.4;  // Higher fold equity for all-in
            
            return foldEquity * potSize + 
                   (1 - foldEquity) * (winProbability * potIfCalled - totalInvestment);
        }
    }
    
    return 0.0;
}

bool BestMoveEngine::shouldFold(double winProbability, double potOdds, int costToCall, int stackSize) const {
    // Fold if win probability is significantly lower than pot odds
    if (winProbability < potOdds * 0.8) {
        return true;
    }
    
    // Fold if cost is too high relative to stack
    if (costToCall > stackSize * 0.3 && winProbability < 0.4) {
        return true;
    }
    
    // Don't fold if it's a very small bet relative to pot
    return false;
}

int BestMoveEngine::calculateOptimalRaiseSize(int potSize, double winProbability, 
                                            int stackSize, double aggressionLevel) const {
    // Base raise size on pot size and hand strength
    double multiplier = 0.5 + (winProbability * aggressionLevel);
    int raiseSize = static_cast<int>(potSize * multiplier);
    
    // Ensure raise is within reasonable bounds
    raiseSize = std::max(raiseSize, potSize / 4);  // Minimum 25% pot
    raiseSize = std::min(raiseSize, stackSize);    // Can't bet more than stack
    
    return raiseSize;
}

double BestMoveEngine::calculatePotOdds(int potSize, int costToCall) const {
    if (costToCall == 0) return 0.0;
    return static_cast<double>(costToCall) / (potSize + costToCall);
}

double BestMoveEngine::evaluateHandStrength(const Strength& handStrength, const TableCards& tableCards) const {
    // Convert hand rank to relative strength (0.0 to 1.0)
    int rankValue = static_cast<int>(handStrength.rank);
    return static_cast<double>(rankValue) / 9.0;  // 9 is max rank (straight flush)
}

double BestMoveEngine::calculateAggressionLevel(const Game& game, PlayerId playerId) const {
    // Simplified aggression calculation
    // In a full implementation, this would consider:
    // - Position (later position = more aggressive)
    // - Stack sizes relative to blinds
    // - Opponent tendencies
    // - Game stage (tournament vs cash game)
    
    return m_aggressionFactor;
}

std::string BestMoveEngine::generateReasoning(const MoveRecommendation& recommendation,
                                            const Strength& handStrength,
                                            const TableCards& tableCards) const {
    std::ostringstream reasoning;
    
    reasoning << "Hand: " << rankToString(handStrength.rank) << ". ";
    reasoning << "Win probability: " << std::fixed << std::setprecision(1) 
              << (recommendation.winProbability * 100) << "%. ";
    
    switch (recommendation.action) {
        case Action::FOLD:
            reasoning << "Folding due to poor pot odds or weak hand strength.";
            break;
        case Action::CHECK:
            reasoning << "Checking to control pot size and see next card cheaply.";
            break;
        case Action::CALL:
            reasoning << "Calling with decent pot odds (need " 
                     << std::fixed << std::setprecision(1) << (recommendation.potOdds * 100) << "% to break even).";
            break;
        case Action::RAISE:
            reasoning << "Raising for value with strong hand. Bet size: " << recommendation.raiseAmount << ".";
            break;
        case Action::ALL_IN:
            reasoning << "All-in with premium hand or as strategic bluff.";
            break;
    }
    
    return reasoning.str();
}

std::string actionToString(Action action) {
    switch (action) {
        case Action::FOLD: return "FOLD";
        case Action::CHECK: return "CHECK";
        case Action::CALL: return "CALL";
        case Action::RAISE: return "RAISE";
        case Action::ALL_IN: return "ALL_IN";
        default: return "UNKNOWN";
    }
}

Hand BestMoveEngine::findBestHand(const std::vector<Card>& availableCards) const {
    if (availableCards.size() < 5) {
        throw std::runtime_error("Need at least 5 cards to make a hand");
    }
    
    if (availableCards.size() == 5) {
        return Hand(availableCards);
    }
    
    // Find best 5-card combination from available cards
    Hand bestHand(std::vector<Card>(availableCards.begin(), availableCards.begin() + 5));
    Strength bestStrength = bestHand.evaluate();
    
    // Try all possible 5-card combinations
    std::vector<bool> selector(availableCards.size());
    std::fill(selector.end() - 5, selector.end(), true);
    
    do {
        std::vector<Card> combination;
        for (int i = 0; i < availableCards.size(); i++) {
            if (selector[i]) {
                combination.push_back(availableCards[i]);
            }
        }
        
        if (combination.size() == 5) {
            Hand hand(combination);
            Strength strength = hand.evaluate();
            if (strength > bestStrength) {
                bestHand = hand;
                bestStrength = strength;
            }
        }
    } while (std::next_permutation(selector.begin(), selector.end()));
    
    return bestHand;
}

std::string rankToString(Rank rank) {
    switch (rank) {
        case Rank::HIGH_CARD: return "High Card";
        case Rank::PAIR: return "Pair";
        case Rank::TWO_PAIR: return "Two Pair";
        case Rank::THREE_OF_A_KIND: return "Three of a Kind";
        case Rank::STRAIGHT: return "Straight";
        case Rank::FLUSH: return "Flush";
        case Rank::FULL_HOUSE: return "Full House";
        case Rank::FOUR_OF_A_KIND: return "Four of a Kind";
        case Rank::STRAIGHT_FLUSH: return "Straight Flush";
        default: return "Unknown";
    }
}