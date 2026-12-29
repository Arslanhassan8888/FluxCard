#pragma once


#include <vector>
#include "Card.h"

/**
 * @brief Manages the Flux Deck and its collection of cards.
 */
class Deck
{
private:
    // Stores pointers to all Card objects owned by the deck.
    std::vector<Card*> ownedCards;

    // Stores pointers to cards currently available for drawing.
    std::vector<Card*> cards;

    // Stores pointers to cards that have already been played.
    std::vector<Card*> discardedCards;
public:
    /**
     * @brief Creates a complete deck of 50 unique cards.
     */
    Deck();

    /**
     * @brief Releases the dynamically allocated Card objects.
     */
    ~Deck();

    /**
     * @brief Randomises the order of cards in the deck.
     */
    void shuffleCards();

    /**
     * @brief Returns the number of available cards.
     * @return The number of cards remaining in the deck.
     */
    int getSize() const;

    /**
     * @brief Returns a pointer to a card at the specified position.
     * @param index Position of the card in the deck.
     * @return A pointer to the card, or nullptr if the index is invalid.
     */
    Card* getCard(int index) const;

    // Prevent accidental copying of the owning Deck object.
    Deck(const Deck&) = delete;
    Deck& operator=(const Deck&) = delete;

    /**
    * @brief Draws a card from the deck.
    * @return A card pointer, or nullptr if the deck is empty.
    */
    Card* drawCard();

    /**
     * @brief Transfers a played card into the discard pile.
     * @param card Pointer to the played card.
     * @pre The card must have been removed from the player's hand.
     */
    void discardCard(Card* card);

    /**
     * @brief Returns the number of discarded cards.
     * @return The current discard pile size.
     */
    int getDiscardSize() const;

    /**
     * @brief Returns discarded cards to the available deck and shuffles them.
     * @return True if cards were recycled, or false if the discard pile is empty.
     */
    bool recycleDiscardedCards();
};