#include "Game.h"
#include "BestMoveEngine.h"
#include "PlayerId.h"
#include <iostream>
#include <memory>
#include <random>
#include <unordered_map>
#include <iomanip>

/**
 * @brief Demonstrates how to use the BestMoveEngine to determine optimal poker moves.
 * 
 * This example creates a simple poker game scenario and shows how the engine
 * analyzes the situation and recommends the best action.
 */
int main() {
    std::cout << "=== Best Move Engine Demo ===" << std::endl;
    
    // Set up random number generator
    std::mt19937 rng(std::random_device{}());
    
    // Create players
    std::vector<PlayerId> players = {PlayerId("player1"), PlayerId("player2"), PlayerId("player3")};
    
    // Set initial chip stacks
    auto chipStacks = std::make_unique<std::unordered_map<PlayerId, int>>();
    chipStacks->emplace(PlayerId("player1"), 1000);  // Our player
    chipStacks->emplace(PlayerId("player2"), 1000);  // Opponent 1
    chipStacks->emplace(PlayerId("player3"), 1000);  // Opponent 2
    
    // Create game
    Game game(players, std::move(chipStacks), rng);
    
    // Create the best move engine
    BestMoveEngine engine(5000, 0.6);  // 5000 Monte Carlo samples, moderate aggression
    
    PlayerId ourPlayer = PlayerId("player1");
    
    std::cout << "\n--- Game State Analysis ---" << std::endl;
    std::cout << "Players in hand: " << game.getNumActiveOpponents(ourPlayer) + 1 << std::endl;
    std::cout << "Current street: ";
    switch (game.getCurrentStreet()) {
        case Street::PREFLOP: std::cout << "PREFLOP"; break;
        case Street::FLOP: std::cout << "FLOP"; break;
        case Street::TURN: std::cout << "TURN"; break;
        case Street::RIVER: std::cout << "RIVER"; break;
        default: std::cout << "UNKNOWN"; break;
    }
    std::cout << std::endl;
    
    std::cout << "Our stack: " << game.stack(ourPlayer) << std::endl;
    std::cout << "Cost to call: " << game.getCostToCall(ourPlayer) << std::endl;
    std::cout << "Pot size: " << game.getPotSize() << std::endl;
    
    // Get the best move recommendation
    std::cout << "\n--- Move Analysis ---" << std::endl;
    MoveRecommendation recommendation = engine.getBestMove(game, ourPlayer);
    
    std::cout << "Recommended Action: " << actionToString(recommendation.action) << std::endl;
    
    if (recommendation.action == Action::RAISE) {
        std::cout << "Raise Amount: " << recommendation.raiseAmount << std::endl;
    }
    
    std::cout << "Win Probability: " << std::fixed << std::setprecision(1) 
              << (recommendation.winProbability * 100) << "%" << std::endl;
    std::cout << "Pot Odds: " << std::fixed << std::setprecision(1)
              << (recommendation.potOdds * 100) << "%" << std::endl;
    std::cout << "Expected Value: " << std::fixed << std::setprecision(2)
              << recommendation.expectedValue << std::endl;
    std::cout << "Confidence: " << std::fixed << std::setprecision(1)
              << (recommendation.confidence * 100) << "%" << std::endl;
    
    std::cout << "\nReasoning: " << recommendation.reasoning << std::endl;
    
    // Demonstrate different game scenarios
    std::cout << "\n--- Scenario Testing ---" << std::endl;
    
    // Simulate a call action and get new recommendation
    if (recommendation.action == Action::CALL || recommendation.action == Action::CHECK) {
        try {
            if (recommendation.action == Action::CALL) {
                game.call(ourPlayer);
                std::cout << "After calling, analyzing next move..." << std::endl;
            } else {
                game.check(ourPlayer);
                std::cout << "After checking, analyzing next move..." << std::endl;
            }
            
            // Continue to next street if betting round is complete
            if (game.nextIdToAct() != ourPlayer) {
                // Other players would act here, but for demo we'll skip to next street
                std::cout << "Moving to next street..." << std::endl;
                game.dealToNextStreet();
                
                // Get new recommendation for next street
                MoveRecommendation nextRecommendation = engine.getBestMove(game, ourPlayer);
                std::cout << "New recommendation: " << actionToString(nextRecommendation.action) << std::endl;
                std::cout << "New reasoning: " << nextRecommendation.reasoning << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "Error executing action: " << e.what() << std::endl;
        }
    }
    
    std::cout << "\n=== Demo Complete ===" << std::endl;
    
    return 0;
}