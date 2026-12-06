#include "scanner_core/ScannerController.h"

namespace scanner {

ScannerController::ScannerController(IMotionController& motion,
                                     NotchSensor& notch, Button& button,
                                     Camera& camera)
    : motion_(motion), notch_(notch), button_(button), camera_(camera) {}

void ScannerController::begin() {
  machine_.bootCompleted();
  motion_.idle();
}

void ScannerController::tick() {
  notch_.tick();
  button_.tick();
  motion_.tick();
  camera_.tick();

  if (button_.consumeEvent() == ButtonEvent::SHORT_PRESS &&
      machine_.state() == State::IDLE) {
    machine_.buttonPressedShort();
  }
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
