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
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
