---
name: Core TDD
description: Test-first workflow for lib/scanner_core. Use when adding or changing behavior, a method, a state transition, a config rule or an error path in the pure core.
---

# Core TDD

Apply this to every behavior change in `lib/scanner_core/`. The HAL in `src/hal/`
is covered by the manual checklist in `docs/09-testing.md` §8; do not add host
unit tests for it.

Canonical rules: `docs/09-testing.md` §1–3. This skill is the working loop; if
they ever differ, that document wins.

## Before the first test

1. Find the behavior in `docs/`. The docs define behavior; the headers define
   declarations.
2. If it is missing, ambiguous or contradicts the docs, stop and report the gap,
   the options and the proposed doc change. Do not encode a guess.
3. Read the header you are about to implement. Its signature is the contract; do
   not redesign it inside the test. If it must change, change the header and
   every caller in the same step.

## The loop

1. **Red.** Add one small `TEST` (or `TEST_F`/`TEST_P`) for the next behavior.
   Name it after the behavior, not the method:
   `RejectsOutOfRangeSeekSpeed`, `CompletesShutterPulseAfterAbort`.
2. **Run it.**

   ```bash
   pio test -e native -v
   ```

   Confirm it fails on the expected assertion. A compile error in the test — a
   typo, a wrong type, a missing include — is not red; fix the test first. If the
   production symbol does not exist yet, add the smallest stub that lets the test
   build and link, then rerun and confirm the assertion itself fails.
3. **Green.** Write the minimum production code that passes. No speculative
   methods, unused parameters or drive-by changes.
4. **Run everything.** `pio test -e native` must be green before you continue.
5. **Refactor** with the test green. The test stays as the specification.
6. **Check the target.** `pio run -e uno` proves the core still compiles as
   C++11 for AVR; the native build uses C++17 and will not catch that.
7. **Propose the commit.** Once `pio test -e native` is green and
   `pio run -e uno` is clean, end the turn with a short cycle summary —
   behavior, red→green, the files changed in this loop — and one proposed
   Conventional Commit message in the style of `CONTRIBUTING.md` § Commit
   messages. The turn ends there: this is a full stop awaiting approval, not a
   question posed with the `question` tool. When the user approves (or
   redirects) in chat, run `git add <chosen files>` and
   `git commit -m "<chosen message>"`. Never push. If the user declines, leave
   the cycle uncommitted and report.
8. **Chain the next cycle.** After the commit succeeds, name the concrete next
   behavior and its doc reference and start its red test in the same turn.
   When several behaviors are plausible, pick the one that follows the spec
   order. The user interrupts when they want a different behavior.

One behavior per loop. Do not batch tests, and do not batch code.

## Behavior-preserving refactors

A refactor changes structure, not behavior. When the implementation must change
but the observable behavior must not, do it in stages that each leave the suite
green:

1. **Set the stage.** Introduce the new structure alongside the old one and let
   the tests exercise it, but do not let it drive behavior yet. Green shows the
   new structure is inert or equivalent to what already exists, so it cannot
   explain a later change.
2. **Switch.** Move the implementation onto the new structure while the old
   prerequisites stay in place. Green shows the new path produces the same
   observable behavior as the old one.
3. **Remove the old prerequisite.** Delete what the switch made unnecessary.
   Green shows it really was unused.
4. **Clean up the scaffolding.** Drop temporary adapters, leftover parameters
   and any code that only existed to keep the old path alive. Run the suite
   again.

Run the tests after every stage. A red suite means behavior changed: stop and
restore the previous green state rather than adjusting the tests to fit. Do not
collapse stages to save time; the green checkpoints are what make the refactor
safe. This is not a red-green loop: the existing tests stay as the
specification, and no stage adds a new assertion.

## Worked example

Behavior: `bootCompleted()` moves the machine from `BOOT` to `IDLE`
(`docs/03-architecture.md` §6.1 and §7.4).

Red:

```cpp
TEST(StateMachineBoot, MovesFromBootToIdle) {
  StateMachine machine;
  machine.begin();

  const Result result = machine.bootCompleted();

  ASSERT_EQ(result.state, State::IDLE);
  ASSERT_EQ(result.error, ErrorCode::NONE);
}
```

`pio test -e native -v` fails because `result.state` is still `State::BOOT`.
That is the expected failure. A test compile error, or a failure in another
assertion, means the test is not ready yet. If the production symbols do not
exist yet, add the smallest stub first so the assertion can fail for the right
reason.

Then implement only the `BOOT` → `IDLE` transition, rerun until green, and
refactor. A step can contain several red-green loops; each loop is one behavior.

## Test rules

- One `TEST`/`TEST_F`/`TEST_P` instance is one case, and one case is one behavior.
- Never loop over inputs inside a test. Use `TEST_P` with
  `INSTANTIATE_TEST_SUITE_P`; each value runs and reports separately.
- `ASSERT_*` for preconditions and single-outcome checks. `EXPECT_*` only for
  several independent facts of one coherent behavior.
- Include `<gtest/gtest.h>`. Do not define `main()`; `test_main.cpp` owns it.
- Fakes live in `test/fakes/`. No real time, no `delay()`, no `sleep()`; drive
  time with `FakeClock`.
- Assert observable behavior: return values, emitted events, output states. Not
  private members.
- If a fake is wrong, fix the fake, not the production code.
- Where the docs give a concrete number, test it (`expectedFrameSteps = 1290`).
- Cover every public method, branch, boundary and error code, and every
  transition in `docs/03-architecture.md` §6.1.

## Layout

| Thing | Path |
|---|---|
| Declarations (contract) | `lib/scanner_core/include/scanner_core/` |
| Implementation | `lib/scanner_core/src/` |
| Tests | `test/test_native/` |
| Fakes | `test/fakes/` |

## Commands

```bash
pio test -e native                                  # all tests
pio test -e native -v                               # one line per case
pio test -e native --program-arg=--gtest_filter='StateMachine.*'
pio run -e uno                                      # C++11 / AVR check
```

## Done for this step

- The new test failed for the right reason before the code existed.
- `pio test -e native` is green.
- `pio run -e uno` is clean, with no warnings from project code.
- No `Arduino.h`, heap, exceptions, RTTI, STL container or `String` in the core.
- No behavior that the docs do not state.
- The commit was proposed as one Conventional Commit message and approved in
  chat before `git commit`, or the user declined.
- The next cycle started in the same turn after the commit, with its behavior
  named up front.

## Pitfalls

- `-std=gnu++17` on native hides C++17-only code in the core. The Uno build is
  the real check.
- Moving logic into an adapter to avoid a test is a spec violation, not a
  shortcut.
- Changing a test to match a bug turns the safety net off.
- Tests batched at the end of a milestone usually miss branches and boundaries.
- Do not paste declarations into `docs/`; link the header instead.
