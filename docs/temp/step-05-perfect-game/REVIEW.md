# Step 05 Review: Perfect Game

## Summary
- Added one new regression test (`GameTest.PerfectGameScoresThreeHundred`) asserting that 12 consecutive strikes score 300; no production code changes were needed or made.

## Mapping to PLAN.md
- Plan called for exactly one new test, following existing `TEST(GameTest, ...)` convention (loop of rolls + single `EXPECT_EQ`) — matches: `bowling2/GameTest.cpp:43-49`.
- Plan explicitly predicted "no production code changes in principle," but flagged a notable finding: the test passed immediately against the already-committed step-4 `Game.cpp` (not RED before GREEN). Verifier and refactor reports both confirm this — build/test were re-run and the test was already green with zero production changes.
- Deviation from a normal RED→GREEN cycle: this step's GREEN phase was effectively a no-op, as anticipated and documented in the plan itself (not a silent gap — the plan explains why: step-4's `rollAt()` bounds-safe helper + frame-counted outer loop + rollIndex cursor already generalizes correctly to consecutive strikes and 10th-frame bonus rolls with no special-casing).
- Plan's proposed alternative (temporarily regressing the algorithm to force a true RED) was considered and explicitly not recommended/not done — reasonable call, avoids churn for its own sake.

## Refactoring
- None needed. Refactor pass reviewed `Game.cpp` and `GameTest.cpp`, found the existing code already minimal/clear (helper properly scoped in anonymous namespace, clear naming: `rollAt`, `rollIndex`, `first`, `second`), no duplication or dead code introduced by this step.
- One possible extraction (a shared "roll N times" test helper across `GameTest.cpp`) was considered and deliberately deferred as out of scope for a step-5-only refactor pass.

## Test status
- Build: pass (Debug|x64 and Debug|x86, clean rebuild, 0 errors/0 warnings).
- Tests: pass — all 5 tests green, including the new `PerfectGameScoresThreeHundred`.
- Verifier independently hand-traced additional multi-strike/spare combinations (two strikes + open frame; 9 strikes + 10th-frame spare with one bonus roll) beyond the single new test, all scoring correctly — supports confidence that the algorithm is genuinely general rather than coincidentally passing.

## Residual concerns for reviewer attention
- This step did not follow a strict RED→GREEN pattern — the new test was green on first run against unmodified step-4 code. Worth the human confirming this is acceptable process-wise (the plan itself flags this and argues against artificially breaking-then-fixing the code just to force a red step).
- No other issues raised by verifier or refactor agents.
