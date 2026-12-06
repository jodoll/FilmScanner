#pragma once

#include "scanner_core/ICamera.h"

namespace scanner {

// Scripted photo sequence. The test starts it, sets the phase it reports and
// scripts the done completion; tick() only counts.
class FakeCamera : public ICamera {
 public:
  void start() override { ++startCalls_; }
  void abort() override { ++abortCalls_; }
  void tick() override { ++tickCalls_; }

  CameraPhase phase() const override { return phase_; }

  bool consumeDone() override {
    bool isDone = isDonePending_;
    isDonePending_ = false;
    return isDone;
  }

  void setPhase(CameraPhase phase) { phase_ = phase; }
  void setDone() { isDonePending_ = true; }

  int startCalls_ = 0;
  int abortCalls_ = 0;
  int tickCalls_ = 0;

 private:
  CameraPhase phase_ = CameraPhase::IDLE;
  bool isDonePending_ = false;
};

}  // namespace scanner
