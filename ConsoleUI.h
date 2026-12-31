#pragma once

#include <string>
#include "Player.h"
#include "Card.h"

/**
 * @brief Displays all cards held by a player.
 * @param player Constant reference to the player.
 */
void display_hand(const Player& player);

/**
 * @brief Requests and validates the player's card selection.
 * @param player Constant reference to the player.
 * @return The selected card index, or -1 if selection is unavailable.
 */
int select_card(const Player& player);

/**
 * @brief Displays the letter, planet and charge of a card.
 * @param card Constant reference to the card.
 */
void display_card(const Card& card);

/**
 * @brief Displays the current scores of both players.
 * @param human Constant reference to the human player.
 * @param computer Constant reference to the computer player.
 */
void display_scores(const Player& human, const Player& computer);

/**
 * @brief Displays the Flux Deck welcome screen.
 */
void display_welcome();

/**
 * @brief Requests and validates the player's name.
 * @return The validated name, or an empty string if input fails.
 */
std::string get_player_name();

/**
 * @brief Displays a personalised greeting and the winning condition.
 * @param playerName Name of the human player.
 * @param winningScore Minimum score required to win the game.
 */
void display_greeting(const std::string& playerName,
    int winningScore);

void display_round_info(int roundNumber,
    const Player& human, const Player& computer);