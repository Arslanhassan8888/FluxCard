#include "Deck.h"
#include <algorithm>  // Required for shuffling.
#include <random>     // Required for random number generation.

using namespace std;

/**
 * @brief Creates a complete deck of 50 unique Flux Deck cards.
 */
Deck::Deck()
{
    // Define the available card attributes.
    char values[5] = { 'A', 'B', 'C', 'D', 'E' };

    string suits[5] = {
        "Mercury", "Venus", "Mars", "Jupiter", "Saturn"
    };

    bool charges[2] = { true, false };

    // Generate every possible combination of card attributes.
    for (int suitIndex = 0; suitIndex < 5; suitIndex++)
    {
        for (int valueIndex = 0; valueIndex < 5; valueIndex++)
        {
            for (int chargeIndex = 0; chargeIndex < 2; chargeIndex++)
            {
                // Allocate a new Card object on the heap.
                Card* theCard = new Card(
                    values[valueIndex],
                    suits[suitIndex],
                    charges[chargeIndex]
                );

                // Register the card for memory management.
                ownedCards.push_back(theCard);

                // Add the card to the available deck.
                cards.push_back(theCard);
            }
        }
    }
}

/**
 * @brief Releases all dynamically allocated Card objects owned by the deck.
 */
Deck::~Deck()
{
    // Release every Card object owned by the deck.
    for (Card* card : ownedCards)
    {
        delete card;
    }

    // Remove stored pointers from all three vectors.
    ownedCards.clear();
    cards.clear();
    discardedCards.clear();
}

/**
 * @brief Randomises the order of cards in the deck.
 */
void Deck::shuffleCards()
{
    // Initialise a random number generator.
    random_device randomDevice;
    mt19937 generator(randomDevice());

    // Shuffle the card pointers.
    shuffle(cards.begin(), cards.end(), generator);
}

/**
 * @brief Returns the number of available cards.
 * @return The number of cards in the deck.
 */
int Deck::getSize() const
{
    return static_cast<int>(cards.size());
}

/**
 * @brief Returns a pointer to a card at the specified position.
 * @param index Position of the card in the deck.
 * @return A card pointer, or nullptr if the index is invalid.
 */
Card* Deck::getCard(int index) const
{
    // Check whether the requested position is valid.
    if (index < 0 || index >= getSize())
    {
        return nullptr;
    }

    return cards[index];
}

/**
 * @brief Draws a card from the deck.
 * @return A card pointer, or nullptr if the deck is empty.
 */
Card* Deck::drawCard()
{
    // Check whether the deck is empty.
    if (cards.empty())
    {
        return nullptr;
    }

    // Retrieve the last card.
    Card* card = cards.back();

    // Remove the card pointer from the available deck.
    cards.pop_back();

    return card;
}

/**
 * @brief Adds a valid played card to the discard pile.
 */
void Deck::discardCard(Card* card)
{ 
    // Reject null pointers.
    if (card == nullptr)
    {
        return;
    }
    // Verify that the card belongs to the deck.
    if (find(ownedCards.begin(), ownedCards.end(), card)
        == ownedCards.end())
    {
        return;
    }

    // Prevent discarding a card that is still available.
    if (find(cards.begin(), cards.end(), card) != cards.end())
    {
        return;
    }

    // Prevent duplicate entries in the discard pile.
    if (find(discardedCards.begin(), discardedCards.end(), card)
        != discardedCards.end())
    {
        return;
    }

    // Store the pointer without transferring memory ownership.
    discardedCards.push_back(card);
}

/**
 * @brief Returns the current discard pile size.
 */
int Deck::getDiscardSize() const
{
    return static_cast<int>(discardedCards.size());
}

/**
 * @brief Recycles discarded cards without creating new Card objects.
 * @return True if recycling succeeds, or false if no discarded cards exist.
 */
bool Deck::recycleDiscardedCards()
{
    // Check whether discarded cards are available for recycling.
    if (discardedCards.empty())
    {
        return false;
    }

    // Transfer discarded card pointers back into the available deck.
    cards.insert(
        cards.end(),
        discardedCards.begin(),
        discardedCards.end()
    );

    // Clear the discard pile without deleting the Card objects.
    discardedCards.clear();

    // Randomise the order of the available cards.
    shuffleCards();

    // Indicate that recycling completed successfully.
    return true;
}