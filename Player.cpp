#include "Player.h"

using namespace std;

/**
 * @brief Creates a player with an initial score of zero.
 * @param playerName Name of the player.
 */
Player::Player(string playerName)
{
	name = playerName;
	score = 0;
}

/**
 * @brief Returns the player's name.
 * @return The player name.
*/
string Player::getName() const
{
	return name;
}

int Player::getScore() const
{
	return score;
}

/**
* @brief Increases the playesr' score by one point.
*/
void Player::addPoint()
{
	score++;
}

/**
 * @brief Returns the number of cards in the player's hand.
 * @return The number of cards held by the player.
 */
int Player::getHandSize() const
{
	return static_cast<int>(hand.size());
}

/**
 * @brief Adds a card to the player's hand.
 * @param card Pointer to the card being added.
*/
void Player::addCard(Card* card)
{
	//Check that the card pointer is valid.
	if (card != nullptr)
	{
		hand.push_back(card);
	}
}
/**
 * @brief Retrieves a card without removing it.
 * @param index Position of the card in the hand.
 * @return A card pointer, or nullptr if the index is invalid.
*/
Card* Player::getCard(int index) const
{
	//check whether the requested position is valid.
	if (index < 0 || index >= getHandSize())
	{
		return nullptr;
	}
	return hand[index];
}
 
/**
 * @brief Removes and returns a selected card.
 * @param index Position of the selected card.
 * @return A card pointer, or nullptr if the index is invalid.
 */
Card* Player::playCard(int index)
{
	// Check whether the selected position is valid.
	if (index < 0 || index >= getHandSize())
	{
		return nullptr;
	}

	// Store the selected card pointer.
	Card* selectedCard = hand[index];

	// Remove the pointer from the player's hand.
	hand.erase(hand.begin() + index);

	// Return the selected card.
	return selectedCard;
}
