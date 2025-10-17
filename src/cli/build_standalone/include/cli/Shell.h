#include "Command.h"
#include <iostream>
#include <string>
#include <memory>

namespace cli {
/**
 * @brief When playing the game via the CLI, the user enters input/sees game
 * state and messages through a custom shell. This class is responsible for
 * maintaining the state of this custom shell.
 */
class Shell {
public:
    /**
     * @brief Refreshes the screen. Removes any old content, and redisplays new
     * content with welcome message and prompt.
     */
    void refresh();

    /**
     * @brief Returns the user's command after parsing their input.
     */
    std::unique_ptr<Command> getUserCommand();

    /**
     * @brief Displays the welcome banner when starting the CLI.
     */
    void displayWelcome();

    /**
     * @brief Displays a formatted prompt for user input.
     */
    void displayPrompt(const std::string& gameId = "");

    /**
     * @brief Displays game state information in a formatted way.
     */
    void displayGameState(const std::string& gameInfo);

private:
    /**
     * @brief Gets a full line of input from the user (including spaces).
     */
    std::string getInputLine();
};
} // namespace cli
