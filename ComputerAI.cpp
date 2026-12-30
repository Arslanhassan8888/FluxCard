#include "ComputerAI.h"
#include "GameRules.h"

/**
 * @brief Evaluates the computer's hand using a rule-based strategy.
 * @param computer Constant reference to the computer player.
 * @param roundNumber Current round number.
 * @return The best available card index, or -1 if the hand is empty.
 */
int select_computer_card(const Player& computer, int roundNumber)
{
    // Check whether the computer has available cards.
    if (computer.getHandSize() == 0)
    {
        return -1;
    }

    // Initialise the best candidate.
    int bestIndex = -1;
    int bestValue = 0;

    bool bestCharge = false;

    // Prefer positive charges in even rounds and negative in odd rounds.
    bool preferredCharge = roundNumber % 2 == 0;

    // Evaluate every card in the computer's hand.
    for (int i = 0; i < computer.getHandSize(); i++)
    {
        Card* card = computer.getCard(i);

        // Convert the original letter into a numerical value.
        int value = get_card_value(card->getValue());

        // Ignore invalid card values.
        if (value == 0)
        {
            continue;
        }

        // Apply the current round adjustment.
        value = adjust_card_value(value, roundNumber);

        // Avoid cards that may cause an automatic loss.
        if (value < 1 || value > 5)
        {
            continue;
        }

        // Determine whether the card has the preferred charge.
        bool chargeAdvantage =
            card->getCharge() == preferredCharge;

        // Prefer higher values and use charge preference to break ties.
        if (bestIndex == -1 || value > bestValue ||
            (value == bestValue && chargeAdvantage && !bestCharge))
        {
            bestIndex = i;
            bestValue = value;
            bestCharge = chargeAdvantage;
        }
    }

    // Select the first card if no suitable alternative exists.
    if (bestIndex == -1)
    {
        return 0;
    }

    // Return the index of the strongest identified candidate.
    return bestIndex;
}