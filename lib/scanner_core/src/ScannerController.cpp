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
  handleButtonEvent(button_.consumeEvent());
}

void ScannerController::handleButtonEvent(ButtonEvent event) {
  switch (event) {
    case ButtonEvent::SHORT_PRESS:
      machine_.buttonPressedShort();
      break;
    case ButtonEvent::LONG_PRESS:
      machine_.buttonPressedLong();
      break;
    case ButtonEvent::NONE:
      break;
  }
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
