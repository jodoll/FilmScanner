#include "scanner_core/ScannerController.h"

namespace scanner {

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
  runExitActions(previousState_, result.state);
  runEntryActions(result.state);
  previousState_ = result.state;
}

void ScannerController::runExitActions(State previous, State next) {
  if (previous == State::SEEK && next == State::STOPPING) {
    motion_.stop();
  }
}

void ScannerController::runEntryActions(State state) {
  switch (state) {
    case State::SEEK:
      motion_.startSeek();
      break;
    case State::IDLE:
    case State::FAULT:
      motion_.idle();
      break;
    case State::BOOT:
    case State::STOPPING:
    case State::OFFSET:
    case State::CAMERA:
    case State::JOG:
      break;
  }
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
