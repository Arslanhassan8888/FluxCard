// Main entry point of the Flux Deck application.

#include "Game.h"
#include "ConsoleUI.h"

/**
 * @brief Manages the application menu and gameplay.
 * @return 0 upon successful program termination.
 */
int main()
{
    while (true)
    {
        display_welcome();

        int choice = select_main_menu();

        if (choice == 1)
        {
            Game game;
            game.start();
        }
        else
        {
            display_heading("Thank you for playing Flux Deck!");
            break;
        }
    }

    return 0;
}