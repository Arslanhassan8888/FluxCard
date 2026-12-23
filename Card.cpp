#include "Card.h"

using namespace std;

/**
 * @brief Creates a card with its letter, planet and charge.
 */
Card::Card(char cardValue, string cardSuit, bool cardCharge)
{
    value = cardValue;
    suit = cardSuit;
    charge = cardCharge;
}

/**
 * @brief Gets the letter of the card.
 * @return The card's letter.
 */
char Card::getValue() const
{
    return value;
}

/**
 * @brief Gets the planet of the card.
 * @return The planet's name.
 */
string Card::getSuit() const
{
    return suit;
}

/**
 * @brief Gets the charge of the card.
 * @return True for positive, false for negative.
 */
bool Card::getCharge() const
{
    return charge;
}