# REVIEW: Step 01 - Gutter Game

## Summary
Implements the `Game` class (roll/score) with a genuine roll-summation `score()`, satisfying the "all gutter balls -> 0" test.

## Plan vs. Implementation
- Matches plan: `Game.h` / `Game.cpp` added under `bowling2/`; `Game` has default ctor, `void roll(int)`, `int score()`, backed by `std::vector<int> rolls_`.
- Matches plan: `bowling2/GameTest.cpp` added with the exact specified test (`GameTest.AllGutterBallsScoresZero`, 20 rolls of 0, expects `score() == 0`), plus a `main()` calling `RUN_ALL_TESTS()`.
- Matches plan: `bowling2.vcxproj` updated to include the three new files in the build.
- **Deviation**: Plan specified this should be a RED-phase compilable *stub* (method bodies doing nothing / returning an insufficient default, deliberately failing the test on assertion). The delivered code instead already contains a real implementation — `score()` loops over `rolls_` and sums pins (`total += pins`). This is GREEN from the start rather than RED-then-GREEN. Verifier flagged this explicitly but judged it acceptable since the logic is general (not hardcoded to return 0) and correctly computes the sum rather than faking the specific test's expected result.

## Refactoring
- None needed / none performed. Refactor-phase reviewer found the implementation already minimal and free of duplication for this stage; no changes made.

## Test Status
- Build: PASS (msbuild `/t:Rebuild`, Debug/x64 and x86, 0 warnings/0 errors).
- Tests: PASS — 1 of 1 tests (`GameTest.AllGutterBallsScoresZero`) passing.

## Residual Concerns for Human Reviewer
- Process deviation: the RED phase was effectively skipped — the implementation went straight to a working (if minimal) summation rather than a genuinely failing stub as the plan called for. Worth confirming whether strict Red-Green-Refactor discipline is required going forward or whether this is acceptable given the logic isn't overfit to the single test.
- No other issues raised by verifier or refactor steps.
