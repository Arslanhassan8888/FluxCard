// Main entry point of the Flux Deck application.

#include "Game.h"
#include <iostream>
#include <crtdbg.h>

using namespace std;

/**
 * @brief Creates and starts the Flux Deck application.
 * @return 0 upon successful program termination.
 */
int main()
{
    {
        // Create the game object and initialise gameplay.
        Game game;
        game.start();
    }

#ifdef _DEBUG

    cout << endl;
    cout << "Memory management verification" << endl;

    if (_CrtDumpMemoryLeaks())
    {
        cout << "Outstanding memory allocations detected." << endl;
    }
    else
    {
        cout << "No memory leaks detected." << endl;
    }

#endif

    return 0;
}