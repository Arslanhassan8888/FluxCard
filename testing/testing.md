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

**Solution:** Pending.

**Retest:** Pending.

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
This established a working baseline but did not resolve
the C++20 compatibility issue.

---

### Test 03 – Original Prototype Execution

**Test:** Verify that the original prototype runs and
displays cards and a round winner.

**Method:** Developer PowerShell.

```powershell
& "$env:TEMP\FluxBaseline.exe"
```

**Result:** PASS

The program displayed five cards before shuffling, five
cards after shuffling and announced the computer as
the winner.

---

### Test 04 – Card Uniqueness

**Test:** Check whether the generated cards are unique.

**Method:** Manual inspection of the output from Test 03.

**Result:** FAIL

**Problem encountered:**

The card B of Venus with a negative charge appeared twice.
The game requires 50 unique cards.

**Solution:** Pending.

**Retest:** Pending.