#pragma once

#include "scanner_core/IClock.h"

namespace scanner {

// Test control: advance(ms) moves simulated time forward.
class FakeClock : public IClock {
 public:
  uint32_t nowMs() const override { return nowMs_; }

  void advance(uint32_t ms) { nowMs_ += ms; }

 private:
  uint32_t nowMs_ = 0;
};

}  // namespace scanner
