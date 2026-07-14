# Review: Step 03 - One Spare

## Summary

Adds spare-bonus scoring: `Game::score()` now walks rolls frame-by-frame
(10 frames, 2 rolls each) and adds the next roll's pins as a bonus whenever
a frame's two rolls sum to 10.

## Mapping to PLAN.md

- Plan called for a RED test `GameTest.OneSpareAddsNextRollAsBonus` using the
  scenario: Frame 1 = `5,5` (spare), Frame 2 = `3,0`, Frames 3-10 = `0,0`
  (gutter), expecting total `16`. -- Implemented exactly as specified in
  `bowling2/GameTest.cpp`.
- Plan noted the naive prior summation (`13`) would diverge from the
  spec-correct answer (`16`), making the test genuinely RED. Verifier
  confirmed the GREEN implementation is real frame-walking logic, not a
  hardcoded value, so this held true.
- Plan explicitly scoped out multiple spares, strikes, and 10th-frame
  special rules for a future step. `Game.cpp`'s `score()` matches this
  scope: it only handles the single-spare-bonus case, no strike detection,
  no 10th-frame special-casing.
- No deviations from plan identified.

## Refactoring

- None needed (per refactor report). Reviewer judged the frame-by-frame
  walk with spare-bonus addition as already minimal and clear, and declined
  to introduce helpers (e.g., `isSpare()`, a `Frame` struct) as premature
  abstraction ahead of strike/10th-frame behavior that doesn't exist yet.
- No files changed during refactor step.

## Test Status

- Build: pass (Debug|x64 and Debug|x86, 0 warnings/errors).
- Tests: pass — all 3 tests green (`AllGutterBallsScoresZero`,
  `AllOnesScoresTwenty`, `OneSpareAddsNextRollAsBonus`).

## Residual Concerns for Human Attention

- `Game::score()` accesses `rolls_[rollIndex + 1]` / `rolls_[rollIndex + 2]`
  with no bounds checking; this will index out of range once strikes or a
  bare final frame are exercised (out of scope for this step, but worth
  watching as strike/10th-frame steps land).
- No frame/pin-count validation exists (by design, per kata constraints in
  CLAUDE.md), so this is expected, not a bug.
- Current logic only supports a single non-strike spare pattern; multiple
  spares, consecutive spares, and strikes are untested and unimplemented —
  consistent with plan's stated scope, but the design will need real
  extension (not just more test cases) in upcoming steps.
