// flux_cards.cpp : Contains the main function and game functionality.

#include <iostream>
#include "Deck.h"   // Required for the Deck class.
#include "Player.h" // Required for the Player class.
#include <string> // Required for string operations.


using namespace std;

void test_shuffle(const Deck& flux_deck);
void play_game(Deck& flux_deck);
int get_card_value(char card_value);
void deal_cards(Deck& flux_deck, Player& human, Player& computer);
void display_hand(const Player& player);
int select_card(const Player& player);

int main()
{
    // Create a complete deck of 50 unique cards.
    Deck flux_deck;

    // Create the human and computer players.
    Player human("Human");
    Player computer("Computer");

    // Randomise the deck before dealing cards.
    flux_deck.shuffleCards();

    // Deal five cards to each player.
    deal_cards(flux_deck, human, computer);

    // Display the human player's name.
    display_hand(human);

    // Display the number of cards held by each player.
    cout << human.getName() << " cards: " << human.getHandSize() << endl;

    cout << computer.getName() << " cards: " << computer.getHandSize() << endl;

    cout << "Remaining cards: " << flux_deck.getSize() << endl;

    // Ask the human player to select a card.
    int selectedIndex = select_card(human);
    // End the application if no valid selection is available.
    if (selectedIndex == -1)
    {
        return 0;
    }
    // Remove and retrieve the selected card.
    Card* selectedCard = human.playCard(selectedIndex);
    // Display the selected card.
    cout << endl;
    cout << "You played: "<< selectedCard->getValue()<< " of "<< selectedCard->getSuit()
        << " ("<< (selectedCard->getCharge() ? "Positive" : "Negative")<< ")" << endl;

    cout << "Remaining human cards: " << human.getHandSize() << endl;

    return 0;
}

/**
 * @brief Plays a single round between the computer and human player.
 * @param flux_deck Reference to the deck.
 */
void play_game(Deck& flux_deck)
{
    // Check that enough cards are available.
    if (flux_deck.getSize() < 2)
    {
        cout << "Not enough cards to play a round." << endl;
        return;
    }

    // Draw one card for each player.
    Card* computer_card = flux_deck.drawCard();
    Card* human_card = flux_deck.drawCard();

    // Convert card letters into numerical values.
    int computer_value = get_card_value(computer_card->getValue());
    int human_value = get_card_value(human_card->getValue());

    // Check for invalid card values.
    if (computer_value == 0 || human_value == 0)
    {
        cout << "Invalid card value." << endl;
        return;
    }

    // Compare the card values to determine the winner.
    if (computer_value > human_value)
    {
        cout << "Computer wins!";
    }
    else if (human_value > computer_value)
    {
        cout << "Human wins!";
    }
    else
    {
        cout << "A draw!";
    }
}

/**
 * @brief Converts a card letter into a numerical value.
 * @param the_card_value The letter of the card.
 * @return A value from 1 to 5, or 0 if the letter is invalid.
 */
int get_card_value(char the_card_value)
{
    // Initialise to zero to represent an invalid card letter.
    int int_value = 0;

    switch (the_card_value)
    {
    case 'A':
        int_value = 1;
        break;
    case 'B':
        int_value = 2;
        break;
    case 'C':
        int_value = 3;
        break;
    case 'D':
        int_value = 4;
        break;
    case 'E':
        int_value = 5;
        break;
    }

    return int_value;
}

/**
 * @brief Displays the deck size and up to five cards for testing.
 * @param flux_deck Reference to the deck.
 */
void test_shuffle(const Deck& flux_deck)
{
    // Display the total number of available cards.
    cout << "Total cards: " << flux_deck.getSize() << endl;

    // Display the first five available cards.
    for (int i = 0; i < 5 && i < flux_deck.getSize(); i++)
    {
        Card* currentCard = flux_deck.getCard(i);

        cout << currentCard->getValue()<< " of " << currentCard->getSuit()
            << " with a " << currentCard->getCharge()<< " charge" << endl;
    }
}

/**
 * @brief Deals five cards to each player.
 * @param flux_deck Reference to the deck.
 * @param human Reference to the human player.
 * @param computer Reference to the computer player.
 * @pre Both players must have empty hands.
 */
void deal_cards(Deck& flux_deck, Player& human, Player& computer)
{
    // Check that enough cards are available for both players.
    if (flux_deck.getSize() < 10)
    {
        cout << "Not enough cards to deal." << endl;
        return;
    }

    // Deal five cards to each player alternately.
    for (int i = 0; i < 5; i++)
    {
        human.addCard(flux_deck.drawCard());
        computer.addCard(flux_deck.drawCard());
    }
}
/**
 * @brief Displays the cards held by a player.
 * @param player Constant reference to the player.
 */
void display_hand(const Player& player)
{   
	//Display the player's name and hand size.
    cout << endl;
    cout << player.getName() << "'s hand:" << endl;

    for (int i = 0; i < player.getHandSize(); i++)
    {   
		// Retrieve the card at the current index.
        Card* card = player.getCard(i);

		// Display the card number, letter, planet and charge.
        cout << i + 1 << ". " << card->getValue()  << " of " << card->getSuit()
            << " (" << (card->getCharge() ? "Positive" : "Negative") << ")" << endl;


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
