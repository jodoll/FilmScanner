#pragma once

#include "scanner_core/INotchSensor.h"

namespace scanner {

// Scripted notch edge events. tick() only counts; the test sets the edge and
// the controller consumes it.
class FakeNotchSensor : public INotchSensor {
 public:
  void tick() override { ++tickCalls_; }

  bool consumeClosedEvent() override {
    bool event = isClosedPending_;
    isClosedPending_ = false;
    return event;
  }

  bool consumeOpenEvent() override {
    bool event = isOpenPending_;
    isOpenPending_ = false;
    return event;
  }

  void setClosedEvent() { isClosedPending_ = true; }
  void setOpenEvent() { isOpenPending_ = true; }

  int tickCalls_ = 0;

 private:
  bool isClosedPending_ = false;
  bool isOpenPending_ = false;
};

}  // namespace scanner
