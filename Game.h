#pragma once

#include "Deck.h"
#include "Player.h"

/**
 * @brief Coordinates game initialisation and round management.
 *
 * Encapsulates gameplay operations and coordinates interaction
 * between the deck, players, game rules and console interface.
 */
class Game
{
public:
    /**
     * @brief Initialises the deck and players and starts gameplay.
     */
    void start();

private:
    /**
     * @brief Manages a single round between both players.
     * @param flux_deck Reference to the deck.
     * @param human Reference to the human player.
     * @param computer Reference to the computer player.
     * @param roundNumber Current round number.
     * @return true if the round completes, or false if gameplay cannot continue.
     */
    bool play_game(Deck& flux_deck, Player& human,
        Player& computer, int roundNumber);

    /**
     * @brief Deals five cards to each player.
     * @param flux_deck Reference to the deck.
     * @param human Reference to the human player.
     * @param computer Reference to the computer player.
     * @pre Both players must have empty hands.
     */
    void deal_cards(Deck& flux_deck, Player& human,
        Player& computer);

    /**
     * @brief Displays deck information for testing purposes.
     * @param flux_deck Constant reference to the deck.
     */
    void test_shuffle(const Deck& flux_deck);
};