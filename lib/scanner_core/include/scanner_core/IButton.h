#pragma once

#include "scanner_core/Types.h"

namespace scanner {

// Debounced control-input events. Debounce and the long-press policy stay in
// the implementation; consumers only see a completed short or long press.
class IButton {
 public:
  virtual ~IButton() = default;

  virtual void tick() = 0;
  virtual ButtonEvent consumeEvent() = 0;
};

}  // namespace scanner
