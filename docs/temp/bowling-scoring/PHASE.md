# Feature: bowling-scoring

## Summary

Complete the Bowling Game Kata scoring implementation for the `Game` class
(`void roll(int pins)`, `int score()`) in the `bowling2` C++ project
(GoogleTest/GoogleMock via NuGet). Prior TDD steps (`docs/temp/step-01`
through `step-05`, already committed) established the core algorithm and
verified: all-gutter (0), all-ones (20), one spare, one strike, and a full
perfect game (300). Inspection of the current `Game.cpp` shows the
frame-cursor + bounds-safe `rollAt()` design already generalizes correctly
to consecutive strikes/spares and 10th-frame bonus rolls (this was
explicitly confirmed in `step-05`'s PLAN.md as an emergent property, not
something added ad hoc). The remaining work for this feature is therefore
primarily about systematically locking down, via focused test phases, the
parts of `docs/REQUIREMENT.md`'s rule set not yet exercised by a dedicated
test — general open-frame combinations, multiple/interleaved
spares and strikes, the three distinct shapes of the 10th frame, and an
explicit confirmation that the kata's "no validation" exclusions are
respected — with any production-code changes only made if a phase's tests
actually reveal a gap (as opposed to assuming the algorithm needs rework).

Each phase below is independently implementable/testable: it adds one or
more `TEST(GameTest, ...)` cases to `bowling2/GameTest.cpp` and only touches
`Game.h`/`Game.cpp` if that phase's RED test actually fails against the
current implementation.

## Phases

### 01 - open-frames-full-game

Add tests covering full 10-frame games composed entirely of open frames
(no spares, no strikes) with varied, non-uniform pin counts per roll
(e.g. differing values per frame, including a frame that rolls a 0 then a
non-zero, and frames summing to 9 to ensure no accidental spare/strike
trigger at the boundary value 10). This establishes confidence in the
basic per-frame summation path across realistic input shapes, beyond the
already-existing uniform all-zero/all-one cases.

Non-goals: no spares, no strikes, no 10th-frame special rules (later
phases). Do not touch bonus-lookahead logic.

### 02 - multiple-spares

Add tests covering games with more than one spare, including spares in
non-adjacent frames and two (or more) spares in immediately consecutive
frames, to confirm each spare's bonus picks up exactly the single next
roll and that consecutive spares don't double-count or misalign the
bonus lookup. Include a case where the roll immediately after a spare is
itself part of another spare.

Non-goals: no strikes in this phase's scenarios; 10th-frame spare
handling is deferred to phase 04.

### 03 - multiple-strikes-and-combinations

Add tests covering consecutive strikes short of a full perfect game
(e.g. two strikes in a row, three strikes in a row / "turkey", followed
by open frames), plus mixed sequences where a strike is immediately
followed by a spare and vice versa. This confirms the strike bonus
lookahead correctly crosses one or two frame boundaries in all these
combinations, not just the all-strikes perfect-game case already tested.

Non-goals: 10th-frame edge cases (phase 04); pure open-frame or
pure-spare scenarios already covered by phases 01-02.

### 04 - tenth-frame-special-cases

Add dedicated tests for each distinct shape the 10th frame can take:
(a) an open 10th frame — exactly 2 rolls, game ends, no bonus rolls
counted, total rolls consumed must not spill into a phantom 11th frame;
(b) a spare in the 10th frame — 2 rolls plus exactly 1 bonus roll,
including a variant where that bonus roll is itself a 10; (c) a strike
in the 10th frame — 1 roll plus exactly 2 bonus rolls, including a
variant where the first bonus roll is also a strike. These are distinct
from the already-tested full-perfect-game case and target the boundary
conditions of frame 10 specifically.

Non-goals: general (non-10th-frame) strike/spare bonus logic, already
covered by phases 02-03.

### 05 - kata-scope-confirmation-and-cleanup

Confirm and document (via tests plus a brief code review pass, not new
validation logic) that the implementation deliberately omits the three
things the kata excludes: validating roll legality, validating
roll/frame counts, and reporting mid-game running scores. Add one or two
"classic" worked-example games from bowling-kata references (a typical
mixed game with a handful of strikes/spares scattered through it) as
regression tests exercising the full rule set together in a realistic
shape. If this review surfaces any incidental validation/defensive code
in `Game.cpp` that isn't required by the tests, remove it to keep the
implementation minimal per the kata's stated constraints.

Non-goals: do not add any new validation/error-handling code — the kata
explicitly excludes it; this phase is about confirming absence of scope
creep and adding realistic regression coverage, not hardening.
