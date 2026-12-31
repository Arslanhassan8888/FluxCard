#include "ConsoleUI.h"
#include "GameRules.h"
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Defines the internal width of each displayed card.
static constexpr size_t CARD_WIDTH = 12;

// Defines reusable colours for the console interface.
static const string UI_CYAN = "\x1b[38;2;96;213;239m";
static const string UI_GREEN = "\x1b[38;2;83;219;135m";
static const string UI_RED = "\x1b[38;2;245;118;118m";
static const string UI_YELLOW = "\x1b[38;2;234;203;89m";
static const string UI_PURPLE = "\x1b[38;2;178;154;245m";
static const string UI_GREY = "\x1b[38;2;170;170;170m";

/**
 * @brief Enables virtual terminal colour processing on Windows.
 * @return True if colour support is enabled, otherwise false.
 */
static bool enable_console_colours()
{
#ifdef _WIN32

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD mode = 0;

    if (console == INVALID_HANDLE_VALUE ||
        console == nullptr ||
        !GetConsoleMode(console, &mode))
    {
        return false;
    }

    return SetConsoleMode(
        console,
        mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
    ) != 0;

#else

    return false;

#endif
}

/**
 * @brief Applies an ANSI colour and restores default formatting.
 * @param text Text to be displayed.
 * @param colour ANSI colour escape sequence.
 * @return Coloured text or plain text if colours are unavailable.
 */
static string colour_text(const string& text,
    const string& colour)
{
    static const bool coloursEnabled =
        enable_console_colours();

    if (!coloursEnabled)
    {
        return text;
    }

    return colour + text + "\x1b[0m";
}

/**
 * @brief Displays a stage heading in cyan.
 * @param message Heading text to display.
 */
void display_heading(const string& message)
{
    cout << colour_text(message, UI_CYAN) << endl;
}

/**
 * @brief Displays a player victory message in green.
 * @param message Victory message to display.
 */
void display_victory(const string& message)
{
    cout << colour_text(message, UI_GREEN) << endl;
}

/**
 * @brief Displays a player defeat message in red.
 * @param message Defeat message to display.
 */
void display_defeat(const string& message)
{
    cout << colour_text(message, UI_RED) << endl;
}

/**
 * @brief Displays a draw message in yellow.
 * @param message Draw message to display.
 */
void display_draw(const string& message)
{
    cout << colour_text(message, UI_YELLOW) << endl;
}
/**
 * @brief Determines the display colour of a planetary suit.
 * @param planet Name of the planet.
 * @return Corresponding ANSI colour escape sequence.
 */
static string get_planet_colour(const string& planet)
{
    if (planet == "Mercury")
    {
        return "\x1b[38;2;192;192;192m";
    }

    if (planet == "Venus")
    {
        return "\x1b[38;2;234;203;89m";
    }

    if (planet == "Mars")
    {
        return "\x1b[38;2;245;118;118m";
    }

    if (planet == "Jupiter")
    {
        return "\x1b[38;2;245;155;70m";
    }

    if (planet == "Saturn")
    {
        return "\x1b[38;2;178;154;245m";
    }

    return "\x1b[37m";
}

/**
 * @brief Determines the display colour of a card's charge.
 * @param positive True for positive charge, false for negative charge.
 * @return Green or red ANSI colour escape sequence.
 */
static string get_charge_colour(bool positive)
{
    return positive
        ? "\x1b[38;2;83;219;135m"
        : "\x1b[38;2;245;118;118m";
}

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
 * @brief Constructs the individual coloured text rows of a card.
 * @param card Constant reference to the card.
 * @return A vector containing the formatted card rows.
 */
static vector<string> build_card_rows(const Card& card)
{
    vector<string> rows;

    string planet = card.getSuit();

    string planetColour = get_planet_colour(planet);
    string chargeColour = get_charge_colour(card.getCharge());

    for (char& letter : planet)
    {
        letter = static_cast<char>(
            toupper(static_cast<unsigned char>(letter)));
    }

    string chargeSymbol = card.getCharge() ? "+" : "-";

    string numericValue = to_string(
        get_card_value(card.getValue()));

    string border = "+" + string(CARD_WIDTH, '-') + "+";

    rows.push_back(colour_text(border, planetColour));

    rows.push_back(
        colour_text("| " + string(1, card.getValue())
            + "        ", planetColour)
        + colour_text(chargeSymbol, chargeColour)
        + colour_text(" |", planetColour)
    );

    rows.push_back(colour_text(
        "|" + string(CARD_WIDTH, ' ') + "|", planetColour));

    rows.push_back(colour_text(
        "|" + centre_text(numericValue, CARD_WIDTH) + "|",
        planetColour));

    rows.push_back(colour_text(
        "|" + string(CARD_WIDTH, ' ') + "|", planetColour));

    rows.push_back(colour_text(
        "|" + centre_text(planet, CARD_WIDTH) + "|",
        planetColour));

    rows.push_back(colour_text(
        "|" + string(CARD_WIDTH, ' ') + "|", planetColour));

    rows.push_back(colour_text(border, planetColour));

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
        // Display contrasting feedback for invalid card selections.
        cout << colour_text(
            "Select a card (1-" + to_string(player.getHandSize()) + "): ",
            UI_YELLOW);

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
        cout << colour_text(
            "Invalid selection. Please try again.", UI_RED) << endl;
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
 * @brief Displays tactical information for the current round.
 * @param roundNumber Current round number.
 */
void display_played_cards(const Player& human,
    const Card& humanCard, const Card& computerCard)
{
    // Reuse the existing card rendering function.
    vector<string> humanRows = build_card_rows(humanCard);
    vector<string> computerRows = build_card_rows(computerCard);

    // Determine the display width required by the player's name.
    const size_t cardWidth = CARD_WIDTH + 2;
    size_t columnWidth = cardWidth;

    if (human.getName().length() > columnWidth)
    {
        columnWidth = human.getName().length();
    }

    // Calculate padding to keep the card horizontally centred.
    size_t leftPadding = (columnWidth - cardWidth) / 2;
    size_t rightPadding = columnWidth - cardWidth - leftPadding;

    cout << endl;
    display_heading("Played cards");
    cout << endl;

    cout << colour_text(
        centre_text(human.getName(), columnWidth), UI_CYAN);

    cout << "        ";

    cout << colour_text(
        centre_text("Computer", cardWidth), UI_PURPLE) << endl;

    // Display corresponding rows of both played cards.
    for (size_t row = 0; row < humanRows.size(); row++)
    {
        cout << string(leftPadding, ' ')
            << humanRows[row]
            << string(rightPadding, ' ');

        if (row == 3)
        {
            cout << colour_text("   VS   ", UI_GREY);
        }
        else
        {
            cout << "        ";
        }

        cout << computerRows[row] << endl;
    }
}

/**
 * @brief Displays the current scores horizontally.
 * @param human Constant reference to the human player.
 * @param computer Constant reference to the computer player.
 */
void display_scores(const Player& human, const Player& computer)
{
    cout << endl;

    cout << colour_text(
        human.getName() + ": ", UI_CYAN)
        << human.getScore();

    cout << colour_text("    |    ", UI_GREY);

    cout << colour_text(
        computer.getName() + ": ", UI_PURPLE)
        << computer.getScore() << endl;
}

/**
 * @brief Displays both played cards side by side.
 * @param human Constant reference to the human player.
 * @param humanCard Card selected by the human player.
 * @param computerCard Card selected by the computer player.
 */
void display_round_info(int roundNumber)
{
    // Determine whether the current round is odd or even.
    bool evenRound = roundNumber % 2 == 0;

    // Construct the round heading according to its parity.
    string roundTitle = "ROUND " + to_string(roundNumber)
        + (evenRound ? " - EVEN" : " - ODD");

    cout << endl;

    cout << colour_text(roundTitle, UI_CYAN) << endl;

    cout << endl;

    // Display the applicable round adjustment.
    cout << colour_text("Value adjustment: ", UI_GREY);

    cout << colour_text(
        evenRound ? "+1" : "-1",
        evenRound ? UI_GREEN : UI_RED) << endl;

    // Display the preferred charge for resolving ties.
    cout << colour_text("Preferred charge in a tie: ", UI_GREY);

    cout << colour_text(
        evenRound ? "Positive (+)" : "Negative (-)",
        evenRound ? UI_GREEN : UI_RED) << endl;

    cout << endl;

    // Warn the player about cards that become invalid after adjustment.
    cout << colour_text(
        evenRound
        ? "Avoid playing E cards during this round."
        : "Avoid playing A cards during this round.",
        UI_YELLOW) << endl;
}
/**
 * @brief Displays the Flux Deck title and welcome screen.
 */
void display_welcome()
{
    cout << endl;

    cout << colour_text(
        "       F L U X   D E C K", UI_CYAN) << endl;

    cout << endl;

    cout << colour_text(
        "    A Tactical Planetary Game", UI_PURPLE) << endl;

    cout << endl;
}

/**
 * @brief Displays a personalised greeting and the winning condition.
 * @param playerName Name of the human player.
 * @param winningScore Minimum score required to win the game.
 */
void display_greeting(const string& playerName, int winningScore)
{
    cout << endl;

    cout << colour_text(
        "Welcome, " + playerName + "!", UI_GREEN) << endl;

    cout << colour_text(
        "Can you defeat the computer?", UI_GREY) << endl;

    cout << endl;

    cout << colour_text(
        "Reach " + to_string(winningScore)
        + " points with the lead to win.",
        UI_YELLOW) << endl;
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
        cout << colour_text("Enter your name: ", UI_YELLOW);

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
            cout << colour_text("Please enter a valid name.", UI_RED) << endl;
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

/**
 * @brief Displays the main menu and validates the user's selection.
 * @return 1 to play, 2 to exit, or 0 if input is unavailable.
 */
    int select_main_menu()
    {
        string choice;

        cout << endl;
        display_heading("MAIN MENU");

        cout << endl;

        cout << colour_text("[1] Play Game", UI_GREEN) << endl;
        cout << colour_text("[2] Exit Game", UI_RED) << endl;

        cout << endl;

        while (true)
        {
            cout << colour_text("Select an option (1-2): ", UI_YELLOW);

            if (!getline(cin, choice))
            {
                return 0;
            }
            if (choice == "1")
            {
                return 1;
            }
            if (choice == "2")
            {
                return 2;
            }

            cout << colour_text("Invalid option. Please try again.", UI_RED) << endl;
        }


}