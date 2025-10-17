#include "Command.h"
#include "Context.h"
#include "Shell.h"
#include <iostream>
#include <memory>

using namespace cli;

void main_loop() {
    Context context;
    Shell shell;
    
    // Display welcome message once at startup
    shell.refresh();
    
    while (!context.shouldExit) {
        try {
            // Display prompt with current game info
            shell.displayPrompt(context.currentGameId);
            
            // Get and execute user command
            auto command = shell.getUserCommand();
            if (command) {
                command->run(context);
            }
            // If command is null (empty input or unknown command), just continue
            
        } catch (const std::exception& e) {
            std::cout << "❌ Error: " << e.what() << std::endl;
        } catch (...) {
            std::cout << "❌ An unexpected error occurred." << std::endl;
        }
    }
}

int main() { 
    try {
        main_loop(); 
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
