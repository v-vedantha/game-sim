#include "BestMoveEngine.h"
#include "Game.h"
#include "TestUtils.h"
#include <gtest/gtest.h>
#include <memory>
#include <random>

class BestMoveEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        rng.seed(42);  // Fixed seed for reproducible tests
        
        // Create players
        players = {PlayerId("player1"), PlayerId("player2"), PlayerId("player3")};
        
        // Set initial chip stacks
        auto chipStacks = std::make_unique<std::unordered_map<PlayerId, int>>();
        chipStacks->emplace(PlayerId("player1"), 1000);
        chipStacks->emplace(PlayerId("player2"), 1000);
        chipStacks->emplace(PlayerId("player3"), 1000);
        
        game = std::make_unique<Game>(players, std::move(chipStacks), rng);
        engine = std::make_unique<BestMoveEngine>(1000, 0.5);  // Fewer samples for faster tests
    }

    std::mt19937 rng;
    std::vector<PlayerId> players;
    std::unique_ptr<Game> game;
    std::unique_ptr<BestMoveEngine> engine;
};

TEST_F(BestMoveEngineTest, CanGetRecommendation) {
    PlayerId testPlayer = PlayerId("player1");
    
    MoveRecommendation recommendation = engine->getBestMove(*game, testPlayer);
    
    // Should return a valid action
    EXPECT_TRUE(recommendation.action == Action::FOLD ||
                recommendation.action == Action::CHECK ||
                recommendation.action == Action::CALL ||
                recommendation.action == Action::RAISE ||
                recommendation.action == Action::ALL_IN);
    
    // Win probability should be between 0 and 1
    EXPECT_GE(recommendation.winProbability, 0.0);
    EXPECT_LE(recommendation.winProbability, 1.0);
    
    // Confidence should be between 0 and 1
    EXPECT_GE(recommendation.confidence, 0.0);
    EXPECT_LE(recommendation.confidence, 1.0);
    
    // Should have some reasoning
    EXPECT_FALSE(recommendation.reasoning.empty());
}

TEST_F(BestMoveEngineTest, PreflopRecommendation) {
    PlayerId testPlayer = PlayerId("player1");
    
    // Should be on preflop initially
    EXPECT_EQ(game->getCurrentStreet(), Street::PREFLOP);
    
    MoveRecommendation recommendation = engine->getBestMove(*game, testPlayer);
    
    // On preflop with no cost to call, should either check or raise (not fold)
    if (game->getCostToCall(testPlayer) == 0) {
        EXPECT_TRUE(recommendation.action == Action::CHECK || 
                    recommendation.action == Action::RAISE);
    }
    
    std::cout << "Preflop recommendation: " << actionToString(recommendation.action) 
              << " (Win prob: " << recommendation.winProbability << ")" << std::endl;
}

TEST_F(BestMoveEngineTest, StackSizeConsideration) {
    PlayerId testPlayer = PlayerId("player1");
    
    // Test with different aggression levels
    BestMoveEngine aggressiveEngine(1000, 0.9);
    BestMoveEngine passiveEngine(1000, 0.1);
    
    MoveRecommendation aggressiveRec = aggressiveEngine.getBestMove(*game, testPlayer);
    MoveRecommendation passiveRec = passiveEngine.getBestMove(*game, testPlayer);
    
    std::cout << "Aggressive engine: " << actionToString(aggressiveRec.action) << std::endl;
    std::cout << "Passive engine: " << actionToString(passiveRec.action) << std::endl;
    
    // Both should be valid recommendations
    EXPECT_GE(aggressiveRec.winProbability, 0.0);
    EXPECT_LE(aggressiveRec.winProbability, 1.0);
    EXPECT_GE(passiveRec.winProbability, 0.0);
    EXPECT_LE(passiveRec.winProbability, 1.0);
}

TEST_F(BestMoveEngineTest, ActionToStringConverter) {
    EXPECT_EQ(actionToString(Action::FOLD), "FOLD");
    EXPECT_EQ(actionToString(Action::CHECK), "CHECK");
    EXPECT_EQ(actionToString(Action::CALL), "CALL");
    EXPECT_EQ(actionToString(Action::RAISE), "RAISE");
    EXPECT_EQ(actionToString(Action::ALL_IN), "ALL_IN");
}

TEST_F(BestMoveEngineTest, RankToStringConverter) {
    EXPECT_EQ(rankToString(Rank::HIGH_CARD), "High Card");
    EXPECT_EQ(rankToString(Rank::PAIR), "Pair");
    EXPECT_EQ(rankToString(Rank::STRAIGHT_FLUSH), "Straight Flush");
}

TEST_F(BestMoveEngineTest, ExpectedValueCalculation) {
    double winProb = 0.6;
    int potSize = 100;
    int costToCall = 20;
    int stackSize = 500;
    
    // Test different actions
    double foldEV = engine->calculateExpectedValue(Action::FOLD, 0, winProb, potSize, costToCall, stackSize);
    double callEV = engine->calculateExpectedValue(Action::CALL, 0, winProb, potSize, costToCall, stackSize);
    double checkEV = engine->calculateExpectedValue(Action::CHECK, 0, winProb, potSize, costToCall, stackSize);
    
    // Fold EV should be 0
    EXPECT_EQ(foldEV, 0.0);
    
    // Check EV should be positive with good win rate
    EXPECT_GT(checkEV, 0.0);
    
    // Call EV calculation should be reasonable
    double expectedCallEV = winProb * (potSize + costToCall) - costToCall;
    EXPECT_EQ(callEV, expectedCallEV);
}