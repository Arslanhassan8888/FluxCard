// flux_cards.cpp : Contains the main function and game functionality.

#include <iostream>
#include "Deck.h"   // Required for the Deck class.
#include "Player.h" // Required for the Player class.
#include <string> // Required for string operations.
#include "GameRules.h" // Required for game rule calculations.


using namespace std;

void test_shuffle(const Deck& flux_deck);
void play_game(Deck& flux_deck, Player& human, Player& computer, int roundNumber);
void deal_cards(Deck& flux_deck, Player& human, Player& computer);
void display_hand(const Player& player);
int select_card(const Player& player);
void display_card(const Card& card);

int main()
{   
    // Create a complete deck of 50 unique cards.
    Deck flux_deck;

    // Create the human and computer players.
    Player human("Human");
    Player computer("Computer");

    // Shuffle the deck before dealing.
    flux_deck.shuffleCards();

    // Deal five cards to each player.
    deal_cards(flux_deck, human, computer);

    // Display the initial hand sizes and remaining deck size.
    cout << human.getName() << " cards: "
        << human.getHandSize() << endl;

    cout << computer.getName() << " cards: "
        << computer.getHandSize() << endl;

    cout << "Remaining cards: "
        << flux_deck.getSize() << endl;

    // Execute a single round.
    int roundNumber = 1;
    play_game(flux_deck, human, computer, roundNumber);

    return 0;
}

/**
 * @brief Manages a single round between the human and computer.
 * @param flux_deck Reference to the deck.
 * @param human Reference to the human player.
 * @param computer Reference to the computer player.
 * @param roundNumber Current round number.
 */
void play_game(Deck& flux_deck, Player& human, Player& computer, int roundNumber)
{ 
    // Check whether both players have available cards.
    if (human.getHandSize() == 0 || computer.getHandSize() == 0)
    {
        cout << "Not enough cards to play a round." << endl;
        return;
    }

    if (flux_deck.getSize() < 2)
    {
        cout << "Not enough replacement cards." << endl;
        return;
    }
    // Display the current round number.
    cout << endl;
    cout << "Round " << roundNumber << endl;


    // Display the human player's hand.
    display_hand(human);

    // Request a valid card selection.
    int selectedIndex = select_card(human);

    if (selectedIndex == -1)
    {
        return;
    }

    // Remove the selected card from each player's hand.
    Card* human_card = human.playCard(selectedIndex);
    // Select the computer's first available card.
    Card* computer_card = computer.playCard(0);

    // Display both played cards.
    cout << endl;

    cout << "Human played: ";
    display_card(*human_card);

    cout << "Computer played: ";
    display_card(*computer_card);

    // Convert the original card letters into numerical values.
    int computer_value = get_card_value(computer_card->getValue());
    int human_value = get_card_value(human_card->getValue());


    if (computer_value == 0 || human_value == 0)
    {
        cout << "Invalid card value." << endl;
    }
    else
    {
        // Apply the odd or even round adjustment.
        computer_value = adjust_card_value(computer_value, roundNumber);
        human_value = adjust_card_value(human_value, roundNumber);

        cout << endl;
        cout << "Stage 1 - Round adjustment" << endl;

        cout << "Human adjusted value: " << human_value << endl;
        cout << "Computer adjusted value: " << computer_value << endl;

        // Check whether either adjusted value is outside the permitted range.
        bool humanOutsideRange = human_value < 1 || human_value > 5;
        bool computerOutsideRange = computer_value < 1 || computer_value > 5;

        // Determine automatic losses or draws before further comparisons.
        if (humanOutsideRange && computerOutsideRange)
        {
            cout << "A draw! Both cards are outside the permitted range." << endl;
            cout << "Neither player receives a point." << endl;
        }
        else if (humanOutsideRange)
        {
            cout << "Computer wins automatically!" << endl;
        }
        else if (computerOutsideRange)
        {
            cout << "Human wins automatically!" << endl;
        }
        
        else
        {
            // Calculate the planetary bonus for each player.
            int humanBonus = get_planet_bonus(
                human_card->getSuit(), computer_card->getSuit());

            int computerBonus = get_planet_bonus(
                computer_card->getSuit(), human_card->getSuit());

            // Apply bonuses without modifying the original Card objects.
            human_value += humanBonus;
            computer_value += computerBonus;


            cout << endl;
            cout << "Stage 2 - Planetary comparison" << endl;

            cout << "Human planetary bonus: +" << humanBonus << endl;
            cout << "Computer planetary bonus: +" << computerBonus << endl;

            cout << "Human adjusted value: " << human_value << endl;
            cout << "Computer adjusted value: " << computer_value << endl;

            cout << endl;
            cout << "Stage 3 - Final comparison" << endl;

            // Determine the winner using the adjusted numerical values.
            if (computer_value > human_value)
            {
                cout << "Computer wins!" << endl;
            }
            else if (human_value > computer_value)
            {
                cout << "Human wins!" << endl;
            }
            else
            {
                cout << "Adjusted values are equal." << endl;

                // Resolve equal adjusted values using charge comparison.
                int chargeResult = compare_charges(
                    human_card->getCharge(),
                    computer_card->getCharge(),
                    roundNumber);

                // Determine the winner or draw from the charge comparison result.
                if (chargeResult == 1)
                {
                    cout << "Human wins by charge comparison!" << endl;
                }
                else if (chargeResult == -1)
                {
                    cout << "Computer wins by charge comparison!" << endl;
                }
                else
                {
                    cout << "A draw! Both cards have equal values and charges." << endl;
                }
            }
        }
    }

    // Display both hand sizes after playing.
    cout << endl;

    cout << "Human cards after playing: "
        << human.getHandSize() << endl;

    cout << "Computer cards after playing: "
        << computer.getHandSize() << endl;

    // Draw one replacement card for each player.
    human.addCard(flux_deck.drawCard());
    computer.addCard(flux_deck.drawCard());

    // Display the updated hand sizes and remaining deck size.
    cout << endl;
    cout << "Replacement cards dealt." << endl;

    cout << "Human cards: "
        << human.getHandSize() << endl;

    cout << "Computer cards: "
        << computer.getHandSize() << endl;

    cout << "Remaining cards: "
        << flux_deck.getSize() << endl;

    // Display the human player's updated hand.
    display_hand(human);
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
        << " of " << card.getSuit()<< " (" << (card.getCharge() ? "Positive" : "Negative") << ")" << endl;
}

