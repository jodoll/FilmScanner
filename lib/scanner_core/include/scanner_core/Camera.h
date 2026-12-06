#pragma once

#include <stdint.h>

#include "scanner_core/CameraConfig.h"
#include "scanner_core/ICamera.h"
#include "scanner_core/IClock.h"
#include "scanner_core/IOutput.h"
#include "scanner_core/Types.h"

namespace scanner {

class Camera : public ICamera {
 public:
  Camera(IOutput& focus, IOutput& shutter, const CameraConfig& config,
         IClock& clock);

  void start() override;
  void tick() override;
  void abort() override;
  void applyConfig(const CameraConfig& config);

  CameraPhase phase() const override { return phase_; }
  bool consumeDone() override;

 private:
  void beginFocus();
  void beginShutterPulse();
  void endShutterPulse();
  void completeSequence();

  IOutput& focus_;
  IOutput& shutter_;
  CameraConfig config_;
  IClock& clock_;
  CameraPhase phase_ = CameraPhase::IDLE;
  uint32_t deadlineMs_ = 0;
  bool isDonePending_ = false;
  bool isPulseAborted_ = false;
};

}  // namespace scanner
