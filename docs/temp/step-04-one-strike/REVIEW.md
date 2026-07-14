# Review: Step 04 - One Strike

## Summary
Implemented strike scoring (single strike in frame 1 followed by a normal frame 2, rest gutter), with a bounds-safe roll cursor that advances by 1 on a strike and 2 otherwise.

## Mapping to PLAN.md
- Test scenario matches plan exactly: rolls `10, 3, 4, 0×16` (19 rolls), expected total 24 (frame 1 = 17, frame 2 = 7, rest 0). Test: `GameTest.OneStrikeAddsNextTwoRollsAsBonus`.
- GREEN implementation follows the plan's prescribed design in `Game.cpp`:
  - New `rollAt(rolls, index)` helper (anonymous namespace) returns 0 for out-of-range indices instead of using unchecked `operator[]`.
  - `score()` now uses an explicit `rollIndex` cursor: advances by 1 for a strike (`first == 10`), by 2 otherwise — replacing the prior unconditional `+= 2`.
  - Strike bonus computed as `10 + rollAt(rollIndex+1) + rollAt(rollIndex+2)`, a real formula over subsequent rolls (not a literal/faked constant).
  - Existing spare logic preserved, now also routed through the bounds-safe helper.
- Plan explicitly scoped out multi/consecutive strikes and 10th-frame special rules — confirmed not implemented, consistent with plan.
- No deviations from PLAN.md found.
- Plan's step-03 residual concern (unchecked `rolls_[...]` reads) is addressed here via `rollAt`, as the plan intended.

## Refactoring
- None needed. Refactor pass reviewed `Game.cpp`/`Game.h`/`GameTest.cpp` and judged the current cursor + bounds-safe-helper design already clear and appropriately scoped, deferring further abstraction since consecutive-strike and 10th-frame rules in later steps will likely reshape this logic again.
- No files changed in refactor step (`filesChanged: []`).

## Final Test Status
- Build: PASS (Debug/x64 and Debug/x86 rebuild, 0 errors/0 warnings, verified independently by verifier and again after refactor review).
- Tests: PASS — all 4 tests green on both platforms:
  - `GameTest.AllGutterBallsScoresZero`
  - `GameTest.AllOnesScoresTwenty`
  - `GameTest.OneSpareAddsNextRollAsBonus`
  - `GameTest.OneStrikeAddsNextTwoRollsAsBonus` (new this step)

## Residual Concerns
- Consecutive/multiple strikes and 10th-frame special rules remain unimplemented — expected, deferred to future steps per plan.
- `rollAt`'s current design is scoped to single-strike lookahead of 2 rolls; will need re-verification once consecutive strikes require chained/nested bonus lookups (e.g. bonus rolls that are themselves strikes).
