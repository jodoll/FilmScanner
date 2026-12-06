#include "scanner_core/ScannerController.h"

namespace scanner {

ScannerController::ScannerController(IMotionController& motion,
                                     NotchSensor& notch)
    : motion_(motion), notch_(notch) {}

void ScannerController::begin() {
  machine_.bootCompleted();
  motion_.idle();
}

void ScannerController::tick() {
  notch_.update();
  motion_.poll();
}

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
