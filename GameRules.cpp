#include "GameRules.h"

using namespace std;

/**
 * @brief Converts a card letter into a numerical value.
 */
int get_card_value(char the_card_value)
{
    // Initialise to zero to represent an invalid card letter.
    int int_value = 0;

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
 * @brief Increases or decreases a card value based on round parity.
 */
int adjust_card_value(int value, int roundNumber)
{
    // Increase the card value by one during even rounds.
    if (roundNumber % 2 == 0)
    {
        return value + 1;
    }
    else
    {
        // Decrease the card value by one during odd rounds.
        return value - 1;
    }
}