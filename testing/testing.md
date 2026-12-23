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

The C4244 warning remains and will be addressed during
the deck generation improvement.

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

**Solution:** Pending.

**Retest:** Pending.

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