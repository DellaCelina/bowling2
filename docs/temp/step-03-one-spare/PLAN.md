# Step 03: One Spare

## Behavior added this step

When a frame is a **spare** (two rolls in that frame total exactly 10 pins),
the frame's score must include a bonus equal to the pins knocked down on the
very next roll (the first roll of the following frame). This is the "spare
bonus" rule from `docs/REQUIREMENT.md`:

> 스페어 (Spare): 두 번의 투구로 10개의 핀을 모두 쓰러뜨린 경우입니다. 해당
> 프레임의 보너스는 다음번 투구(1회)에서 쓰러뜨린 핀의 수입니다.

This step adds exactly one increment: a single spare in frame 1, followed by
a non-spare, non-strike frame, followed by all-gutter frames for the rest of
the game. Multiple spares, strikes, and the special 10th-frame rules are
explicitly out of scope for this step (future steps).

## Scenario used in the test

Rolls, frame by frame (full legal 10-frame game, 20 rolls total):

- Frame 1: `5, 5` → spare (10 pins in 2 rolls)
- Frame 2: `3, 0`
- Frames 3–10: `0, 0` each (gutter)

Expected scoring:

- Frame 1 = 10 (the spare) + 3 (bonus = next roll's pin count) = 13
- Frame 2 = 3 + 0 = 3
- Frames 3–10 = 0 each
- **Total score = 13 + 3 = 16**

This scenario is deliberately chosen so it is distinguishable from a naive
"sum every roll" implementation: a plain sum of all rolls in this sequence
is `5+5+3+0×17 = 13`, which differs from the correct spare-aware total of
`16`. That gap is what makes the new test genuinely RED against the current
production code (see below), rather than a test that happens to already
pass under the existing (non-bonus-aware) summation logic.

## Design / approach

- No real spare-bonus logic is added yet — this is the RED phase only.
- `Game::score()` currently (as committed after step 2) does a plain sum of
  `rolls_` with no frame/bonus awareness at all. That implementation will
  return `13` for this test's roll sequence, while the test expects `16`,
  so the test fails without any production code changes needed to make it
  compile — it is a pure logic gap, not a compile error.
- Add a new test `GameTest.OneSpareAddsNextRollAsBonus` to the existing
  `bowling2/GameTest.cpp`, following the same `TEST(GameTest, ...)`
  convention as the existing tests (plain functions, shared `main()` with
  `RUN_ALL_TESTS()`).
- The GREEN phase for this step will need to introduce frame-by-frame
  scoring logic (walking `rolls_` two-at-a-time per frame, detecting a
  spare when the two rolls sum to 10, and adding the next roll's pins as a
  bonus) — but that implementation work is deliberately deferred to the
  GREEN phase, not written here.

## Feedback from prior review

No feedback was supplied for this step specifically (fresh step, per the
task instructions). This plan does carry forward the standing discipline
noted in step 1's and step 2's reviews/plans: the RED phase must produce a
test that is genuinely failing (compile error or wrong-assertion failure),
not one that happens to already pass against existing production code. The
scenario above was deliberately picked so the naive existing summation
(`13`) diverges from the spec-correct answer (`16`).
