# Flux Deck – Development Log

## 1. Initial Project Setup

The project is based on the original Flux Deck prototype provided by the tutor.
Visual Studio and C++20 were selected for development, while Git and GitHub are used for version control and tracking incremental improvements.
The original implementation was preserved before introducing changes.
Separate documentation was established for development, testing, software design and functionality evidence.
A modular development approach will be followed to support maintainability, reusability, scalability and separation of responsibilities.

## 2. Card Class Development

### Problem Analysis

The original prototype represents cards using a struct with publicly accessible attributes for the card value, suit and charge.
Although this provides a simple representation, it allows unrestricted modification of card attributes and offers limited encapsulation.

### ADR-001 – Card Representation

**Alternatives considered:**

- Retain the original struct.
- Introduce a class with private attributes and public methods.

**Decision:**

Introduce a Card class with private attributes, a constructor and public getter methods.

**Justification:**

This approach provides controlled access to card information and supports encapsulation, maintainability and future extension.
Although a struct can also support encapsulation in C++, the class was selected to establish a consistent object-oriented structure.

### Implementation

**Before:**

```cpp
struct Card {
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

The Card class was introduced using Card.h and Card.cpp, separating the class declaration from its implementation.

A constructor was implemented to initialise the card attributes:

```cpp
Card::Card(char cardValue, std::string cardSuit, bool cardCharge)
{
    value = cardValue;
    suit = cardSuit;
    charge = cardCharge;
}
```

Getter methods provide access to card information without exposing the private attributes directly.
The const keyword prevents getter methods from modifying the object's ordinary data members.
Doxygen documentation comments were added to explain the class and its methods.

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

The prototype successfully compiled and executed using C++14.
The baseline testing identified compatibility and functional limitations, including duplicate card generation.
These findings establish the starting point for subsequent improvements.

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
/**
 * @brief Randomises the order of cards in the deck.
 * @param flux_deck Reference to the deck of card pointers.
 */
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

The improved implementation resolves the C++20 compatibility issue while preserving the original pointer-based approach.
Compilation was successful. Runtime verification remains pending.
The C4244 warning will be addressed during the deck generation improvement to avoid unnecessary refactoring.
See Test 01 in [Testing Documentation](../testing/testing.md).

## 5. Card Class Integration – 23/12/2026

### Problem Analysis
The Card class had previously been implemented, but the main application continued to use the original Card struct. This resulted in conflicting Card definitions and prevented the application from benefiting from encapsulation.
The original implementation accessed card attributes directly, whereas the new class requires access through public getter methods.

### ADR-003 – Card Class Integration

**Decision:** Replace the original Card struct with the existing Card class and access card attributes through public getter methods.

**Justification:** This approach supports encapsulation, maintainability and separation of responsibilities while preserving the original pointer-based implementation. Retaining the existing function names, parameters and gameplay logic reduces unnecessary changes.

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

The original card allocation statement was retained because it correctly invokes the Card constructor. Existing comments were updated, and Doxygen documentation was added to improve readability and maintainability.

### Evaluation
The Card class was successfully integrated while preserving the original gameplay behaviour. The improved implementation provides controlled access to card attributes without changing the existing vector of card pointers.
Compilation and runtime verification were successful. However, duplicate card generation, missing memory deallocation and the C4244 warning remain outstanding.

See Tests 05 and 06 in [Testing Documentation](../testing/testing.md).