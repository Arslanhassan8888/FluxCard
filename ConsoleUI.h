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

/**
 * @brief Displays both played cards side by side.
 * @param human Constant reference to the human player.
 * @param humanCard Card selected by the human player.
 * @param computerCard Card selected by the computer player.
 */
void display_round_info(int roundNumber);

/**
 * @brief Displays a stage heading in cyan.
 * @param message Heading text to display.
 */
void display_heading(const std::string& message);

/**
 * @brief Displays a player victory message in green.
 * @param message Victory message to display.
 */
void display_victory(const std::string& message);

/**
 * @brief Displays a player defeat message in red.
 * @param message Defeat message to display.
 */
void display_defeat(const std::string& message);

/**
 * @brief Displays a draw message in yellow.
 * @param message Draw message to display.
 */
void display_draw(const std::string& message);

/**
 * @brief Displays tactical information for the current round.
 * @param roundNumber Current round number.
 */
void display_played_cards(const Player& human,
    const Card& humanCard, const Card& computerCard);

/**
 * @brief Displays the main menu and validates the user's selection.
 * @return 1 to play, 2 to exit, or 0 if input is unavailable.
 */
int select_main_menu();