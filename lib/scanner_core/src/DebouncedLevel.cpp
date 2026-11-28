#include "scanner_core/DebouncedLevel.h"

namespace scanner {

void DebouncedLevel::begin(bool isLevelActive, uint32_t now) {
  lastLevelActive_ = isLevelActive;
  lastLevelChangeMs_ = now;
  isStableActive_ = isLevelActive;
}

DebouncedLevel::Edge DebouncedLevel::detectEdge(bool isLevelActive,
                                                uint32_t now,
                                                uint16_t debounceMs) {
  if (isLevelActive != lastLevelActive_) {
    lastLevelActive_ = isLevelActive;
    lastLevelChangeMs_ = now;
    return Edge::NONE;
  }
  if (!rawHasHeldFor(now, debounceMs) || isLevelActive == isStableActive_) {
    return Edge::NONE;
  }
  isStableActive_ = isLevelActive;
  return isStableActive_ ? Edge::BECAME_ACTIVE : Edge::BECAME_INACTIVE;
}

void DebouncedLevel::restartWindow(bool isLevelActive, uint32_t now) {
  lastLevelActive_ = isLevelActive;
  lastLevelChangeMs_ = now;
}

bool DebouncedLevel::rawHasHeldFor(uint32_t now, uint16_t debounceMs) const {
  return (now - lastLevelChangeMs_) >= debounceMs;
}

}  // namespace scanner
