# ADR-0012 — Main loop scheduling and controller test seams

- **Status:** Accepted
- **Date:** 2026-12-06
- **Deciders:** Project owner

## Context

`ScannerController` advanced its collaborators itself: each tick it sampled the
notch and button inputs, advanced the motion controller and the camera, and then
translated events. That put scheduling and orchestration in one class, and it
forced controller tests to reproduce `Button`, `NotchSensor` and `Camera` timing
even though those components have their own tests.

The composition root (`main.cpp`) already owns the parts of the iteration that
need the HAL: the watchdog, the event FIFO drain and command polling.
`docs/09-testing.md` also prescribed the real input and camera components in
controller tests, so controller cases had to set up debounce windows and camera
phases before they could assert the state-machine mapping.

Two responsibilities need separating: *what happens this iteration and in what
order* (scheduling) and *what an event means and which actions it triggers*
(orchestration).

## Decision

### `MainLoop` owns the core iteration

A core `MainLoop` class owns the per-iteration sequence:

1. advance the notch sensor;
2. advance the button;
3. advance the motion controller;
4. advance the camera, in every state including `IDLE`, so an abort can finish
   its pulse;
5. run the controller: translate events, apply results, check timeouts, write
   periodic `STATUS`.

`loop()` constructs `MainLoop` and calls its `tick()`. The Arduino-only steps
stay in `loop()`: kick the watchdog, flush the serial event FIFO, poll the
command handler. `StatusLed` joins `MainLoop` when it is implemented, because it
is core and renders the controller's state. A HAL step moves in only when it
gains a core seam.

`MainLoop` takes the component interfaces, so it is tested with fakes and asserts
the sequence without real time or hardware.

### The controller consumes, it does not schedule

`ScannerController` no longer ticks a collaborator. It consumes at most one event
per source per iteration, calls the state machine, applies the `Result`, and runs
entry/exit actions, counters, protocol events and periodic `STATUS`.

### Controller tests: fake collaborators, real state machine

`ScannerController` depends on the seams (`IButton`, `INotchSensor`, `ICamera`,
`IMotionController`, …). Native tests replace every collaborator with a fake but
keep the real `StateMachine` by value. The machine is the only thing that decides
whether a transition is legal, so keeping it real means a controller test can
only set up a legal state; a fake machine would accept unreachable states and
duplicate the machine's transition tests.

Concrete utilities that are not seams stay real. `StateMachine` is owned by
value, and `Logger` writes through a fake `ILogSink`.

## Consequences

Positive:

- Scheduling is one explicit, unit-tested sequence; the controller is pure
  orchestration.
- Controller tests express events ("a short press in idle") instead of component
  timing ("two ticks and a debounce window").
- The controller's seams are narrow: they expose events and activities, not
  sampling.
- Illegal state setups are impossible in controller tests.

Negative:

- One more core class for the composition root to construct.
- Adding a step to the iteration means editing `MainLoop`.
- `loop()` itself stays untested; the complete loop is covered by the hardware
  acceptance checklist.

## Alternatives rejected

- **Controller keeps ticking the components.** The previous design. It works, but
  it mixes scheduling with orchestration and pushes component timing into
  controller tests.
- **Real `Button`/`NotchSensor`/`Camera` in controller tests.** The previous
  `docs/09` arrangement. It re-tests their timing in every controller case and
  couples the suites.
- **Fake the state machine in controller tests.** Faster to script, but it
  accepts illegal states and duplicates the machine's transition tests.
- **Scheduler in `loop()` only.** The smallest change, but the iteration would be
  untested.
- **A shared `ITickable` and an array in `MainLoop`.** Deferred. With five steps
  the explicit calls keep the documented order visible; a list moves the order
  into construction, where a reordering looks harmless. Revisit if the sequence
  grows.
