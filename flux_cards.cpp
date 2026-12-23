// flux_cards.cpp : Contains the main function and game functionality.

#include <iostream>
#include <cstdlib>    // Needed for rand() and srand().
#include <ctime>      // Needed for time().
#include <vector>     // Required for storing card pointers.
#include <algorithm>  // Required for shuffling.
#include <random>     // Required for random number generation.
#include "Card.h"     // Required for the Card class.

using namespace std;

bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector<Card*>& flux_deck);
void shuffle_cards(vector<Card*>& flux_deck);
void test_shuffle(vector<Card*>& flux_deck);
void play_game(vector<Card*>& flux_deck);
int get_card_value(char card_value);

int main()
{
    // Get a different random number each time the program runs.
    srand(time(0));

    // Create a vector of pointers to Card objects.
    // Pointers allow cards to be accessed without copying the objects.
    vector<Card*> flux_deck;

    // Populate the vector with cards.
    create_deck(flux_deck);

    // Display the first five cards before shuffling.
    cout << "Before Shuffle" << endl;
    test_shuffle(flux_deck);

    // Shuffle the deck and display the first five cards again.
    shuffle_cards(flux_deck);

    cout << "After Shuffle" << endl;
    test_shuffle(flux_deck);

    // Play a single round.
    play_game(flux_deck);
}

/**
 * @brief Plays a single round between the computer and human player.
 * @param flux_deck Reference to the deck of card pointers.
 */
void play_game(vector<Card*>& flux_deck)
{
    // Select a card for each player.
    Card* computer_card = flux_deck[0];
    Card* human_card = flux_deck[1];

    // Convert card letters into numerical values.
    int computer_value = get_card_value(computer_card->getValue());
    int human_value = get_card_value(human_card->getValue());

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

int get_card_value(char the_card_value)
{
    int int_value;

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
 * @brief Creates a complete deck of 50 unique Flux Deck cards.
 * @param flux_deck Reference to the deck of card pointers.
 * @pre The deck must be empty.
 */
void create_deck(vector<Card*>& flux_deck)
{
    // Define the available card attributes.
    char values[5] = { 'A', 'B', 'C', 'D', 'E' };

    string suits[5] = {
        "Mercury", "Venus", "Mars", "Jupiter", "Saturn"
    };

    bool charges[2] = { true, false };

    // Generate every possible combination of card attributes.
    for (int suitIndex = 0; suitIndex < 5; suitIndex++)
    {
        for (int valueIndex = 0; valueIndex < 5; valueIndex++)
        {
            for (int chargeIndex = 0; chargeIndex < 2; chargeIndex++)
            {
                // Allocate a new Card object on the heap.
                Card* theCard = new Card(
                    values[valueIndex],
                    suits[suitIndex],
                    charges[chargeIndex]
                );

                // Add the card pointer to the deck.
                flux_deck.push_back(theCard);
            }
        }
    }
}

/**
 * @brief Displays the first five cards in the deck for testing.
 * @param flux_deck Reference to the deck of card pointers.
 */
void test_shuffle(vector<Card*>& flux_deck)
{
    // Display the attributes of the first five cards.
    for (int i = 0; i < 5; i++)
    {
        cout << flux_deck[i]->getValue()
            << " of " << flux_deck[i]->getSuit()
            << " with a " << flux_deck[i]->getCharge()
            << " charge" << endl;
    }
}

/**
 * @brief Randomises the order of cards in the deck.
 * @param flux_deck Reference to the deck of card pointers.
 */
void shuffle_cards(vector<Card*>& flux_deck)
{
    // Initialise a random number generator.
    random_device randomDevice;
    mt19937 generator(randomDevice());

    // Shuffle the card pointers.
    shuffle(flux_deck.begin(), flux_deck.end(), generator);
}

// Return the value for each card.
char get_value()
{
    char values[5] = { 'A', 'B', 'C', 'D', 'E' };

    int randomNum = rand() % 5;

    return values[randomNum];
}

// Return the suit for each card.
string get_suit()
{
    string suits[5] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn" };

    // Generate a random number between 0 and 4.
    int randomNum = rand() % 5;

    return suits[randomNum];
}

// Get the charge for each card.
bool get_charge(int counter)
{
    bool theCharge;

    if (counter % 2 == 0)
    {
        theCharge = true;
    }
    else
    {
        theCharge = false;
    }

    return theCharge;
}