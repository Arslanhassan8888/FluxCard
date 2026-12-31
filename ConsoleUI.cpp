#include "ConsoleUI.h"
#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Displays all cards held by a player.
 * @param player Constant reference to the player.
 */
void display_hand(const Player& player)
{
    cout << endl;
    cout << player.getName() << "'s hand:" << endl;

    // Iterate through the player's available cards.
    for (int i = 0; i < player.getHandSize(); i++)
    {
        Card* card = player.getCard(i);

        // Display the card number and attributes.
        cout << i + 1 << ". ";
        display_card(*card);
    }
}

/**
 * @brief Allows the player to select a card from their hand.
 * @param player Constant reference to the player.
 * @return The selected card index, or -1 if selection is unavailable.
 */

int select_card(const Player& player)
{
    // Check whether the player's hand is empty.
    if (player.getHandSize() == 0)
    {
        return -1; // No cards to select.
    }
    string choice;

    // Continue asking until a valid number is entered.
    while (true)
    {
        cout << "Select a card (1-" << player.getHandSize() << "): ";

        // Read the complete input and check for input failure.
        if (!getline(cin, choice))
        {
            return -1; // Input error.
        }

        // Compare the input against available card numbers.
        for (int i = 0; i < player.getHandSize(); i++)
        {
            if (choice == to_string(i + 1))
            {
                return i; // Return the selected card index.
            }
        }
        cout << "Invalid selection. Please try again." << endl;
    }

}

/**
 * @brief Displays the letter, planet and charge of a card.
 * @param card Constant reference to the card.
 */
void display_card(const Card& card)
{
    cout << card.getValue()
        << " of " << card.getSuit() << " (" << (card.getCharge() ? "Positive" : "Negative") << ")" << endl;
}
/**
 * @brief Displays the current scoreboard.
 */
void display_scores(const Player& human, const Player& computer)
{
    cout << endl;
    cout << "Current scores" << endl;

    cout << human.getName() << ": "
        << human.getScore() << endl;

    cout << computer.getName() << ": "
        << computer.getScore() << endl;
}

/**
 * @brief Displays the Flux Deck title and welcome screen.
 */
void display_welcome()
{
    cout << endl;
    cout << "     [ A + ] [ D - ] [ E + ]" << endl;
    cout << endl;
    cout << "       F L U X   D E C K" << endl;
    cout << endl;
    cout << "    A Tactical Planetary Game" << endl;
    cout << endl;
}

/**
 * @brief Requests and validates the player's name.
 * @return The validated name, or an empty string if input fails.
 */
string get_player_name()
{
    string playerName;

    // Continue requesting input until a valid name is entered.
    while (true)
    {
        cout << "Enter your name: ";

        // Handle unavailable input.
        if (!getline(cin, playerName))
        {
            return "";
        }

        // Locate the first character that is not whitespace.
        string::size_type first =
            playerName.find_first_not_of(" \t");

        // Reject empty names or names containing only spaces or tabs.
        if (first == string::npos)
        {
            cout << "Please enter a valid name." << endl;
            continue;
        }

        // Locate the last character that is not whitespace.
        string::size_type last =
            playerName.find_last_not_of(" \t");

        // Remove leading and trailing spaces and tabs.
        playerName = playerName.substr(first, last - first + 1);

        return playerName;
    }
}