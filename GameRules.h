#pragma once

#include <string>

/**
 * @brief Converts a card letter into a numerical value.
 * @param the_card_value The letter of the card.
 * @return A value from 1 to 5, or 0 if invalid.
 */
int get_card_value(char the_card_value);

/**
 * @brief Adjusts a card value according to the round number.
 * @param value Original numerical card value.
 * @param roundNumber Current round number.
 * @return The adjusted numerical value.
 * @pre The original value must be between 1 and 5.
 * @pre The round number must be positive.
 */
int adjust_card_value(int value, int roundNumber);

int get_planet_index(const std::string& planet);

int get_planet_bonus(const std::string& planet, const std::string& opponentPlanet);