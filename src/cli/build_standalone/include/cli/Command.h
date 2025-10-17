#pragma once
#include "Context.h"
#include <iostream>
#include <string>
#include <vector>

namespace cli {

class Command {
public:
    /**
     * @brief Runs the command with the given context.
     */
    virtual void run(Context &context) = 0;
    virtual ~Command() = default;
};

class HelpCommand : public Command {
public:
    void run(Context &context) override;
};

class CreateGameCommand : public Command {
public:
    void run(Context &context) override;
};

class JoinGameCommand : public Command {
private:
    std::string gameId;
public:
    JoinGameCommand(const std::string& id) : gameId(id) {}
    void run(Context &context) override;
};

class ListGamesCommand : public Command {
public:
    void run(Context &context) override;
};

class GameActionCommand : public Command {
private:
    std::string action;
    std::vector<std::string> args;
public:
    GameActionCommand(const std::string& act, const std::vector<std::string>& arguments) 
        : action(act), args(arguments) {}
    void run(Context &context) override;
};

class QuitCommand : public Command {
public:
    void run(Context &context) override;
};

class StatusCommand : public Command {
public:
    void run(Context &context) override;
};

class HandRankingsCommand : public Command {
public:
    void run(Context &context) override;
};

class ClearCommand : public Command {
public:
    void run(Context &context) override;
};

class DemoCommand : public Command {
public:
    void run(Context &context) override;
};

// Factory function to create commands from user input
std::unique_ptr<Command> parseCommand(const std::string& input);

} // namespace cli
