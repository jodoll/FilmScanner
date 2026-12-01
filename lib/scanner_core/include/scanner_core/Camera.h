#pragma once

#include <stdint.h>

#include "scanner_core/CameraConfig.h"
#include "scanner_core/IOutput.h"
#include "scanner_core/Types.h"

namespace scanner {

class Camera {
 public:
  Camera(IOutput& focus, IOutput& shutter, const CameraConfig& config);

  void start(uint32_t now);
  void tick(uint32_t now);
  void abort();
  void applyConfig(const CameraConfig& config);

  CameraPhase phase() const { return phase_; }
  bool consumeDone();

 private:
  void beginFocus(uint32_t now);
  void beginShutterPulse(uint32_t now);
  void endShutterPulse(uint32_t now);
  void completeSequence();

  IOutput& focus_;
  IOutput& shutter_;
  CameraConfig config_;
  CameraPhase phase_ = CameraPhase::IDLE;
  uint32_t deadlineMs_ = 0;
  bool isDonePending_ = false;
  bool isPulseAborted_ = false;
};

}  // namespace scanner
