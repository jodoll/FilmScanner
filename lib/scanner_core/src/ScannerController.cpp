#include "scanner_core/ScannerController.h"

namespace scanner {

namespace {

bool isMotionActivity(State state) {
  return state == State::SEEK || state == State::STOPPING ||
         state == State::OFFSET || state == State::JOG;
}

}  // namespace

ScannerController::ScannerController(IMotionController& motion,
                                     INotchSensor& notch, IButton& button,
                                     ICamera& camera)
    : motion_(motion), notch_(notch), button_(button), camera_(camera) {}

void ScannerController::begin() { applyResult(machine_.bootCompleted()); }

void ScannerController::tick() {
  handleButtonEvent(button_.consumeEvent());
  if (notch_.consumeClosedEvent()) {
    applyResult(machine_.notchDetected());
  }
  if (isMotionActivity(machine_.state()) && !motion_.isMoving()) {
    applyResult(machine_.motionCompleted());
  }
  if (camera_.consumeDone()) {
    applyResult(machine_.pictureTaken());
  }
}

void ScannerController::handleButtonEvent(ButtonEvent event) {
  switch (event) {
    case ButtonEvent::SHORT_PRESS:
      applyResult(machine_.buttonPressedShort());
      break;
    case ButtonEvent::LONG_PRESS:
      applyResult(machine_.buttonPressedLong());
      break;
    case ButtonEvent::NONE:
      break;
  }
}

void ScannerController::applyResult(const Result& result) {
  if (result.previous == result.state) {
    return;
  }
  runExitActions(result.previous, result.state, result.reason);
  runEntryActions(result.state);
}

void ScannerController::runExitActions(State previous, State next,
                                       StopReason reason) {
  if (previous == State::SEEK && next == State::STOPPING) {
    motion_.stop();
  }
  if (reason != StopReason::NONE && previous == State::CAMERA) {
    camera_.abort();
  }
}

void ScannerController::runEntryActions(State state) {
  switch (state) {
    case State::SEEK:
      motion_.startSeek();
      break;
    case State::OFFSET:
      motion_.applyOffset();
      break;
    case State::CAMERA:
      camera_.start();
      break;
    case State::IDLE:
    case State::FAULT:
      motion_.idle();
      break;
    case State::BOOT:
    case State::STOPPING:
    case State::JOG:
      break;
  }
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
