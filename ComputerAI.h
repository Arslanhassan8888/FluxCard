#pragma once

#include "Player.h"

/**
 * @brief Selects the most suitable card from the computer's hand.
 * @param computer Constant reference to the computer player.
 * @param roundNumber Current round number.
 * @return The selected card index, or -1 if the hand is empty.
 */
int select_computer_card(const Player& computer, int roundNumber);