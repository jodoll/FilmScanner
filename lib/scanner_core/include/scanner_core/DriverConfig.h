#pragma once

#include <stdint.h>

namespace scanner {

// The persisted record keeps stealthChop as a byte so an invalid stored value
// can be rejected before mapping; the consumer sees a bool. See ADR-0007.
struct DriverConfig {
  uint16_t microsteps;
  uint16_t runCurrentMa;
  uint8_t  holdCurrentPercent;
  bool     stealthChop;
};

}  // namespace scanner
