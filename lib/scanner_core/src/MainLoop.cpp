#include "scanner_core/MainLoop.h"

namespace scanner {

MainLoop::MainLoop(INotchSensor& notch, IButton& button,
                   IMotionController& motion, ICamera& camera,
                   ScannerController& controller)
    : notch_(notch),
      button_(button),
      motion_(motion),
      camera_(camera),
      controller_(controller) {}

void MainLoop::tick() {
  notch_.tick();
  button_.tick();
  motion_.tick();
  camera_.tick();
  controller_.tick();
}

}  // namespace scanner
