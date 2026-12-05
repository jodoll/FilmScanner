#pragma once

#include <stdint.h>

#include "scanner_core/IMotionController.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// Orchestrator: drives the state machine and runs its entry and exit actions.
// See docs/03-architecture.md §6.3 and §7.6.
class ScannerController {
 public:
  explicit ScannerController(IMotionController& motion);

  void begin(uint32_t now);
  void tick(uint32_t now);

  State state() const;

 private:
  IMotionController& motion_;
  StateMachine machine_;
};

}  // namespace scanner
