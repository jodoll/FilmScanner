#pragma once

#include "scanner_core/IInput.h"

namespace scanner {

// Test control: setActive(true) means the pin reads active (LOW).
class FakeInput : public IInput {
 public:
  bool read() const override { return active_; }

  void setActive(bool active) { active_ = active; }

 private:
  bool active_ = false;
};

}  // namespace scanner
