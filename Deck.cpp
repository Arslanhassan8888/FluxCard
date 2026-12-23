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

                // Store the card pointer in the deck.
                cards.push_back(theCard);
            }
        }
    }
}

/**
 * @brief Releases the dynamically allocated Card objects.
 */
Deck::~Deck()
{
    // Release the memory allocated to each Card object.
    for (int i = 0; i < getSize(); i++)
    {
        delete cards[i];
    }

    // Remove the pointers from the vector.
    cards.clear();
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