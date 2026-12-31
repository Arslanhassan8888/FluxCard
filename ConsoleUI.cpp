#include "ConsoleUI.h"
#include "GameRules.h"
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Defines the internal width of each displayed card.
static constexpr size_t CARD_WIDTH = 12;

/**
 * @brief Centres text within a specified display width.
 * @param text Text to be centred.
 * @param width Available character width.
 * @return The formatted text with appropriate padding.
 */
static string centre_text(const string& text, size_t width)
{
    if (text.length() >= width)
    {
        return text.substr(0, width);
    }

    size_t leftPadding = (width - text.length()) / 2;
    size_t rightPadding = width - text.length() - leftPadding;

    return string(leftPadding, ' ') +
        text + string(rightPadding, ' ');
}

/**
 * @brief Constructs the individual text rows of a card.
 * @param card Constant reference to the card.
 * @return A vector containing the formatted card rows.
 */
static vector<string> build_card_rows(const Card& card)
{
    vector<string> rows;

    string planet = card.getSuit();

    for (char& letter : planet)
    {
        letter = static_cast<char>(
            toupper(static_cast<unsigned char>(letter)));
    }

    string chargeSymbol = card.getCharge() ? "+" : "-";
    string chargeText = card.getCharge() ? "POSITIVE" : "NEGATIVE";

    string cardHeader = string(1, card.getValue())
        + "        " + chargeSymbol;

    string numericValue = to_string(
        get_card_value(card.getValue()));

    rows.push_back("+" + string(CARD_WIDTH, '-') + "+");

    rows.push_back("|" + centre_text(cardHeader, CARD_WIDTH) + "|");

    rows.push_back("|" + string(CARD_WIDTH, ' ') + "|");

    rows.push_back("|" + centre_text(numericValue, CARD_WIDTH) + "|");

    rows.push_back("|" + string(CARD_WIDTH, ' ') + "|");

    rows.push_back("|" + centre_text(planet, CARD_WIDTH) + "|");

    rows.push_back("|" + centre_text(chargeText, CARD_WIDTH) + "|");

    rows.push_back("+" + string(CARD_WIDTH, '-') + "+");

    return rows;
}

/**
 * @brief Displays all cards held by a player.
 * @param player Constant reference to the player.
 */
void display_hand(const Player& player)
{
    cout << endl;
    cout << player.getName() << "'s hand:" << endl;
    cout << endl;

    if (player.getHandSize() == 0)
    {
        cout << "No cards available." << endl;
        return;
    }
    // Store the formatted rows of all available cards.
    vector<vector<string>> cardRows;

    // Construct each card's visual representation.
    for (int i = 0; i < player.getHandSize(); i++)
    {
        Card* card = player.getCard(i);

        cardRows.push_back(build_card_rows(*card));
    }

    // Render corresponding rows of all cards horizontally.
    for (size_t row = 0; row < cardRows.front().size(); row++)
    {

        for (size_t cardIndex = 0;
            cardIndex < cardRows.size(); cardIndex++)
        {
            cout << cardRows[cardIndex][row] << " ";
        }

        cout << endl;
    }

    // Display centred card selection numbers.
    for (int i = 0; i < player.getHandSize(); i++)
    {
        string cardNumber = "[" + to_string(i + 1) + "]";

        cout << centre_text(cardNumber, CARD_WIDTH + 2) << " ";
    }

    cout << endl;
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