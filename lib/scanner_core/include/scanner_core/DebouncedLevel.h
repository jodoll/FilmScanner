#pragma once

#include <stdint.h>

namespace scanner {

// Tracks a raw level and its debounced stable level: the raw level must hold
// for debounceMs before the stable level follows it. See
// docs/03-architecture.md §7.1 and §7.2.
class DebouncedLevel {
 public:
  enum class Edge { NONE, BECAME_ACTIVE, BECAME_INACTIVE };

  // Adopts the raw level as the initial stable level and starts the window.
  void begin(bool isLevelActive, uint32_t now);

  // Samples the raw level; returns the stable edge that became due, if any.
  Edge detectEdge(bool isLevelActive, uint32_t now, uint16_t debounceMs);

  // Restarts the window from the current raw level; the stable level stays.
  void restartWindow(bool isLevelActive, uint32_t now);

  bool stable() const { return isStableActive_; }

  // True once the raw level has held for the debounce window.
  bool rawHasHeldFor(uint32_t now, uint16_t debounceMs) const;

 private:
  bool lastLevelActive_ = false;
  uint32_t lastLevelChangeMs_ = 0;
  bool isStableActive_ = false;
};

}  // namespace scanner
