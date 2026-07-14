# Architecture: Phase 01 - open-frames-full-game

## Scope recap

This phase adds test coverage only. It does not add or change any
production module, class, or interface. The existing `Game` class
(`bowling2/Game.h`, `bowling2/Game.cpp`) and its frame-cursor / `rollAt()`
scoring algorithm are expected to already satisfy every scenario this
phase specifies (per `docs/temp/bowling-scoring/01-open-frames-full-game/REQUIREMENT.md`
and the phase's non-goals). The design below is therefore a test design,
not a code design — but it is written with the same rigor: precise test
data, precise expected values, and precise placement so the
implementer/test-writer needs to make no further decisions.

## File touched

- `bowling2/GameTest.cpp` — append new `TEST(GameTest, ...)` case(s) after
  the existing `PerfectGameScoresThreeHundred` test (line 49) and before
  the `main(...)` entry point (currently line 51). No other file changes
  are anticipated (see "Contingency" below for the only condition under
  which `Game.h`/`Game.cpp` would be touched).

## Test design

### Test case 1: `OpenFramesWithVariedPinCountsSumsAllRolls`

A single `TEST(GameTest, OpenFramesWithVariedPinCountsSumsAllRolls)` that
rolls exactly 20 pin values (10 frames x 2 rolls), covering all the
required edge conditions from the requirement in one game, then asserts
`game.score()` equals the flat sum of those 20 rolls.

Frame-by-frame pin plan (each pair sums to <= 9, i.e. genuinely open,
per the "no frame may sum to 10" constraint):

| Frame | Rolls  | Sum | Note                                        |
|------:|--------|----:|----------------------------------------------|
| 1     | 3, 4   | 7   | baseline varied values                       |
| 2     | 6, 2   | 8   | varied values                                 |
| 3     | 0, 9   | 9   | boundary case: sums to 9, not 10 -> no spare bonus |
| 4     | 0, 7   | 7   | zero-first-roll case: must sum correctly, not be skipped |
| 5     | 5, 4   | 9   | second boundary-9 frame in a different shape (order swapped vs frame 3) |
| 6     | 7, 1   | 8   | varied values                                 |
| 7     | 2, 6   | 8   | varied values (reordering of frame 2's pair to confirm order-sensitivity is irrelevant to open scoring) |
| 8     | 4, 3   | 7   | varied values                                 |
| 9     | 1, 8   | 9   | third boundary-9 frame                        |
| 10    | 3, 5   | 8   | final frame, open, exactly 2 rolls, no bonus roll |

Roll sequence passed to `game.roll(...)`, in order:
`3, 4, 6, 2, 0, 9, 0, 7, 5, 4, 7, 1, 2, 6, 4, 3, 1, 8, 3, 5`
(20 values total — verify count before finalizing the test body).

Expected total = flat sum of all 20 rolls =
7 + 8 + 9 + 7 + 9 + 8 + 8 + 7 + 9 + 8 = **80**.

The test body must show this arithmetic explicitly, e.g. as a comment
per frame (as tabulated above) and/or as a named constant computed from
the per-frame sums, so the expected value is independently verifiable
without re-deriving it from `Game`'s own logic. Example structure:

```cpp
TEST(GameTest, OpenFramesWithVariedPinCountsSumsAllRolls) {
    Game game;
    // Frame 1: 3+4=7
    game.roll(3);
    game.roll(4);
    // Frame 2: 6+2=8
    game.roll(6);
    game.roll(2);
    // Frame 3: 0+9=9 (boundary: sums to 9, must NOT trigger spare bonus)
    game.roll(0);
    game.roll(9);
    // Frame 4: 0+7=7 (zero-first roll must still be summed, not skipped)
    game.roll(0);
    game.roll(7);
    // Frame 5: 5+4=9 (boundary case again, different pin split)
    game.roll(5);
    game.roll(4);
    // Frame 6: 7+1=8
    game.roll(7);
    game.roll(1);
    // Frame 7: 2+6=8
    game.roll(2);
    game.roll(6);
    // Frame 8: 4+3=7
    game.roll(4);
    game.roll(3);
    // Frame 9: 1+8=9 (boundary case again)
    game.roll(1);
    game.roll(8);
    // Frame 10: 3+5=8 (open 10th frame, exactly 2 rolls, no bonus)
    game.roll(3);
    game.roll(5);

    // Expected = flat sum of all 20 rolls (no spares/strikes present):
    // 7 + 8 + 9 + 7 + 9 + 8 + 8 + 7 + 9 + 8 = 80
    EXPECT_EQ(80, game.score());
}
```

This single test satisfies every requirement bullet:
- Varied, non-uniform per-frame pin counts across frames (no pair
  repeated 10 times; several distinct pairs used: 3+4, 6+2, 0+9, 0+7,
  5+4, 7+1, 2+6, 4+3, 1+8, 3+5).
- A zero-first, non-zero-second frame (frame 4: `0, 7`).
- Multiple frames summing to exactly 9 (frames 3, 5, 9), confirming the
  `first + second == 10` boundary in `Game::score()` (`bowling2/Game.cpp`
  line 31) is never accidentally triggered at 9.
- No frame sums to 10, no roll is 10.
- Exactly 20 rolls, no 10th-frame bonus rolls.
- Expected value independently computed as the flat sum, matching the
  defined behavior of an all-open game.

No second test case is required to satisfy the requirement's coverage
bullets, since all of them are satisfiable within one game/one test;
the requirement's "one or more" wording is permissive but does not
mandate more than one when a single well-constructed case covers every
listed condition. This keeps the change minimal.

## Interaction with existing code (traceability)

- `Game::roll(int pins)` (`bowling2/Game.cpp` line 6): appends to
  `rolls_`; no change needed, the test only calls this 20 times with
  varied arguments.
- `Game::score()` (`bowling2/Game.cpp` lines 19-37): for each of the 10
  frames, since no `first == 10` (strike) and no `first + second == 10`
  (spare) ever occurs in this test's data, every frame falls through to
  the plain `total += first + second;` path with `rollIndex += 2` each
  time — i.e., exactly the "open frame" code path this phase is meant to
  exercise across varied, non-repeating values (as opposed to the
  already-tested uniform 0s and 1s in `AllGutterBallsScoresZero` /
  `AllOnesScoresTwenty`, `bowling2/GameTest.cpp` lines 4-18).
- No interaction with the bonus-lookahead branches (spare/strike) is
  expected or exercised; those remain covered by the existing
  `OneSpareAddsNextRollAsBonus`, `OneStrikeAddsNextTwoRollsAsBonus`, and
  `PerfectGameScoresThreeHundred` tests and by later phases 02-03.

## Contingency: if the test unexpectedly fails (RED)

The requirement and phase design both state the current algorithm is
expected to already pass. If the test-writer/implementer runs this new
test and it fails against the current `Game.cpp`, the only permitted fix
is the minimal change needed to make the open-frame summation path
correct for varied values — e.g. an off-by-one in `rollIndex` advancement
or in `rollAt` bounds-checking. Any such fix must not touch the
spare/strike bonus branches (lines 24-33), since no test in this phase
exercises them, per the requirement's explicit non-goal. If this occurs,
document the discrepancy and the fix in the implementation step's notes
rather than silently expanding this architecture's scope.

## Deferred / intentionally out of scope

- Spares and strikes anywhere in test data (phases 02, 03).
- 10th-frame bonus-roll shapes: spare-then-1-bonus, strike-then-2-bonus
  (phase 04).
- Any production validation/error handling — not part of the kata scope
  per `CLAUDE.md` and `docs/REQUIREMENT.md`.
- A second/third test case with alternate pin distributions — judged
  unnecessary since one test already covers every required condition;
  can be revisited if review feedback asks for more redundancy.
