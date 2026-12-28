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

int get_planet_index(const string& planet)
{
    string planets[5] = {
        "Mercury", "Venus", "Mars", "Jupiter", "Saturn"
    };

    for (int i = 0; i < 5; i++)
    {
        if (planet == planets[i])
        {
            return i;
        }
    }

    return -1;
}

int get_planet_bonus(const string& planet, const string& opponentPlanet)
{
    int planetIndex = get_planet_index(planet);
    int opponentIndex = get_planet_index(opponentPlanet);

    if (planetIndex == -1 || opponentIndex == -1)
    {
        return 0;
    }

    int distance = (opponentIndex - planetIndex + 5) % 5;

    if (distance == 1)
    {
        return 1;
    }
    else if (distance == 2)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}