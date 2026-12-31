#include "Card.h"

using namespace std;

/**
 * @brief Creates a card with its letter, planet and charge.
 * @param cardValue Letter representing the card's numerical value.
 * @param cardSuit Planet associated with the card.
 * @param cardCharge True for positive charge, false for negative.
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