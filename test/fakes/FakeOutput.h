#pragma once

#include "scanner_core/IOutput.h"

namespace scanner {

// Records the level most recently written to the output.
class FakeOutput : public IOutput {
 public:
  void write(bool active) override { active_ = active; }

  bool isActive() const { return active_; }

 private:
  bool active_ = false;
};

}  // namespace scanner
