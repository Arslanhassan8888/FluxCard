
#include "Game.h"
#include "GameRules.h"
#include "ConsoleUI.h"
#include "ComputerAI.h"
#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Initialises gameplay and continues until a player achieves the winning score with a higher score than the opponent.
 */
void Game::start()
{
    // Display the application welcome screen.
    display_welcome();

    // Request and validate the player's name.
    string playerName = get_player_name();

    // Terminate initialisation if name input is unavailable.
    if (playerName.empty())
    {
        return;
    }

    // Display a personalised greeting.
    cout << endl;
    cout << "Welcome, " << playerName << "!" << endl;
    cout << "Can you defeat the computer?" << endl;
    cout << endl;

    // Create a complete deck of 50 unique cards.
    Deck flux_deck;

    // Create the human and computer players.
    Player human(playerName);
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

    // Establish the score required to win the game.
    const int winningScore = 10;

    // Display the winning condition.
    cout << endl;
    cout << "First player to reach " << winningScore
        << " points with the lead wins!" << endl;

    // Initialise the round counter.
    int roundNumber = 1;

    // Continue while both scores are below the target or remain equal.
    while ((human.getScore() < winningScore &&
        computer.getScore() < winningScore) ||
        human.getScore() == computer.getScore())
    {
        // Terminate gameplay if the current round cannot be completed.
        if (!play_game(flux_deck, human, computer, roundNumber))
        {
            cout << "Game ended before a winner was determined." << endl;
            return;
        }

        // Advance to the next round.
        roundNumber++;
    }

    // Announce game completion and display the final scores.
    cout << endl;
    cout << "Game over!" << endl;

    display_scores(human, computer);

    // Determine the overall winner using cumulative scores.
    if (human.getScore() > computer.getScore())
    {
        cout << human.getName() << " wins the game!" << endl;
    }
    else
    {
        cout << "Computer wins the game!" << endl;
    }
}
/**
 * @brief Manages a single round between the human and computer.
 * @param flux_deck Reference to the deck.
 * @param human Reference to the human player.
 * @param computer Reference to the computer player.
 * @param roundNumber Current round number.
 * @return true if the round completes, or false if gameplay cannot continue.
 */
bool Game::play_game(Deck& flux_deck, Player& human,
    Player& computer, int roundNumber)
{
    // Check whether both players have available cards.
    if (human.getHandSize() == 0 || computer.getHandSize() == 0)
    {
        cout << "Not enough cards to play a round." << endl;
        return false;
    }

    // Recycle discarded cards when insufficient replacement cards remain.
    if (flux_deck.getSize() < 2)
    {
        // Terminate gameplay if recycling cannot provide enough cards.
        if (!flux_deck.recycleDiscardedCards() ||
            flux_deck.getSize() < 2)
        {
            cout << "Not enough replacement cards." << endl;
            return false;
        }

        cout << "Discarded cards recycled and deck shuffled." << endl;
    }

    // Display the current round number.
    cout << endl;
    cout << "Round " << roundNumber << endl;

    // Display the human player's hand.
    display_hand(human);

    // Request a valid card selection.
    int selectedIndex = select_card(human);

    // Terminate the round if card selection is unavailable.
    if (selectedIndex == -1)
    {
        return false;
    }

    // Select a computer card using the tactical algorithm.
    int computerIndex = select_computer_card(computer, roundNumber);

    // Terminate the round if computer card selection is unavailable.
    if (computerIndex == -1)
    {
        cout << "Computer has no available cards." << endl;
        return false;
    }

    // Remove the selected cards from both players' hands.
    Card* human_card = human.playCard(selectedIndex);
    Card* computer_card = computer.playCard(computerIndex);



    // Display both played cards.
    cout << endl;

    cout << human.getName() << " played: ";
    display_card(*human_card);

    cout << "Computer played: ";
    display_card(*computer_card);

    // Convert the original card letters into numerical values.
    int computer_value = get_card_value(computer_card->getValue());
    int human_value = get_card_value(human_card->getValue());

    // Validate the original numerical card values.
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

        cout << human.getName() << " adjusted value: " << human_value << endl;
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
            computer.addPoint();
            cout << "Computer wins automatically!" << endl;
        }
        else if (computerOutsideRange)
        {
            human.addPoint();
            cout << human.getName() << " wins automatically!" << endl;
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

            cout << human.getName() << " planetary bonus: +" << humanBonus << endl;
            cout << "Computer planetary bonus: +" << computerBonus << endl;

            cout << human.getName() << " adjusted value: " << human_value << endl;
            cout << "Computer adjusted value: " << computer_value << endl;

            cout << endl;
            cout << "Stage 3 - Final comparison" << endl;

            // Determine the winner using the adjusted numerical values.
            if (computer_value > human_value)
            {
                computer.addPoint();
                cout << "Computer wins!" << endl;
            }
            else if (human_value > computer_value)
            {
                human.addPoint();
                cout << human.getName() << " wins!" << endl;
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
                    human.addPoint();
                    cout << human.getName() << " wins by charge comparison!" << endl;
                }
                else if (chargeResult == -1)
                {
                    computer.addPoint();
                    cout << "Computer wins by charge comparison!" << endl;
                }
                else
                {
                    // Award one point to each player for a final draw.
                    human.addPoint();
                    computer.addPoint();

                    cout << "A draw! Both cards have equal values and charges." << endl;
                }
            }
        }
    }
    // Display the updated scores after round evaluation.
    display_scores(human, computer);

    // Display both hand sizes after playing.
    cout << endl;

    cout << human.getName() << " cards after playing: "
        << human.getHandSize() << endl;

    cout << "Computer cards after playing: "
        << computer.getHandSize() << endl;

    // Transfer both played cards to the discard pile.
    flux_deck.discardCard(human_card);
    flux_deck.discardCard(computer_card);

    // Draw one replacement card for each player.
    human.addCard(flux_deck.drawCard());
    computer.addCard(flux_deck.drawCard());

    // Display the updated hand sizes and remaining deck size.
    cout << endl;
    cout << "Replacement cards dealt." << endl;

    cout << human.getName() << " cards: "
        << human.getHandSize() << endl;

    cout << "Computer cards: "
        << computer.getHandSize() << endl;

    cout << "Remaining cards: "
        << flux_deck.getSize() << endl;

    cout << "Discarded cards: "
        << flux_deck.getDiscardSize() << endl;

    // Display the human player's updated hand.
    display_hand(human);

    // Indicate that the round completed successfully.
    return true;
}

/**
 * @brief Deals five cards to each player.
 * @param flux_deck Reference to the deck.
 * @param human Reference to the human player.
 * @param computer Reference to the computer player.
 * @pre Both players must have empty hands.
 */
void Game::deal_cards(Deck& flux_deck, Player& human, Player& computer)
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
 * @brief Displays the deck size and up to five cards for testing.
 * @param flux_deck Constant reference to the deck.
 */
void Game::test_shuffle(const Deck& flux_deck)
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