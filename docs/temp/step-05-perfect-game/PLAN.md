# Step 05: Perfect Game

## Behavior added this step

The final increment for fully implementing the Bowling Game Kata's scoring
rules: a **perfect game** — 12 rolls, every one a strike (pins = 10) —
must score exactly **300**.

This exercises, in combination, everything the requirement calls out as
still-unverified after step 4:

- **Consecutive strikes**: when the frame immediately following a strike is
  *also* a strike, the bonus for the first frame must reach past that
  second strike into the first roll of the frame after it (i.e. the bonus
  lookahead of "next two rolls" must correctly skip over frame boundaries,
  not just always add `rolls_[i+1] + rolls_[i+2]` blindly assuming those are
  literal frame-mates).
- **10th-frame bonus rolls**: the 10th frame allows up to 3 rolls when it is
  itself a strike (or a spare), and those extra rolls must be included in
  scoring for frame 10 but must **not** cause the scoring loop to invent an
  11th frame.

From `docs/REQUIREMENT.md`, the perfect-game total of 300 is the canonical
worked example combining all strike/spare bonus rules and the 10th frame's
extra-rolls allowance in one deterministic scenario.

## Scenario used in the test

- 12 rolls, each `roll(10)`.
- Frames 1–9: each is a single-roll strike frame.
- Frame 10: a strike (roll #10) plus 2 bonus rolls (roll #11, #12) — the
  maximum of 3 rolls permitted in the 10th frame.
- Expected score: every frame scores `10 + 10 + 10 = 30` (strike + next two
  rolls, which are always both strikes in a perfect game), and
  `30 * 10 frames = 300`.

Test name: `GameTest.PerfectGameScoresThreeHundred`.

## Design / approach

- Add exactly one new test to the existing `bowling2/GameTest.cpp`,
  following the established `TEST(GameTest, ...)` convention (plain rolls
  in a loop, single `EXPECT_EQ`, shared `main()`).
- No production code changes are planned as new work *in principle* — per
  the repo's TDD process, the RED phase must not add production logic
  beyond what's needed to compile, and the GREEN phase is where any needed
  fix would land.

## RED-phase verification result (important finding)

This test was written and then actually built and run (Debug/x64, via
`bowling2.slnx`) against the **current, already-committed** `Game.cpp` from
step 4 (the `rollAt()` bounds-safe helper + `rollIndex` cursor that
advances by 1 on a strike and by 2 otherwise, with a `for (frame = 0; frame
< 10; ++frame)` outer loop). The test **passed immediately** — the build
succeeded with 0 errors and the test binary reported
`GameTest.PerfectGameScoresThreeHundred` as `OK`, actual score 300 — i.e.
this is **not currently RED**.

This was independently re-verified by hand-tracing the algorithm plus
several other multi-strike / strike-then-spare combinations (e.g. two
strikes then an open frame; 9 strikes then a 10th-frame spare with one
bonus roll), all of which the current code scores correctly. The reason:
the step-4 design already generalizes fully —

- The outer loop counts *frames* (fixed at 10 iterations), not rolls, so
  extra 10th-frame bonus rolls can never spawn a phantom 11th frame.
- The `rollIndex` cursor advances by exactly the number of rolls the
  current frame actually consumed (1 for a strike, 2 otherwise), so a
  strike's bonus lookup (`rollAt(rollIndex+1)`, `rollAt(rollIndex+2)`)
  always lands on the *next two rolls in sequence* regardless of whether
  those rolls belong to one frame or are split across the following two
  frames (i.e. consecutive-strike lookahead falls out "for free" from
  correct cursor bookkeeping, with no special-casing needed).
- `rollAt()` is already bounds-safe, so reading up to 2 rolls past the end
  for a 10th-frame strike is safe as long as those bonus rolls exist in
  `rolls_` (which they do for a complete/legal game, per the kata's "no
  validation of roll/frame counts" constraint — incomplete games are out of
  scope).

In short: this step's target behavior was already achieved as an emergent
property of the step-4 implementation, not something that needs new
production code. The test is being added anyway as a **valuable regression
test** locking in this behavior explicitly (it was previously only
implied, never asserted), but there is no RED→GREEN production change to
make for this step. This should be flagged to the reviewer/orchestrator so
the GREEN phase can be a no-op (or, if the team prefers a strict
demonstration of true RED, a follow-up step could temporarily regress the
cursor logic to a naive 2-rolls-per-frame version and show it break — but
that would mean *removing* correct behavior only to re-add it, which this
plan does not recommend).

## Feedback from prior review

No feedback was supplied specifically targeting this step. The step-04
review's residual concern about consecutive strikes / 10th-frame rules
"remaining unimplemented" turned out, on verification here, to already be
resolved by the step-04 `rollAt`/cursor design — this plan documents that
resolution explicitly rather than silently re-implementing something that
already works.
