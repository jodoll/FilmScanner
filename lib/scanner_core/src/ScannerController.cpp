#include "scanner_core/ScannerController.h"

namespace scanner {

ScannerController::ScannerController(IMotionController& motion)
    : motion_(motion) {}

void ScannerController::begin(uint32_t) {
  machine_.bootCompleted();
  motion_.idle();
}

void ScannerController::tick(uint32_t) { motion_.poll(); }

State ScannerController::state() const { return machine_.state(); }

}  // namespace scanner
