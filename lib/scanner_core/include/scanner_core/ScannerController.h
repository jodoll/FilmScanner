#pragma once

#include <stdint.h>

#include "scanner_core/IButton.h"
#include "scanner_core/ICamera.h"
#include "scanner_core/IMotionController.h"
#include "scanner_core/INotchSensor.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// Orchestrator: drives the state machine and runs its entry and exit actions.
// See docs/03-architecture.md §6.3 and §7.6.
class ScannerController {
 public:
  ScannerController(IMotionController& motion, INotchSensor& notch,
                    IButton& button, ICamera& camera);

  void begin();
  void tick();

  State state() const;

 private:
  void handleButtonEvent(ButtonEvent event);
  void applyResult(const Result& result);
  void runExitActions(State previous, State next);
  void runEntryActions(State state);

  IMotionController& motion_;
  INotchSensor& notch_;
  IButton& button_;
  ICamera& camera_;
  StateMachine machine_;
  State previousState_ = State::BOOT;
};

}  // namespace scanner
