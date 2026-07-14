# Step 04: One Strike

## Behavior added this step

When a frame is a **strike** (the very first roll of that frame knocks down
all 10 pins), the frame ends immediately after that one roll — it does not
get a second roll — and the frame's score must include a bonus equal to the
pins knocked down on the *next two rolls* (i.e. the first two rolls of
whatever comes after the strike). This is the "strike bonus" rule from
`docs/REQUIREMENT.md`:

> 스트라이크 (Strike): 첫 번째 투구로 10개의 핀을 모두 쓰러뜨린 경우입니다.
> 해당 프레임은 추가 투구 없이 종료됩니다. 해당 프레임의 보너스는 다음
> 두 번의 투구에서 쓰러뜨린 핀의 수입니다.

This step adds exactly one increment: a single strike in frame 1, followed
by a normal (non-spare, non-strike) frame 2, followed by all-gutter frames
for the rest of the game. Multiple/consecutive strikes and the special
10th-frame rules are explicitly out of scope for this step (future steps).

## Scenario used in the test

Rolls, frame by frame (full legal 10-frame game):

- Frame 1: `10` (strike — only 1 roll consumed)
- Frame 2: `3, 4`
- Frames 3–10: `0, 0` each (gutter)

Total rolls = 1 (frame 1) + 2 (frame 2) + 16 (frames 3-10) = 19 rolls.

Expected scoring:

- Frame 1 = 10 (the strike) + 3 + 4 (bonus = next two rolls' pin count) = 17
- Frame 2 = 3 + 4 = 7
- Frames 3–10 = 0 each
- **Total score = 17 + 7 = 24**

This scenario is deliberately chosen so it is distinguishable from the
current (step-03) production logic, which assumes every frame consumes
exactly two rolls (`rollIndex += 2` unconditionally, and always reads
`rolls_[rollIndex]` / `rolls_[rollIndex + 1]` as "frame's two rolls"). Given
this test's roll sequence (`10, 3, 4, 0, 0, ...`), the current code would
treat frame 1 as rolls `10, 3` (first=10, second=3, sum=13, no bonus
triggered since 13 != 10), frame 2 as rolls `4, 0`, etc. — producing an
incorrect total that is not 24, and additionally the loop would run past
the end of the 19-element `rolls_` vector (`rollIndex` reaches 18 on the
10th iteration and the code reads `rolls_[19]` for `second`, which is
out-of-bounds on a 19-element vector), so this also naturally exercises the
bounds-safety concern flagged in the step-03 review's "Residual Concerns"
section. The GREEN implementation must track "rolls consumed" vs. "frames
completed" separately (a strike consumes only 1 roll, not 2) and must not
read past the end of `rolls_`.

## Design / approach

- No real strike-bonus logic is added yet — this is the RED phase only.
- Add a new test `GameTest.OneStrikeAddsNextTwoRollsAsBonus` to the existing
  `bowling2/GameTest.cpp`, following the same `TEST(GameTest, ...)`
  convention as the existing tests (plain functions, shared `main()` with
  `RUN_ALL_TESTS()`).
- No production code changes in this RED phase; `Game.cpp`/`Game.h` are left
  as-is (already compilable, has `roll`/`score`), so the test compiles fine
  and fails only on the assertion (wrong score value and/or a crash from an
  out-of-bounds vector read via `operator[]`, both of which count as RED).
- The GREEN phase for this step will need to:
  - Walk `rolls_` frame-by-frame using an explicit "roll index" cursor that
    advances by 1 for a strike frame and by 2 otherwise (instead of the
    current unconditional `+= 2`).
  - Detect a strike as `rolls_[rollIndex] == 10` and add
    `rolls_[rollIndex + 1] + rolls_[rollIndex + 2]` as bonus.
  - Add bounds safety so the frame loop and bonus lookups never read past
    the end of `rolls_`, addressing the residual concern raised in the
    step-03 review.

## Feedback from prior review

No feedback was supplied specifically targeting this step's scope. However,
the step-03 review flagged (as a residual concern, not a defect in scope at
the time) that `Game::score()` has no bounds checking on `rolls_[...]`
accesses, and that this would become relevant once strikes are exercised.
This plan explicitly addresses that: the scenario chosen here is one where
the *current* (step-03) production code, if run unmodified against strike
input, walks past the end of `rolls_` (see "Scenario used in the test"
above), and the GREEN phase design section above calls out that the fix
must introduce a correctly-advancing roll cursor plus bounds-safe reads —
not just a value fix — so that the out-of-bounds issue is closed as a
natural consequence of correctly implementing strike scoring, rather than
patched over separately.
