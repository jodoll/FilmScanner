#pragma once

#include <stdint.h>

#include "scanner_core/Button.h"
#include "scanner_core/IMotionController.h"
#include "scanner_core/NotchSensor.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// Orchestrator: drives the state machine and runs its entry and exit actions.
// See docs/03-architecture.md §6.3 and §7.6.
class ScannerController {
 public:
  ScannerController(IMotionController& motion, NotchSensor& notch,
                    Button& button);

  void begin();
  void tick();

  State state() const;

 private:
  IMotionController& motion_;
  NotchSensor& notch_;
  Button& button_;
  StateMachine machine_;
};

}  // namespace scanner
