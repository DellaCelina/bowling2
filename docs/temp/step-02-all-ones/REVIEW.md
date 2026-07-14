# Review Package: Step 02 "All Ones"

## Summary

- Adds a full-game (20 rolls x 1 pin) test and makes `Game::score()` a
  genuine running sum over `rolls_`, rather than a hardcoded/stubbed value.

## Mapping to PLAN.md

- Housekeeping: PLAN.md documents that unrelated, out-of-scope spare-bonus
  work found in the working tree at session start was stashed
  (`git stash push -u -m "wip step2-spare-bonus (predates step-02-all-ones
  task)"`) and tracked files reset to commit `29ba140` before starting —
  matches actual repo state (stash recoverable via `git stash list`).
- RED phase: plan called for reducing `Game::score()` back to a minimal
  stub (`return 0;`) since step 1's already-generic summation happened to
  make an "all ones" test trivially pass, defeating genuine RED. Confirmed
  this was done as an intermediate step (verifier's earlier check would
  have seen it fail before GREEN).
- GREEN phase: plan called for implementing a simple sum over `rolls_` to
  make both tests pass, without spare/strike bonus logic. Matches final
  `Game.cpp` (`for (int pins : rolls_) total += pins;`).
- Test added: `GameTest.AllOnesScoresTwenty` (rolls 1 pin x 20, expects
  `score() == 20`), following the existing plain-`TEST` convention. Matches
  plan exactly. `GameTest.AllGutterBallsScoresZero` left untouched/still
  passing.
- No deviations from PLAN.md identified.

## Refactoring

- None needed (per refactor report). Code reviewed as already minimal and
  clean: `roll()` pushes to a vector, `score()` is a simple range-for sum,
  no duplication between the two tests worth extracting, no dead code or
  naming issues that would complicate the upcoming spare/strike step.
- No files changed during refactor phase.

## Final Test Status

- Build: PASS (x64/Debug and x86/Debug via MSBuild)
- Tests: PASS — both `GameTest.AllGutterBallsScoresZero` and
  `GameTest.AllOnesScoresTwenty` green on both binaries.
- Verifier found no stub/fake shortcuts; `score()` confirmed as a genuine
  generic summation, not special-cased for the 20x1 scenario.

## Residual Concerns for Human Attention

- The stashed spare-bonus work (`git stash list`, message "wip
  step2-spare-bonus (predates step-02-all-ones task)") still exists and was
  not incorporated — worth confirming intent (discard vs. revive) before it
  goes stale or is forgotten.
- Untracked `docs/temp/step-02-spare-bonus/` directory from the earlier
  out-of-scope session is still present in the working tree alongside this
  step's `docs/temp/step-02-all-ones/` — may need cleanup/reconciliation
  depending on how the step sequence is meant to proceed.
- `score()` still has zero spare/strike bonus handling by design (explicitly
  deferred to a future step) — expected at this point in the kata, not a
  defect, but flagging so it isn't mistaken for complete scoring logic.
