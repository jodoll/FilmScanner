#pragma once

#include "scanner_core/IButton.h"
#include "scanner_core/ICamera.h"
#include "scanner_core/IMotionController.h"
#include "scanner_core/INotchSensor.h"
#include "scanner_core/ScannerController.h"

namespace scanner {

// One iteration of the core loop: advance every time-based component, then run
// the controller. It makes no decisions. See docs/03-architecture.md §8 and
// ADR-0012.
class MainLoop {
 public:
  MainLoop(INotchSensor& notch, IButton& button, IMotionController& motion,
           ICamera& camera, ScannerController& controller);

  void tick();

 private:
  INotchSensor& notch_;
  IButton& button_;
  IMotionController& motion_;
  ICamera& camera_;
  ScannerController& controller_;
};

}  // namespace scanner
