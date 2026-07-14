# Step 01: Gutter Game

## Behavior added

This is the first TDD increment for the Bowling Game Kata `Game` class.

We add the simplest possible behavior: when a player rolls all gutter balls
(0 pins knocked down on every one of the 20 rolls in a game), `score()`
returns `0`.

This establishes:
- The `Game` class exists with a default constructor.
- `void roll(int pins)` can be called repeatedly.
- `int score()` returns an `int` total.

No spare, strike, or 10th-frame bonus logic is introduced yet — those are
later increments, kept separate as required by the TDD process (small,
separable steps).

## Design / approach

- Add `Game.h` (class declaration) and `Game.cpp` (implementation) under
  `bowling2/`.
- `Game` will (eventually) store rolls in a `std::vector<int>` and compute
  score from that vector in `score()`. For this step, since production code
  must be a minimal *compilable stub* only (per RED-phase instructions), we
  declare the class and method signatures in `Game.h` but do NOT implement
  any real scoring logic yet — `Game.cpp` is left with method bodies that do
  nothing / return a default value insufficient to satisfy the test. This
  guarantees the test fails on assertion (not on compile), which is a
  legitimate and informative RED state.
- Add a new test file `bowling2/GameTest.cpp` using GoogleTest conventions
  (`TEST(...)` macro), plus a `main()` that runs `RUN_ALL_TESTS()` (no test
  main present anywhere yet in the repo, so we add one here).
- Update `bowling2.vcxproj` to add `Game.h`, `Game.cpp`, and `GameTest.cpp`
  as project items so they participate in the build.

## Feedback from prior review

None — this is a fresh first step (step numbering/name were not supplied
by the calling workflow, so "gutter game" was chosen as the canonical
first increment of the Bowling Game Kata TDD sequence).

## Test for this step

`GameTest.cpp`:

```cpp
TEST(GameTest, AllGutterBallsScoresZero) {
    Game game;
    for (int i = 0; i < 20; ++i) {
        game.roll(0);
    }
    EXPECT_EQ(0, game.score());
}
```
