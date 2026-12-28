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

/**
 * @brief Converts a planet name into its circular sequence position.
 * @param planet Name of the planet.
 * @return An index from 0 to 4, or -1 if the planet is invalid.
 */
int get_planet_index(const std::string& planet);

/**
 * @brief Calculates a planetary bonus against an opponent's planet.
 * @param planet Name of the player's planet.
 * @param opponentPlanet Name of the opponent's planet.
 * @return 1 for a narrow victory, 2 for a decisive victory,
 * or 0 if no bonus applies or a planet is invalid.
 */
int get_planet_bonus(const std::string& planet, const std::string& opponentPlanet);

/**
 * @brief Resolves equal adjusted card values using charge comparison.
 * @param humanCharge Charge of the human player's card.
 * @param computerCharge Charge of the computer player's card.
 * @param roundNumber Current round number.
 * @return 1 for a human victory, -1 for a computer victory,
 * or 0 if both charges are identical.
 * @pre The round number must be positive.
 */
int compare_charges(bool humanCharge, bool computerCharge, int roundNumber);