# Step 02: All Ones

## Context / housekeeping note

At the start of this step, the working tree had uncommitted changes on
`bowling2/Game.cpp` and `bowling2/GameTest.cpp` (plus an untracked
`docs/temp/step-02-spare-bonus/`) from a prior, out-of-scope session that
had jumped straight to spare-bonus scoring. That work was **not** part of
this assigned step ("step-02-all-ones"), so rather than discard it, it was
preserved with `git stash push -u -m "wip step2-spare-bonus (predates
step-02-all-ones task)"` and the tracked files were restored to the last
commit (`29ba140`, step 1 / gutter game) before starting this step. That
stash can be recovered later (`git stash list`) if the spare-bonus work is
still wanted for a future step.

Additionally, `Game::score()` as committed in step 1 already contained a
full generic summation over all rolls (`for (int pins : rolls_) total +=
pins;`), not a minimal stub. Step 1's own PLAN.md documents that this was a
known deviation from proper RED-phase discipline (production code should
only be a compilable stub until a test forces real logic). Because a
generic "sum every roll" implementation is mathematically already correct
for *any* game with no spares/strikes (including "all ones"), a test for
that scenario cannot be RED against it — there is no way for a plain sum to
compute the wrong total when no bonus applies. To keep this step's RED
phase genuine (not a rubber-stamp `EXPECT_EQ` that already passes), the
`score()` body was reduced back down to a minimal stub (`return 0;`). This
keeps `GameTest.AllGutterBallsScoresZero` passing (0 == 0) while making the
new test for this step meaningfully fail.

## Behavior added this step

`Game` must correctly total 20 rolls of 1 pin each (a full game with no
spares or strikes, no bonus rolls) as `score() == 20`. This is the smallest
next increment after "all gutters": it forces `roll()`/`score()` to
actually track and sum non-zero pin counts across a full game, without yet
requiring any spare/strike bonus logic (that is a separate, later step).

## Design / approach

- No real production logic added yet (RED phase only). `Game::score()`
  remains a minimal stub (`return 0;`), which is insufficient for the new
  test (expects 20, stub returns 0) but still correct for the existing
  gutter-game test (expects 0, stub returns 0).
- Add a new test `GameTest.AllOnesScoresTwenty` to the existing
  `bowling2/GameTest.cpp`, following the same `TEST(GameTest, ...)`
  convention as the existing gutter-game test (plain functions, shared
  `main()` with `RUN_ALL_TESTS()`).
- Test: roll 1 pin, 20 times (a legal "all ones, no bonus" game), then
  assert `game.score() == 20`.
- The GREEN phase for this step should implement the minimal real logic to
  make both tests pass — e.g. summing `rolls_` — without yet handling
  spares/strikes (that remains future scope, e.g. a revived/updated version
  of the stashed spare-bonus work).

## Feedback from prior review

No feedback was supplied for this step specifically (fresh step). However,
this plan does address the standing structural note from step 1's review
(RED phase should not skip past a real failing state) by ensuring the
stubbed production code is genuinely insufficient for this new test, and by
not carrying forward an unrelated, already-implemented increment
(spare-bonus) that would have masked this test's failure.
