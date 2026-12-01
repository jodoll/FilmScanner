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

  CameraPhase phase() const { return phase_; }

 private:
  IOutput& focus_;
  IOutput& shutter_;
  CameraConfig config_;
  CameraPhase phase_ = CameraPhase::IDLE;
};

}  // namespace scanner
