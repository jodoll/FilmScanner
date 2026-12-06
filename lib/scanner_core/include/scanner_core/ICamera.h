#pragma once

#include "scanner_core/Types.h"

namespace scanner {

// Activity-level photo sequence. Timings and output polarity stay in the
// implementation; consumers start and abort a sequence and see when it is done.
class ICamera {
 public:
  virtual ~ICamera() = default;

  virtual void start() = 0;
  virtual void abort() = 0;
  virtual void tick() = 0;

  virtual CameraPhase phase() const = 0;
  virtual bool consumeDone() = 0;
};

}  // namespace scanner
