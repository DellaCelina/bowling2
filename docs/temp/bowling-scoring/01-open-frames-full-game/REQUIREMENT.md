# Requirement: Phase 01 - open-frames-full-game

## Context

See `docs/temp/bowling-scoring/PHASE.md` (phase 01 section) and
`docs/REQUIREMENT.md` for the overall kata rules. This phase does not
change scope beyond what those documents already describe; it narrows
down to a single slice: full 10-frame games where every frame is *open*
(no spare, no strike anywhere in the game).

Existing coverage already includes uniform open-frame games (all-gutter
= 0, all-ones = 20). Those do not exercise varied/non-uniform per-frame
pin counts, so this phase adds that missing coverage.

## What this phase must do

- Add one or more `TEST(GameTest, ...)` cases to `bowling2/GameTest.cpp`
  that construct a full 10-frame game (exactly 20 rolls, 2 rolls per
  frame) using varied, non-uniform pin counts, and assert the expected
  total via `game.score()`.
- The test data must, between the added test case(s), cover:
  - Different pin counts in different frames (not the same pair
    repeated 10 times) — e.g. frame values like 3+4, 6+2, 0+9, 5+4,
    7+1, etc.
  - At least one frame that rolls a `0` first and a non-zero second
    (e.g. `0, 7`), to confirm the zero-first roll is still summed
    correctly and doesn't get treated as an empty/skipped frame.
  - At least one frame whose two rolls sum to exactly `9` (the value
    immediately below the spare/strike boundary of `10`), to confirm no
    accidental spare bonus is triggered at that boundary.
  - No frame anywhere in the test data may sum to `10` and no roll may
    be `10` by itself — every frame must be genuinely open, since a
    boundary-triggering frame is out of scope for this phase.
- Each added test must independently compute (in the test's own
  commentary or via a plainly verifiable arithmetic expression/comment)
  the expected total as the flat sum of all 20 rolls, since with no
  spares/strikes present, `score()` for an all-open game is defined to
  equal the sum of all individual pin counts rolled — verify the
  expected total in the assertion matches that sum exactly.
- Every added test must roll exactly 20 times (10 frames x 2 rolls),
  matching the standard game length; no 10th-frame bonus rolls apply
  here since no frame is a spare or strike.
- Tests must only touch `Game.h`/`Game.cpp` if a RED test actually fails
  against the current implementation (see Non-goals below — the current
  frame-cursor/`rollAt()` algorithm is expected to already handle this
  case correctly, since it was already exercised by `AllOnesScoresTwenty`
  for the uniform case).

## Inputs / outputs / interfaces touched

- Interface under test: `Game::roll(int pins)` and `Game::score()`
  (declared in `bowling2/Game.h`, defined in `bowling2/Game.cpp`).
- Test file touched: `bowling2/GameTest.cpp` only (new `TEST(GameTest,
  ...)` case(s) appended, following the existing style/naming
  convention already used in that file, e.g.
  `OpenFramesWithVariedPinCountsSumsAllRolls`).
- No changes to `Game.h`/`Game.cpp` are anticipated; only make such a
  change if a newly-added test in this phase actually fails (RED) against
  the current implementation, and if so, keep the fix minimal and scoped
  to whatever the failing test reveals.

## Non-goals (deferred to later phases)

- No spares in any test data added by this phase (deferred to phase 02
  - multiple-spares).
- No strikes in any test data added by this phase (deferred to phase 03
  - multiple-strikes-and-combinations).
- No 10th-frame special-case rolls (bonus rolls, 3-roll frames) — every
  test in this phase has exactly 20 rolls, no more, no less (deferred to
  phase 04 - tenth-frame-special-cases).
- Do not modify the bonus-lookahead logic (`rollAt()`/strike-spare bonus
  branches in `Game::score()`) as part of this phase; that logic is out
  of scope since no test added here should exercise it.
- No new production validation/error-handling code — the kata explicitly
  excludes roll/frame-count validation (see `docs/REQUIREMENT.md`).

## Edge cases relevant to this phase's scope

- Zero-then-nonzero within a single frame (e.g. `0, 7`): must sum to `7`
  for that frame, not be skipped or misaligned in the roll index.
- Frame summing to exactly `9`: must not trigger the spare-bonus branch
  (`first + second == 10`) — this is the key boundary check this phase
  exists to lock down.
- Frame order/roll-index alignment across 10 frames of *differing* pin
  values: confirms the frame cursor advances by exactly 2 for every open
  frame regardless of the specific values rolled, not just when all
  frames are identical.
