// flux_cards.cpp : Contains the main function and game functionality.

#include <iostream>
#include "Deck.h" // Required for the Deck class.

using namespace std;

void test_shuffle(const Deck& flux_deck);
void play_game(Deck& flux_deck);
int get_card_value(char card_value);

int main()
{
    // Create a complete deck of 50 unique cards.
    Deck flux_deck;

    // Display the first five cards before shuffling.
    cout << "Before Shuffle" << endl;
    test_shuffle(flux_deck);

    // Shuffle the deck.
    flux_deck.shuffleCards();

    // Display the first five cards after shuffling.
    cout << "After Shuffle" << endl;
    test_shuffle(flux_deck);

    // Play a single round.
    play_game(flux_deck);
    // Display the number of cards remaining after the round.
    cout << endl;
    cout << "Remaining cards: " << flux_deck.getSize() << endl;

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

        cout << currentCard->getValue()
            << " of " << currentCard->getSuit()
            << " with a " << currentCard->getCharge()
            << " charge" << endl;
    }
}