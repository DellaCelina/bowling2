# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a C++ solution (`bowling2.slnx`) implementing the **Bowling Game Kata** (TDD practice exercise). The full requirements are in `docs/REQUIREMENT.md` — read it before implementing or modifying scoring logic.

The task: implement a `Game` class with two methods:
- `void roll(int pins)` — called once per ball rolled
- `int score()` — returns the total score for the game

Constraints per the kata (do not add validation for these):
- No validation of roll legality
- No validation of roll/frame counts
- No mid-frame/running score reporting

## Build System

This is a Visual Studio C++ project (not CMake). Structure:
- `bowling2.slnx` — solution file (new XML-based slnx format), targets x86/x64
- `bowling2/bowling2.vcxproj` — the single project, currently an empty Console Application (`stdcpp20`, `v145` toolset)
- Test/mock framework: GoogleTest + GoogleMock, brought in via NuGet (`packages.config` → `gmock` 1.11.0), restored into `packages/gmock.1.11.0/`. Headers at `packages/gmock.1.11.0/lib/native/include/{gtest,gmock}/`.

### Building

Open `bowling2.slnx` in Visual Studio and build, or from a Developer Command Prompt:

```
msbuild bowling2.slnx /p:Configuration=Debug /p:Platform=x64
```

NuGet package restore must succeed before building — the project has an `EnsureNuGetPackageBuildImports` check that fails the build if `packages/gmock.1.11.0/build/native/gmock.targets` is missing (run `nuget restore` if so).

### Running tests

No test project exists yet. Since gmock/gtest is referenced at the project level, expect tests to be added as `.cpp` files in the `bowling2` project (or a new test project) linking against gtest/gmock, following the standard `TEST(...)`/`TEST_F(...)` macros. Run the built executable directly, or via Visual Studio's Test Explorer once tests are added.

## Architecture Notes

The project currently contains no source files (`.cpp`/`.h`) — it is a scaffold. When implementing:
- Follow the kata requirements in `docs/REQUIREMENT.md` exactly (spare = next 1 roll bonus, strike = next 2 rolls bonus, 10th frame allows up to 3 rolls).
- This is meant to be built via TDD (see `[CRA_AI] Day2_3_TDD.pdf` at the repo root) — favor small, test-driven increments over a large upfront implementation.
