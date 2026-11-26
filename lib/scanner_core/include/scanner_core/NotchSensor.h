#pragma once

#include "scanner_core/IClock.h"
#include "scanner_core/IInput.h"
#include "scanner_core/NotchConfig.h"

namespace scanner {

// Debounced notch input: exposes the stable level and one-shot open/closed
// transition events. See docs/03-architecture.md §7.1.
class NotchSensor {
 public:
  NotchSensor(IInput& input, const NotchConfig& config, IClock& clock);

  void begin();
  void update();
  void applyConfig(const NotchConfig& config);
  bool consumeClosedEvent();
  bool consumeOpenEvent();

 private:
  void updateStableLevel(bool isLevelActive, uint32_t now);
  bool isLevelDebounced(uint32_t now) const;
  void applyStableLevelChange(bool isLevelActive);

  IInput& input_;
  NotchConfig config_;
  IClock& clock_;
  bool pendingClosedEvent_ = false;
  bool pendingOpenEvent_ = false;
  bool isStableClosed_ = false;
  bool lastLevelActive_ = false;
  uint32_t lastLevelChangeMs_ = 0;
};

}  // namespace scanner
