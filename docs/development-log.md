# Flux Deck – Development Log

## 1. Initial Project Setup

The project is based on the original Flux Deck prototype provided by the tutor.
Visual Studio and C++20 were selected for development, while Git and GitHub are used for version control and tracking incremental improvements.
The original implementation was preserved before introducing changes.
Separate documentation was established for development, testing, software design and functionality evidence.
A modular development approach will be followed to support maintainability, reusability, scalability and separation of responsibilities.

## 2. Card Class Development

### Problem Analysis

The original prototype represents cards using a struct with publicly accessible attributes. Although simple, this approach allows unrestricted modification of card information and provides limited encapsulation.

### ADR-001 – Card Representation

**Alternatives considered:**

- Retain the original struct.
- Introduce a class with private attributes and public methods.

**Decision:** Introduce a Card class with private attributes, a constructor and public getter methods.

**Justification:** Although a struct can also support encapsulation in C++, a class was selected to establish a consistent object-oriented structure and provide controlled access to card information.

### Implementation

**Before:**

```cpp
struct Card
{
    char value;
    string suit;
    bool charge;
};
```

**After:**

```cpp
class Card
{
private:
    char value;
    std::string suit;
    bool charge;

public:
    Card(char cardValue, std::string cardSuit, bool cardCharge);

    char getValue() const;
    std::string getSuit() const;
    bool getCharge() const;
};
```

The Card class was introduced using Card.h and Card.cpp to separate declaration from implementation.
The constructor initialises card attributes, while constant getter methods provide controlled read access.
Doxygen documentation was added to describe the class and its methods.

### Evaluation

The class improves encapsulation, reusability and separation of responsibilities while preserving the original card attributes.
However, it introduces additional methods and source files compared with the simpler struct implementation. It also does not currently validate the attributes supplied to the constructor.
The Card class was subsequently integrated and verified during Tests 05 and 06.

See [Testing Documentation](../testing/testing.md).

### Evaluation

The Card class provides better encapsulation and separation of responsibilities.
However, it has not yet been integrated into the main application. The original Card struct remains in flux_cards.cpp, creating conflicting definitions that must be resolved.
Independent testing of the Card class remains pending.

## 3. Original Artefact Analysis – 23/12/2026

### Problem Analysis

The original prototype was examined to establish its existing functionality and identify areas requiring improvement.

The following limitations were identified:

- Outdated random_shuffle() function.
- Type conversion warning during random seed initialisation.
- Duplicate card generation.
- Missing dynamic memory deallocation.
- Missing player hands.
- Incomplete game rules.
- Missing scoring system.
- Missing tactical computer decisions.

### Technical Decision

**Decision:**

Compile and execute the original prototype separately using C++14.

**Justification:**

This allows the original behaviour to be examined without modifying the supplied source code or the project's C++20 configuration.
The results provide a baseline for evaluating future improvements.

### Implementation

The existing project was initially compiled using C++20 through Visual Studio.
Following the compilation failure, the original source file was compiled separately using C++14 through Developer PowerShell.
The original executable was then executed to observe its functionality.

### Evaluation

Baseline testing confirmed that the prototype provided basic functionality but contained compatibility, memory management and gameplay limitations.
Although C++14 allowed the original application to execute, it did not resolve its compatibility with modern C++.
Preserving the original implementation supports meaningful comparisons and provides a starting point for evaluating incremental improvements.

See [Baseline Testing](../testing/testing.md).

## 4. Modernising Card Shuffling – 23/12/2026

### Problem Analysis

The original prototype uses random_shuffle() to randomise the order of cards within the deck.
This function was removed from the C++ standard in C++17, causing compilation errors under the selected C++20 standard.

### ADR-002 – Shuffling Algorithm

**Alternatives considered:**

- Continue using C++14.
- Implement a custom shuffling algorithm.
- Replace random_shuffle() with std::shuffle().

**Decision:**

Use std::shuffle() with std::random_device and std::mt19937.

**Justification:**

The standard library algorithm provides compatibility with modern C++ while maintaining a simple and reusable implementation.
Implementing a custom algorithm would provide greater control but introduce additional complexity and testing requirements.
Continuing with C++14 would preserve compatibility with the original code but would not resolve the C++20 compatibility issue.

### Implementation

**Before:**

```cpp
void shuffle_cards(vector<Card*>& flux_deck)
{
    random_shuffle(flux_deck.begin(), flux_deck.end());
}
```

**After:**

```cpp
void shuffle_cards(vector<Card*>& flux_deck)
{
    // Initialise a random number generator.
    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    // Shuffle the card pointers.
    std::shuffle(flux_deck.begin(), flux_deck.end(), generator);
}
```

The random library was included to support random number generation.
The existing vector of card pointers continues to be passed by reference, allowing the function to modify the original collection without copying the vector.
The shuffling algorithm rearranges the pointers rather than copying the dynamically allocated card objects.
The original function name and parameters were retained to avoid unnecessary changes to other parts of the application.

### Evaluation

The improved implementation resolves the C++20 compatibility issue and preserves the original pointer-based design.
Reusing the standard library reduces implementation complexity, although initialising a random number generator whenever the function is called introduces some additional processing.
No performance measurements were undertaken.
Successful compilation was confirmed, and runtime functionality was subsequently verified during Card class integration.
The remaining C4244 warning was resolved during the deck generation improvement.

See Tests 01, 06 and 07 in [Testing Documentation](../testing/testing.md).

## 5. Card Class Integration – 23/12/2026

### Problem Analysis
The main application continued to use the original Card struct after the separate Card class was introduced.
Integrating the class required replacing the original definition and accessing private attributes through public getter methods.

### ADR-003 – Card Class Integration

**Decision:** Replace the original Card struct with the Card class while retaining the existing pointer-based implementation.

**Justification:** This improves encapsulation and separation of responsibilities without introducing unnecessary changes to the existing vector structure, function signatures or gameplay logic.

### Implementation

The Card header was included in flux_cards.cpp, and the original Card struct was removed.
Direct attribute access within play_game() and test_shuffle() was replaced with public getter methods.

**Before:**

```cpp
int computer_value = get_card_value(computer_card->value);
int human_value = get_card_value(human_card->value);
```

**After:**

```cpp
int computer_value = get_card_value(computer_card->getValue());
int human_value = get_card_value(human_card->getValue());
```

The original card allocation statement was retained because it correctly invokes the Card constructor. Existing comments were updated, and Doxygen documentation was 
added to improve readability and maintainability.

### Evaluation
The Card class provides controlled access to attributes while preserving the original pointer-based design and gameplay behaviour.
Although getter methods introduce additional function calls, they provide a clearer interface and reduce direct dependency on internal attributes.
Compilation and runtime verification were successful. Duplicate card generation, memory deallocation and the C4244 warning remained outstanding at this stage.

See Tests 05 and 06 in [Testing Documentation](../testing/testing.md).

## 6. Deck Management and Card Drawing – 23–24/12/2026

### Problem Analysis

The original prototype randomly generates card letters and planets while alternating their charges. This approach does not guarantee 50 unique cards.
Deck management and gameplay are implemented within the same source file, limiting modularity and separation of responsibilities.
Furthermore, dynamically allocated Card objects are not deallocated, and played cards are not removed from the deck.
The card value conversion function could also return an uninitialised variable when an invalid letter was supplied.

### ADR-004 – Unique Card Generation

**Alternatives considered:**

- Generate random cards and check for duplicates.
- Generate every possible combination using nested loops.

**Decision:**

Use nested loops to generate every combination of letter, planet and charge exactly once.

**Justification:**

This approach guarantees 50 unique cards without requiring duplicate checking or repeated random generation. Randomisation is performed separately through 
the shuffling algorithm.

### ADR-005 – Deck Management

**Decision:**

Introduce a separate Deck class using Deck.h and Deck.cpp.

**Justification:**

Separating deck management from gameplay improves encapsulation, modularity, maintainability and reusability. It also establishes a foundation for player hands
and card recycling.

### ADR-006 – Memory Ownership

**Alternatives considered:**

- Retain a single vector of raw pointers.
- Separate owned and available cards into two vectors.
- Use smart pointers for automatic memory management.

**Decision:**

Use two vectors of card pointers to separate owned cards from available cards.

**Justification:**

This approach allows cards to move between different collections without copying objects or transferring memory ownership. The Deck class remains responsible 
for memory deallocation through its destructor. Copying the Deck object was disabled to prevent duplicate memory deallocation.

### Implementation

The Deck class was introduced through Deck.h and Deck.cpp, transferring card generation and shuffling responsibilities from the main source file.
Nested loops were implemented within the constructor to generate 50 unique cards. A destructor was introduced to release dynamically allocated Card objects.
The getSize(), getCard() and drawCard() methods provide controlled access to the deck and support card removal without deleting the underlying objects.
Obsolete random generation functions were removed, numerical card values were initialised and validation was introduced. Doxygen documentation and explanatory 
comments were added.

**Before – random generation:**

```cpp
value = get_value();
suit = get_suit();
charge = get_charge(i);
```

**After – systematic generation:**

```cpp
for (int suitIndex = 0; suitIndex < 5; suitIndex++)
{
    for (int valueIndex = 0; valueIndex < 5; valueIndex++)
    {
        for (int chargeIndex = 0; chargeIndex < 2; chargeIndex++)
        {
            Card* theCard = new Card(
                values[valueIndex],
                suits[suitIndex],
                charges[chargeIndex]
            );

            ownedCards.push_back(theCard);
            cards.push_back(theCard);
        }
    }
}
```

The ownedCards vector maintains ownership of all dynamically allocated Card objects, while the cards vector represents the available deck.
The drawCard() method removes and returns a card pointer without deleting the underlying object.

```cpp
Card* card = cards.back();
cards.pop_back();
return card;
```

The destructor releases every Card object through the ownership collection.

```cpp
for (Card* card : ownedCards)
{
    delete card;
}
```

Obsolete random generation functions were removed. Numerical card values were initialised, and validation was introduced for invalid card indexes, empty deck conditions and invalid numerical values.

### Evaluation

Systematic generation resolves duplicate card creation, while the Deck class improves modularity and controlled access to card collections.
Separating ownership from availability prevents drawn cards from being lost to memory management. However, maintaining two vectors introduces additional pointer storage and requires consistent management of card availability.
Smart pointers could provide stronger automatic memory management, whereas the selected raw-pointer approach demonstrates explicit control over allocation and deallocation.
Manual testing confirmed the generation of 50 unique cards and successful card drawing. The C4244 and C6001 issues were addressed.
Comprehensive memory deallocation verification and empty-deck boundary testing remain pending.

See Tests 04 and 07–11 in [Testing Documentation](../testing/testing.md)

## 7. Player and Hand Management – 24/12/2026

### Problem Analysis

The original prototype compares two cards selected directly from the deck without maintaining individual player hands.
It does not support human card selection, input validation, played card removal or replacement cards.
A dedicated player representation and improved gameplay organisation are therefore required.

### ADR-007 – Player Representation

**Alternatives considered:**

- Manage player attributes and hands through separate variables and functions.
- Introduce a reusable Player class.

**Decision:**

Introduce a Player class using Player.h and Player.cpp, containing private name, score and hand attributes.

**Justification:**

Using the same class for both players avoids code duplication and improves encapsulation, maintainability and reusability.
The vector of Card pointers allows cards to be transferred between collections without copying the underlying objects.

### ADR-008 – Card Selection and Input Validation

**Alternatives considered:**

- Read numerical input directly using cin.
- Read complete input using getline() and compare it against valid card numbers.

**Decision:**

Use getline() to retrieve and validate the player's selection.

**Justification:**

This approach avoids numerical conversion failures and allows invalid input to be rejected without modifying the player's hand.
Using the current hand size instead of a fixed number also makes the selection function reusable.

### ADR-009 – Single-Round Gameplay and Reusability

**Decision:**

Transfer single-round gameplay responsibilities into play_game() and introduce a reusable display_card() function.

**Justification:**

Separating gameplay operations from main() improves readability and prepares the application for a dedicated game-management module.
Centralising card display reduces repeated code and maintains consistent card presentation.

### Implementation

The Player class was introduced to manage player information, scores and hands.
The deal_cards() function distributes five cards to each player, while display_hand() presents the human player's available cards.

The original gameplay was adapted to select cards from player hands rather than drawing them directly from the deck.

**Before:**

```cpp
Card* computer_card = flux_deck.drawCard();
Card* human_card = flux_deck.drawCard();
```

**After:**

```cpp
Card* human_card = human.playCard(selectedIndex);
Card* computer_card = computer.playCard(0);
```

The playCard() method retrieves the selected card pointer and removes it from the player's hand without deleting the underlying object.

```cpp
Card* selectedCard = hand[index];
hand.erase(hand.begin() + index);
return selectedCard;
```

The Deck class remains responsible for memory ownership, while the Player class stores non-owning card pointers.
Human card selection, input validation and replacement card functionality were integrated into play_game(), which receives the Deck and Player objects by reference.
The computer temporarily selects its first available card, while the original letter comparison remains in use.
Doxygen documentation and explanatory comments were added.

### Evaluation

The Player class improves modularity and reusability by separating player and hand management from gameplay.
Vectors provide flexible card storage, while pointers allow card transfers without object copying.
However, vector::erase() shifts subsequent elements, and memory ownership must remain with the Deck.
Testing confirmed successful card selection, removal and replacement. Complete game rules, scoring and tactical decisions remain pending.

See Tests 12–16 in [Testing Documentation](../testing/testing.md).

## 8. Game Rules Implementation – 24/12/2026 to 28/12/2026

### Problem Analysis

The original prototype determines the round winner through a basic numerical comparison of card letters.

This approach does not satisfy the required game rules involving round adjustments, circular planetary relationships and charge comparison.
Additional logic is required to determine automatic victories, draws and final round outcomes.

### ADR-010 – Game Rules Separation

**Alternatives considered:**

- Implement all rule calculations directly within play_game().
- Introduce a dedicated GameRules module.

**Decision:**

Introduce GameRules.h and GameRules.cpp to separate rule calculations from gameplay management.

**Justification:**

Separating rule calculations improves modularity, maintainability and reusability. 
Individual rules can be evaluated independently without duplicating calculation logic throughout the application.

### ADR-011 – Circular Planetary Comparison

**Alternatives considered:**

- Use conditional statements for individual planetary combinations.
- Use a two-dimensional lookup table.
- Use modular arithmetic with indexed planetary positions.

**Decision:**

Use modular arithmetic to calculate the circular distance between planets.

**Justification:**

Modular arithmetic reduces repetitive conditional statements and provides a consistent mechanism for handling circular relationships, including the transition from Saturn to Mercury.

### Implementation

The existing numerical card conversion function was transferred into the GameRules module. Additional functions were introduced to manage round adjustments, planetary positions, planetary 
bonuses and charge comparison.

The adjust_card_value() function increases numerical values during even rounds and decreases them during odd rounds.

Adjusted values outside the permitted range are evaluated before planetary comparison to determine automatic victories or draws.

The get_planet_index() function assigns a numerical position to each planet, while get_planet_bonus() calculates the circular distance between opposing planets.

```cpp
int distance = (opponentIndex - planetIndex + 5) % 5;
```

A distance of one provides a narrow victory bonus, while a distance of two provides a decisive victory bonus.

The original numerical comparison was extended to support charge-based tie-breaking.

**Before:**

```cpp
if (computer_value > human_value)
{
    cout << "Computer wins!" << endl;
}
else if (human_value > computer_value)
{
    cout << "Human wins!" << endl;
}
else
{
    cout << "A draw!" << endl;
}
```

**After – charge comparison when adjusted values are equal:**

```cpp
int chargeResult = compare_charges(
    human_card->getCharge(),
    computer_card->getCharge(),
    roundNumber);
```

The compare_charges() function returns a numerical result representing a human victory, computer victory or draw.
Negative charges take precedence during odd rounds, while positive charges take precedence during even rounds. Identical charges result in a draw when both adjusted values are equal.
Temporary numerical variables are used during calculations to preserve the original Card attributes. The complete round comparison was integrated into play_game().

### Evaluation

The GameRules module improves modularity, maintainability and reusability by centralising rule calculations. 
Modular arithmetic reduces code duplication but depends on correct planetary ordering.

Controlled manual testing addressed the limitations of randomised testing and confirmed correct round adjustments, planetary bonuses, automatic victories and charge-based tie-breaking.
However, gameplay coordination and console interaction remain combined within flux_cards.cpp, requiring further modularisation.
Score allocation, multiple-round gameplay and tactical computer decisions remain pending.

See Tests 17–26 in [Testing Documentation](../testing/testing.md).

## 9. Modularity Refactoring – 28/12/2026

### Problem Analysis

The flux_cards.cpp file contains gameplay coordination, card dealing, console interaction and round management.
Combining these responsibilities increases complexity and reduces maintainability.

### ADR-012 – Separation of Gameplay Responsibilities

**Alternatives considered:**

- Retain the existing function-based organisation in flux_cards.cpp.
- Introduce dedicated modules for gameplay and console interaction.

**Decision:**

Introduce a Game class and a separate ConsoleUI module.

**Justification:**

Separating responsibilities improves modularity, encapsulation, readability and maintainability while reducing the complexity of the main source file.

### Implementation

The display_hand(), display_card() and select_card() functions were transferred into ConsoleUI.h and ConsoleUI.cpp.
The Game class was introduced through Game.h and Game.cpp, encapsulating gameplay initialisation, card dealing and round management.
Private access modifiers restrict access to internal gameplay methods, while the public start() method provides a controlled entry point.

The main source file was simplified to:

```cpp
int main()
{
    Game game;
    game.start();

    return 0;
}
```

Existing gameplay logic, game rules and memory ownership arrangements were preserved. Doxygen documentation and explanatory comments were added.

### Evaluation

The revised architecture improves modularity, encapsulation and separation of concerns. 
Reducing main() to a minimal entry point simplifies application organisation and future development.
However, some gameplay-related console output remains within the Game class, and the additional modules introduce more dependencies between source files.

## 10. Score Management and Multiple-Round Gameplay – 29/12/2026

### Problem Analysis

The application supports individual round evaluation but does not allocate points, maintain cumulative scores or support multiple rounds.
Additional functionality is required to manage game progression, validate the number of rounds and determine the overall winner.

### ADR-013 – Score Management

**Alternatives considered:**

- Maintain scores using separate variables within the Game class.
- Manage scores through the existing Player class.

**Decision:**

Use the existing private score attribute and public getScore() and addPoint() methods within the Player class.

**Justification:**

This approach maintains encapsulation, avoids duplicated player information and provides controlled access to score attributes.

### ADR-014 – Game Loop and Termination

**Alternatives considered:**

- Execute a fixed number of rounds.
- Continue gameplay until the deck becomes unavailable.
- Allow the player to select the number of rounds.

**Decision:**

Introduce a configurable round count with a controlled while loop.

**Justification:**

Allowing players to select the number of rounds provides greater flexibility. Boolean return values allow gameplay to terminate safely when a round cannot be completed.

### Implementation

The getScore() method was implemented within the Player class. Point allocation was integrated into the existing round evaluation logic according to the game rules.
The winner receives one point. A final draw awards one point to each player, while an automatic draw awards no points.
The display_scores() function was introduced within the ConsoleUI module to provide reusable scoreboard functionality.
The play_game() method was changed from void to bool, allowing the game loop to identify successful round completion.

**Before:**

```cpp
int roundNumber = 1;
play_game(flux_deck, human, computer, roundNumber);
```

**After:**

```cpp
while (roundNumber <= totalRounds)
{
    if (!play_game(flux_deck, human, computer, roundNumber))
    {
        cout << "Game ended before all rounds were completed." << endl;
        return;
    }

    roundNumber++;
}
```

The select_round_count() function was introduced to validate the player's preferred number of rounds.
The maximum number of rounds is calculated dynamically according to the available replacement cards.

```cpp
int maxRounds = flux_deck.getSize() / 2;
```

Following the completion of all selected rounds, cumulative scores are compared to determine the overall winner or draw.

### Evaluation

Score management within the Player class preserves encapsulation,while the game loop supports continuous gameplay and cumulative scoring.
Configurable round counts improve flexibility, and input validation prevents invalid selections. Testing confirmed correct point allocation, round progression and successful game termination.
However, gameplay is currently limited to 20 rounds because played cards are not recycled. The computer also continues to select its first available card.

See Tests 27–35 in [Testing Documentation](../testing/testing.md).

## 11. Discard Pile Management and Card Recycling – 29/12/2026

### Problem Analysis

Previously, played cards were removed from player hands but were not tracked in a separate collection. Although the Deck retained ownership of these objects, they could not be reused during gameplay.

The available deck contained 40 cards after initial dealing, limiting the game to 20 rounds when two replacement cards were drawn per round.
A recycling mechanism was required to support longer games.

### ADR-015 – Discard Pile and Card Recycling

**Alternatives considered:**

- Generate new Card objects when the available deck is exhausted.
- Return played cards immediately to the available deck.
- Maintain a separate discard pile and recycle it when required.

**Decision:** Introduce a separate discard pile and automatically recycle discarded card pointers when insufficient replacement cards remain.

**Justification:** This preserves the original 50 unique Card objects and prevents played cards from immediately returning to circulation.
Reusing existing pointers avoids unnecessary Card object allocation and preserves the established memory ownership structure.

### Implementation

A third vector of Card pointers, discardedCards, was introduced within the Deck class.

The discardCard() method validates incoming pointers by checking for null values, deck ownership and duplicate entries. 
It also prevents cards that remain available for drawing from being discarded.
The Game class now transfers both played cards into the discard pile before drawing replacement cards.

```cpp
flux_deck.discardCard(human_card);
flux_deck.discardCard(computer_card);
```

The recycleDiscardedCards() method transfers existing pointers back into the available deck using vector::insert().

```cpp
cards.insert(
    cards.end(),
    discardedCards.begin(),
    discardedCards.end()
);

discardedCards.clear();

shuffleCards();
```

Clearing the discard vector removes stored pointers without deleting the underlying Card objects. The ownedCards vector continues to retain ownership of all dynamically allocated cards.

Automatic recycling was integrated into play_game() and is triggered when fewer than two replacement cards remain available.

The previous deck-dependent round limit was replaced with a practical application limit of 100 rounds.

### Evaluation

The discard pile provides clearer tracking of played cards and maintains separation between ownership and card availability.
A three-round test confirmed that discarded cards accumulated correctly while both players retained five cards.
A 21-round test successfully exhausted the available deck, triggered automatic recycling and completed the requested game.
All 50 cards were accounted for at the observed checkpoints.

The additional vector introduces a small pointer-storage overhead but avoids allocating new Card objects during recycling. The Deck remains responsible for deleting its owned objects.
The gameplay tests confirm correct card-count management and successful recycling. However, independent memory leak verification remains outstanding.

See Tests 36–37 in [Testing Documentation](../testing/testing.md).

### Memory Management Verification – 29/12/2026

Dynamic memory deallocation was verified using the Visual C++ CRT debug heap and the _CrtDumpMemoryLeaks() function.
A three-round game was completed successfully, and no outstanding memory allocations were detected after game termination.

This provides evidence that the existing ownership and destructor implementation releases allocated memory during the tested normal execution scenario.
The diagnostic code was removed after verification to preserve the original application structure.

See Test 38 in [Testing Documentation](../testing/testing.md).

## 12. Score-Based Game Termination – 30/12/2026

### Problem Analysis

The existing implementation requires the human player to select the number of rounds before gameplay begins. This introduces an additional interaction and may result in an overall draw.
A score-based winning condition was considered to provide a clearer competitive objective.

### ADR-016 – Score-Based Winning Condition

**Alternatives considered:**

- Retain the configurable number of rounds.
- Use a fixed number of rounds.
- Continue gameplay until a player achieves a winning score.

**Decision:**

Introduce a winning score of 10 points and continue gameplay when both players have equal scores.

**Justification:**

A score-based condition removes unnecessary initial input, provides a clear gameplay objective and ensures that a completed game has an overall winner.
The original game specification does not define a winning score. Therefore, the ten-point target represents an additional gameplay enhancement.

### Implementation

The maximum round limit and round-count selection functionality were removed. A constant winningScore was introduced in Game::start().

**Before:**

```cpp
while (roundNumber <= totalRounds)
```

**After:**

```cpp
const int winningScore = 10;

while ((human.getScore() < winningScore &&
    computer.getScore() < winningScore) ||
    human.getScore() == computer.getScore())
```

The updated loop continues while both scores remain below the winning target or the players have equal scores.
The select_round_count() function was removed from the ConsoleUI module because it was no longer required.
Existing scoring, card recycling and round evaluation functionality were preserved.

### Evaluation

The revised termination strategy simplifies the initial user interaction and provides a clearer competitive objective.
Manual testing confirmed that the application automatically terminated when the computer reached 10 points with a higher score than the human player.
However, the total number of rounds is no longer predictable, and tied scores at or above the winning target may extend gameplay. This scenario requires further boundary testing.
A voluntary quit option is planned as part of the final user interface improvements.

See Test 39 in [Testing Documentation](../testing/testing.md).

## 13. Intelligent Computer Opponent – 30/12/2026

### Problem Analysis

The existing computer opponent always selects the first available card without considering its value, charge or current round number.
This behaviour provides limited competition and may result in avoidable automatic losses. A tactical selection algorithm was required to improve the gameplay experience.

### ADR-017 – Rule-Based Computer Card Selection

**Alternatives considered:**

- Continue selecting the first available card.
- Select a random card from the computer's hand.
- Implement a rule-based tactical selection algorithm.

**Decision:**

Introduce a separate ComputerAI module that evaluates available cards according to their adjusted values and charge preferences.

**Justification:**

A rule-based strategy provides more meaningful competition than first-card or random selection while remaining understandable,efficient and consistent with the existing game rules.
The algorithm only accesses the computer's own hand and the current round number, preserving fair competition.

### Implementation

ComputerAI.h and ComputerAI.cpp were introduced to separate tactical decision-making from gameplay coordination.
The select_computer_card() function receives the computer player through a constant reference and evaluates its available cards using a linear search.
Cards that exceed the permitted numerical range following the round adjustment are excluded from the preferred selection.
The algorithm prioritises the highest valid adjusted value and uses charge preference when candidate values are equal.

```cpp
bool preferredCharge = roundNumber % 2 == 0;
```

The best candidate is updated using the following condition:

```cpp
if (bestIndex == -1 || value > bestValue ||
    (value == bestValue && chargeAdvantage && !bestCharge))
{
    bestIndex = i;
    bestValue = value;
    bestCharge = chargeAdvantage;
}
```

If no suitable card exists, the algorithm selects the first available card as a fallback. An empty hand returns -1.
The existing computer selection was replaced within Game.cpp.

**Before:**

```cpp
Card* computer_card = computer.playCard(0);
```

**After:**

```cpp
int computerIndex = select_computer_card(computer, roundNumber);
```

The returned index is validated before removing the selected card from the computer's hand.

### Evaluation

The ComputerAI module improves modularity and gameplay competition while preserving fair card selection.
The algorithm uses a linear search with O(n) time complexity and O(1) additional space complexity.
Testing confirmed valid card selection, charge preferences and fallback behaviour.
However, the greedy strategy does not consider future rounds or potential planetary advantages and therefore cannot guarantee victory.

See Tests 40–42 in [Testing Documentation](../testing/testing.md).