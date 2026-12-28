#pragma once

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