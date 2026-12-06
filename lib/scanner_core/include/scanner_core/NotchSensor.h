#pragma once

#include "scanner_core/DebouncedLevel.h"
#include "scanner_core/IClock.h"
#include "scanner_core/IInput.h"
#include "scanner_core/INotchSensor.h"
#include "scanner_core/NotchConfig.h"

namespace scanner {

// Debounced notch input: exposes the stable level and one-shot open/closed
// transition events. See docs/03-architecture.md §7.1.
class NotchSensor : public INotchSensor {
 public:
  NotchSensor(IInput& input, const NotchConfig& config, IClock& clock);

  void begin();
  void tick() override;
  void applyConfig(const NotchConfig& config);
  bool consumeClosedEvent() override;
  bool consumeOpenEvent() override;

 private:
  void updateStableLevel(bool isLevelActive, uint32_t now);

  IInput& input_;
  NotchConfig config_;
  IClock& clock_;
  DebouncedLevel level_;
  bool pendingClosedEvent_ = false;
  bool pendingOpenEvent_ = false;
};

}  // namespace scanner
