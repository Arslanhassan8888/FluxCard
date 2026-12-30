# Flux Deck – Testing

## Baseline Testing – 23/12/2026

### Test 01 – C++20 Compilation

**Test:** Compile the existing project using C++20.

**Method:** Visual Studio – Ctrl + Shift + B.

**Result:** FAIL

**Problem encountered:**

- E0020 and C3861: random_shuffle was not recognised.
- C4244: Possible data loss when converting time_t to
  unsigned int.

![Compilation errors](evidence/TC-001-build-failure.png)

**Solution:**

Replaced random_shuffle() with std::shuffle() using
std::random_device and std::mt19937.

**Retest:** PASS – The project compiled successfully
using C++20 with no compilation errors.

The C4244 warning was subsequently resolved by removing the obsolete random seed initialisation during the deck generation improvement. See Test 07.

![Successful compilation](evidence/TC-001-retest-success.png)

---

### Test 02 – C++14 Compilation

**Test:** Compile the original prototype without modifying
the supplied code.

**Method:** Developer PowerShell.

```powershell
cl /std:c++14 /EHsc flux_cards.cpp /Fo"$env:TEMP\FluxBaseline.obj" /Fe"$env:TEMP\FluxBaseline.exe"
```

**Result:** PASS

The original prototype compiled successfully using C++14.
This established a working baseline without modifying
the original source code.

![Successful C++14 compilation](evidence/TC-002-build-success.png)

---

### Test 03 – Original Prototype Execution

**Test:** Verify that the original prototype runs and
displays cards and a round winner.

**Method:** Developer PowerShell.

```powershell
& "$env:TEMP\FluxBaseline.exe"
```

**Result:** PASS

The initial test displayed five cards before shuffling,
five cards after shuffling and announced the computer
as the winner.

![Original prototype output](evidence/TC-003-prototype-output.png)

---

### Test 04 – Card Uniqueness

**Test:** Check whether the generated cards are unique.

**Method:** Manual inspection of the program output during Tests 03 and 06.

**Result:** FAIL

**Problem encountered:**

Two identical cards (A of Venus with a positive charge) appeared in the shuffled deck during Test 06. This confirms that the current random generation algorithm does not guarantee 50 unique cards.

**Evidence:**

![Duplicate card generation](evidence/TC-006-card-integration-runtime.png)

**Solution:**

Replaced random card generation with nested loops to generate every combination of letter, planet and charge exactly once.

**Retest:** PASS

The deck now contains 50 cards, and the displayed combinations show systematic generation without visible duplicates. See Test 09.

## Card Class Integration – 23/12/2026

### Test 05 – Card Class Compilation

**Test:** Verify that the Card class is correctly integrated into the existing application.

**Method:** Build the project using Visual Studio (Ctrl + Shift + B).

**Result:** PASS

Both Card.cpp and flux_cards.cpp compiled successfully. The private attribute access errors were resolved using getter methods. The previously identified C4244 warning remains.

**Evidence:**

![Card class compilation](evidence/TC-005-card-integration-build.png)

---

### Test 06 – Card Class Runtime Verification

**Test:** Verify that the existing functionality continues working after integrating the Card class.

**Method:** Execute the compiled application using Developer PowerShell.

```powershell
.\x64\Debug\FluxCard.exe
```

**Result:** PASS

The application displayed cards before and after shuffling and correctly announced the human player as the winner according to the existing comparison logic.

**Evidence:**

![Card class runtime verification](evidence/TC-006-card-integration-runtime.png)

## Deck Generation and Integration – 23/12/2026

### Test 07 – Deck Class Compilation

**Test:** Verify that the Deck class compiles successfully and the original C4244 warning is resolved.

**Method:** Visual Studio – Ctrl + Shift + B.

**Result:** PASS

The project compiled successfully without reported errors or warnings. Removing the obsolete random seed initialisation resolved the C4244 warning.

![Successful Deck compilation](evidence/TC-007-deck-build-success.png)

---

### Test 08 – Deck Class Integration

**Test:** Verify that the existing gameplay functionality works after transferring deck management into the Deck class.

**Method:** Execute the application using Developer PowerShell.

**Result:** PASS

The application successfully created and shuffled the deck, displayed card information and announced the correct winner according to the existing comparison logic.

![Deck integration output](evidence/TC-008-deck-integration-runtime.png)

---

### Test 09 – Deck Generation Verification

**Test:** Verify that the improved generation algorithm creates a complete deck of 50 unique cards.

**Method:** Display all cards and the total deck size. Manually inspect the generated combinations before shuffling.

**Result:** PASS

The deck contained exactly 50 unique cards. Manual inspection confirmed that each planet contained all five letters with both positive and negative charges.

![Deck generation verification](evidence/TC-009-deck-generation-verification.png)

## Card Drawing and Value Validation – 24/12/2026

### Test 10 – Card Value Initialisation

**Test:** Verify the correct initialisation of numerical card values.

**Method:** Visual Studio compilation and Error List inspection.

**Result:** FAIL – Code analysis warnings.

**Problem encountered:**

C6001 warnings identified the potential use of an uninitialised int_value variable when an invalid card letter was supplied.

**Solution:**

Initialised int_value to zero and introduced validation to prevent invalid card values from being used during gameplay.

**Retest:** PASS – The project compiled successfully without reported warnings.

![Successful compilation](evidence/TC-010-card-value-retest-success.png)

---

### Test 11 – Card Drawing

**Test:** Verify that drawing two cards reduces the available deck size from 50 to 48.

**Method:** Execute the application using Developer PowerShell.

```powershell
.\x64\Debug\FluxCard.exe
```

**Result:** PASS

The deck contained 50 cards before and after shuffling. Following the round, 48 cards remained available. The application completed successfully without
observed runtime errors.

![Successful card drawing](evidence/TC-011-card-drawing-success.png)

## Player and Hand Management - 24/12/2026

### Test 12 – Player Class Compilation

**Test:** Verify that the Player class compiles successfully and is correctly integrated into the existing application.

**Method:** Visual Studio – Ctrl + Shift + B.

**Result:** PASS

The Player class compiled successfully without reported errors or warnings.

![Successful Player compilation](evidence/TC-012-player-build-success.png)

---

---

### Test 13 - Initial Card Dealing

**Test:** Verify that five cards are dealt to each player and removed from the available deck.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the output.

**Result:** PASS

Both players received five cards, reducing the available deck from 50 to 40 cards. The application completed successfully with exit code 0.

![Successful initial card dealing](evidence/TC-013-initial-card-dealing.png)

---
### Test 14 – Player Hand Display

**Test:** Verify that the human player's hand displays all available cards with their letter, planet and charge.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and manually inspect the displayed hand.

**Result:** PASS

The human player's five cards were correctly displayed with numbered positions, letters, planet names and positive or negative charges. Both players retained five cards, and 40 cards remained in the deck.

![Player hand display](evidence/TC-014-player-hand-display.png)

---

### Test 15 – Card Selection and Input Validation

**Test:** Verify that invalid card selections are rejected and that a valid selection removes the corresponding card from the player's hand.

**Method:** Execute the application using Visual Studio (Ctrl + F5). Enter invalid selections 0 and 10, followed by the valid selection 2.

**Result:** PASS

Both invalid selections were rejected, and the application requested a valid input. Selecting card 2 correctly retrieved and removed the corresponding card, reducing the human player's hand from five cards to four.

![Card selection and input validation](evidence/TC-015-card-selection-validation.png)

---

### Test 16 – Single-Round Gameplay and Card Replacement

**Test:** Verify that both players can play a card and receive a replacement after the round.

**Method:** Visual Studio – Ctrl + F5. Select card 2 and manually inspect the round output, hand sizes and remaining deck size.

**Result:** PASS

Both players successfully played a card, and the original letter comparison correctly determined a draw. Both hands decreased from five cards to four before 
replacement cards restored them to five. The available deck decreased from 40 to 38 cards, and the updated human player's hand was displayed.

![Single-round gameplay and card replacement](evidence/TC-016-single-round-replacement.png)

## Game Rules Implementation – 24/12/2026

### Test 17 – Odd-Round Adjustment

**Test:** Verify that card values decrease by one during odd rounds and that a value below A results in an automatic loss.

**Method:** Visual Studio – Ctrl + F5. Set the round number to 1 and select a card with the letter A.

**Result:** PASS

The human's card decreased from numerical value 1 to 0, while the computer's card decreased from 4 to 3. The computer correctly won automatically. Replacement cards were dealt successfully.

![Odd-round adjustment](evidence/TC-017-odd-round-adjustment.png)

---

### Test 18 – Even-Round Adjustment

**Test:** Verify that card values increase by one during even rounds and that a value above E results in an automatic loss.

**Method:** Visual Studio – Ctrl + F5. Temporarily set the round number to 2 and select a card with the letter E.

**Result:** PASS

The human's card increased from numerical value 5 to 6, while the computer's card increased from 1 to 2. The computer correctly won automatically. Replacement cards were dealt successfully.

![Even-round adjustment](evidence/TC-018-even-round-adjustment.png)

## Planetary Comparison – 28/12/2026

### Test 19 – Identical Planetary Suits

**Test:** Verify that neither player receives a planetary bonus when both cards belong to the same planet.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the adjusted values and planetary bonuses.

**Result:** PASS

Both players played Venus cards and correctly received no planetary bonus. The adjusted values remained 2 and 4, resulting in a computer victory. Replacement cards were dealt successfully.

![Identical planetary comparison](evidence/TC-019-identical-planet-comparison.png)

---

### Test 20 – Narrow Planetary Victory

**Test:** Verify that a narrow planetary victory increases the winning card's adjusted value by one.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the planetary bonuses and adjusted values.

**Result:** PASS

Jupiter achieved a narrow victory against Saturn. The computer correctly received a +1 bonus, increasing its adjusted value from 3 to 4. The human's adjusted value remained 2, resulting in a computer victory.

![Narrow planetary victory](evidence/TC-020-narrow-planetary-victory.png)

---

### Test 21 – Decisive Planetary Victory

**Test:** Verify that a decisive planetary victory increases the winning card's adjusted value by two.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the planetary bonuses and final adjusted values.

**Result:** PASS

Venus achieved a decisive victory against Jupiter. The computer correctly received a +2 bonus, increasing its adjusted value from 1 to 3. However, the human retained the higher adjusted value of 4 and correctly won the round.

![Decisive planetary victory](evidence/TC-021-decisive-planetary-victory.png)

---

### Test 22 – Circular Planetary Comparison

**Test:** Verify that planetary relationships are correctly calculated across the circular sequence boundary.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the planetary bonuses when Saturn is compared against Venus.

**Result:** PASS – Planetary comparison.

Saturn correctly received a +2 bonus against Venus, demonstrating that modular arithmetic handles circular planetary relationships. The human's adjusted value increased from 2 to 4, matching the computer's adjusted value.

The application reported a draw based on equal numerical values. Charge comparison was not implemented at the time of testing.

![Circular planetary comparison](evidence/TC-022-circular-planetary-comparison.png)

## Final Card Comparison – 28/12/2026

### Test 23 – Post-Bonus Value Boundary

**Test:** Verify that an adjusted card value above E remains valid after applying a planetary bonus.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the adjusted values and round result.

**Result:** PASS

The computer played E of Mercury against B of Mars. After the odd-round adjustment, the computer's value decreased from 5 to 4. A decisive planetary victory then increased its value to 6.

The application correctly accepted the value above E and announced the computer as the winner.

![Post-bonus value boundary](evidence/TC-023-post-bonus-value-boundary.png)

---

### Test 24 – Identical-Charge Draw

**Test:** Verify that a draw is declared when both cards have equal adjusted numerical values and identical charges.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and inspect the final adjusted values, charges and round result.

**Result:** PASS

The human played D of Venus and the computer played B of Saturn. Following the round adjustment and planetary comparison, both cards had an adjusted value of 3 and a negative charge.

The application correctly declared a draw.

![Identical-charge draw](evidence/TC-024-identical-charge-draw.png)

---

### Test 25 – Odd-Round Charge Comparison

**Test:** Verify that a negative charge wins when both cards have equal adjusted values during an odd round.

**Method:** Visual Studio – Ctrl + F5. Temporarily disable deck shuffling and select the computer's second card to establish reproducible testing conditions.
Set the round number to 1 and select card 2.

**Result:** PASS

The human played D of Saturn (Negative), while the computer played D of Saturn (Positive). Both numerical values decreased from 4 to 3. 
Neither player received a planetary bonus because both cards belonged to Saturn.

The human correctly won through charge comparison, confirming that negative charges take precedence during odd rounds when adjusted values are equal.

Replacement cards were dealt successfully.

![Odd-round charge comparison](evidence/TC-025-odd-round-charge-comparison.png)

---

### Test 26 – Even-Round Charge Comparison

**Test:** Verify that a positive charge wins when both cards have equal adjusted values during an even round.

**Method:** Visual Studio – Ctrl + F5. Maintain the controlled testing conditions established in Test 25. Temporarily set the round number to 2 and select card 2.

**Result:** PASS

The human played D of Saturn (Negative), while the computer played D of Saturn (Positive).
Both numerical valuesincreased from 4 to 5. Neither player received a planetary bonus because both cards belonged to Saturn.

The computer correctly won through charge comparison, confirming that positive charges take precedence during even rounds when adjusted values are equal.

Replacement cards were dealt successfully.

![Even-round charge comparison](evidence/TC-026-even-round-charge-comparison.png)

## Score Management – 29/12/2026

### Test 27 – Computer Victory Scoring

**Test:** Verify that the computer receives one point after winning a round.

**Method:** Visual Studio – Ctrl + F5. Select card 3 and inspect the round outcome and scoreboard.

**Result:** PASS

The computer achieved a final adjusted value of 5 against the human player's value of 4. The computer received one point, while the human player's score remained zero.

![Computer victory scoring](evidence/TC-027-computer-victory-scoring.png)

---

### Test 28 – Human Victory Scoring

**Test:** Verify that the human player receives one point after winning a round.

**Method:** Visual Studio – Ctrl + F5. Select card 4 and inspect the round outcome and scoreboard.

**Result:** PASS

The human achieved a final adjusted value of 6 against the computer's value of 1. The human received one point, while the computer's score remained zero.

![Human victory scoring](evidence/TC-028-human-victory-scoring.png)

---

### Test 29 – Automatic Victory Scoring

**Test:** Verify correct point allocation when one card falls outside the permitted range.

**Method:** Visual Studio – Ctrl + F5. Select a card with the letter A during Round 1.

**Result:** PASS

The human's adjusted value decreased to zero, while the computer's adjusted value was 4. The computer automatically won and received one point. Further comparison stages were correctly skipped.

![Automatic victory scoring](evidence/TC-029-automatic-victory-scoring.png)

---

### Test 30 – Automatic Draw Scoring

**Test:** Verify that neither player receives a point when both adjusted values fall outside the permitted range.

**Method:** Controlled manual testing. Temporarily disable shuffling, set the computer's card index to 4 and select card 5 during Round 1.

**Result:** PASS

Both players played A of Saturn with opposite charges. Both adjusted values decreased to zero, resulting in an automatic draw. Neither player received a point.

![Automatic draw scoring](evidence/TC-030-automatic-draw-scoring.png)

---

### Test 31 – Charge-Based Victory Scoring

**Test:** Verify that the winner of a charge comparison receives one point.

**Method:** Controlled manual testing. Keep shuffling disabled, set the computer's card index to 1 and select card 2 during Round 1.

**Result:** PASS

Both players played D of Saturn with opposite charges. Their final adjusted values were equal at 3. The human's negative charge correctly determined the winner, resulting in scores of 1 and 0.

![Charge-based victory scoring](evidence/TC-031-charge-victory-scoring.png)

---

### Test 32 – Identical-Charge Draw Scoring

**Test:** Verify that both players receive one point when their final adjusted values and charges are identical.

**Method:** Controlled manual testing using predetermined cards. Temporarily modify the computer's hand and select card 1 during Round 1.

**Result:** PASS

The human played E of Saturn (Negative), while the computer played D of Jupiter (Negative). Following planetary comparison, both final adjusted values were 4.
Both players correctly received one point.
The initial available deck contained 37 cards due to the temporary controlled testing preparation. Normal gameplay was restored following testing.

![Identical-charge draw scoring](evidence/TC-032-identical-charge-draw-scoring.png)

## Multiple-Round Gameplay and Game Termination – 29/12/2026

### Test 33 – Multiple-Round Gameplay and Cumulative Scoring

**Test:** Verify automatic round progression and cumulative scoring.

**Method:** Visual Studio – Ctrl + F5. Complete two consecutive rounds and inspect the round numbers, scores and deck size.

**Result:** PASS

The application automatically progressed through consecutive rounds and correctly applied odd and even round adjustments.
Scores progressed from 0–1 to 1–1, while the available deck decreased from 40 to 36 cards.

![Round 1 gameplay](evidence/TC-033-multiple-round-gameplay-1.png)

![Round 2 gameplay](evidence/TC-033-multiple-round-gameplay-2.png)

---

### Test 34 – Round Count Validation

**Test:** Verify that invalid round counts are rejected and valid selections are accepted.

**Method:** Visual Studio – Ctrl + F5. Enter 0, 21, abc and 3.

**Result:** PASS

The application correctly rejected out-of-range values and non-numerical input. Entering 3 successfully started the game.

![Round count validation](evidence/TC-034-round-count-validation.png)

---

### Test 35 – Game Termination and Overall Winner

**Test:** Verify automatic game termination and overall winner determination based on cumulative scores.

**Method:** Visual Studio – Ctrl + F5. Select three rounds, complete the game and inspect the final scores.

**Result:** PASS

The application completed exactly three rounds and correctly announced the human player as the overall winner with a score of 2–1. Both players retained five cards,
and 34 cards remained available in the deck.

![Game termination and overall winner](evidence/TC-035-game-termination-and-overall-winner.png)

## Discard Pile Management and Card Recycling – 29/12/2026

### Test 36 – Discard Pile Management

**Test:** Verify that played cards are transferred to the discard pile and that replacement cards maintain both players' hand sizes.

**Method:** Execute the application using Visual Studio (Ctrl + F5).Complete three rounds and inspect the available deck size, discard pile size and player hand sizes.

**Result:** PASS

The discard pile increased from 2 to 4 and then 6 cardsacross three rounds. The available deck decreased from 38 to 36 and then 34 cards.

Both players retained five cards after each round. All 50 cards were accounted for across the deck, discard pile and player hands.

![Discard pile management](evidence/TC-036-discard-pile-management.png)

---

### Test 37 – Automatic Card Recycling

**Test:** Verify that discarded cards are automatically recycled when the available deck is exhausted, allowing gameplay to continue beyond 20 rounds.

**Method:** Execute the application using Visual Studio (Ctrl + F5). Select 21 rounds and play the first available card in each round.

**Result:** PASS

After Round 20, the available deck contained zero cards, while the discard pile contained 40 cards. Both players retained five cards.

The application automatically recycled the discarded cards and displayed a confirmation message.

![Deck exhaustion and recycling](evidence/TC-037-card-recycling-before.png)

Round 21 completed successfully. The available deck contained 38 cards, the discard pile contained 2 cards, and both players retained five cards.

All 50 cards were accounted for. The computer was correctly announced as the overall winner with a final score of 13–9.

![Successful card recycling](evidence/TC-037-card-recycling-after.png)

## Memory Management Verification – 29/12/2026

### Test 38 – Dynamic Memory Deallocation

**Test:** Verify that dynamically allocated memory is released following normal game completion.

**Method:** Temporarily introduce the Visual C++ CRT debug function _CrtDumpMemoryLeaks() in flux_cards.cpp.

Execute the application using Visual Studio in Debug mode (F5),complete three rounds and inspect the memory verification result.

**Result:** PASS

The application completed successfully with exit code 0.The CRT debug heap reported no memory leaks following the destruction of the game objects.
No outstanding memory allocations were detected during the tested scenario.
The temporary diagnostic code was removed following verification.

![Memory management verification](evidence/TC-038-memory-management-verification.png)

## Score-Based Game Termination – 30/12/2026

### Test 39 – Score-Based Game Termination

**Test:** Verify that gameplay continues automatically until a player reaches the winning score of 10 points with a higher score than the opponent.

**Method:** Execute the application using Visual Studio (Ctrl + F5) and complete the game without selecting a predetermined number of rounds.

**Result:** PASS

The application started without requesting the number of rounds. Gameplay continued until the computer reached 10 points, while the human player accumulated 5 points.
The computer was correctly announced as the overall winner, and the application terminated successfully with exit code 0.
Both players retained five cards, with 10 cards remaining in the available deck and 30 cards in the discard pile.
All 50 cards were accounted for.
The continuation of gameplay when both scores reach or exceed 10 points simultaneously was not exercised in this test.

![Score-based game termination](evidence/TC-039-score-based-game-termination.png)

## Intelligent Computer Opponent – 30/12/2026

### Test 40 – Tactical Card Selection

**Test:** Verify that the computer selects the highest valid adjusted card value and avoids cards that cause automatic losses.

**Method:** Temporarily display the computer's hand and selected card index during gameplay.

**Result:** PASS

During Round 2, both E cards exceeded the permitted range following the even-round adjustment.
The computer correctly selected D of Jupiter (Negative), with an adjusted value of 5, instead of either unsuitable E card.

![Tactical card selection](evidence/TC-040-ai-valid-card-selection.png)

---

### Test 41 – Odd-Round Charge Preference

**Test:** Verify that the computer prefers a negative charge when the highest valid adjusted card values are equal during an odd round.

**Method:** Inspect the computer's available cards and selected card during Round 3.

**Result:** PASS

The computer held E of Jupiter (Positive) and E of Saturn (Negative), both with an adjusted value of 4.

The algorithm correctly selected E of Saturn (Negative), demonstrating the expected odd-round charge preference.

![Odd-round charge preference](evidence/TC-041-ai-charge-preference.png)

---

### Test 42 – AI Boundary Testing

**Test:** Verify positive charge preference during even rounds and fallback selection when all available cards cause automatic losses.

**Method:** Temporarily replace the main function with controlled test cases using predefined Card objects and Player hands.

**Result:** PASS

The even-round test correctly selected the positive D card instead of the negative D card.
The fallback test correctly selected the first available card when all cards were unsuitable.
Both controlled tests passed, and the application terminated successfully with exit code 0.
The temporary testing code and diagnostic output were removed following verification.

![AI boundary testing](evidence/TC-042-ai-boundary-testing.png)