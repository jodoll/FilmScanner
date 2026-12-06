#include "scanner_core/ScannerController.h"

namespace scanner {

ScannerController::ScannerController(IMotionController& motion,
                                     INotchSensor& notch, IButton& button,
                                     ICamera& camera)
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

  handleButtonEvent(button_.consumeEvent());
}

void ScannerController::handleButtonEvent(ButtonEvent event) {
  if (event == ButtonEvent::NONE || machine_.state() != State::IDLE) {
    return;
  }
  if (event == ButtonEvent::SHORT_PRESS) {
    machine_.buttonPressedShort();
  } else {
    machine_.buttonPressedLong();
  }
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
