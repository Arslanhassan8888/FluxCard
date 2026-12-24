#pragma once

#include <string>
#include <vector>
#include "Card.h"

/**
 * @brief Represents a player in the Flux Deck game.
 *
 * Each player has a name, a score and a hand of cards.
 */
class Player
{
private:
    std::string name;
    int score;

    // Stores pointers to the cards held by the player.
    std::vector<Card*> hand;

public:
    /**
     * @brief Creates a player with an initial score of zero.
     * @param playerName Name of the player.
     */
    Player(std::string playerName);

    /**
     * @brief Returns the player's name.
     * @return The player name.
     */
    std::string getName() const;

    /**
     * @brief Returns the player's current score.
     * @return The current score.
     */
    int getScore() const;

    /**
     * @brief Increases the player's score by one point.
     */
    void addPoint();

    /**
     * @brief Returns the number of cards in the player's hand.
     * @return The number of cards held by the player.
     */
    int getHandSize() const;

    /**
     * @brief Adds a card to the player's hand.
     * @param card Pointer to the card being added.
     */
    void addCard(Card* card);

    /**
     * @brief Retrieves a card without removing it.
     * @param index Position of the card in the hand.
     * @return A card pointer, or nullptr if the index is invalid.
     */
    Card* getCard(int index) const;

    /**
     * @brief Removes and returns a selected card.
     * @param index Position of the selected card.
     * @return A card pointer, or nullptr if the index is invalid.
     */
    Card* playCard(int index);
};