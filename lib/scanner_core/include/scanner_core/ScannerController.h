#pragma once

#include <stdint.h>

#include "scanner_core/Button.h"
#include "scanner_core/Camera.h"
#include "scanner_core/IMotionController.h"
#include "scanner_core/NotchSensor.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// Orchestrator: drives the state machine and runs its entry and exit actions.
// See docs/03-architecture.md §6.3 and §7.6.
class ScannerController {
 public:
  ScannerController(IMotionController& motion, NotchSensor& notch, Button& button,
                    Camera& camera);

  void begin();
  void tick();

  State state() const;

 private:
  void handleButtonEvent(ButtonEvent event);

  IMotionController& motion_;
  NotchSensor& notch_;
  Button& button_;
  Camera& camera_;
  StateMachine machine_;
};

}  // namespace scanner
