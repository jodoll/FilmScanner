#include "scanner_core/NotchSensor.h"

namespace scanner {

NotchSensor::NotchSensor(IInput& input, const NotchConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void NotchSensor::begin() {
  const bool isLevelActive = input_.read();
  lastLevelActive_ = isLevelActive;
  isStableClosed_ = isLevelActive;
}

void NotchSensor::update() {
  const bool isLevelActive = input_.read();
  updateStableLevel(isLevelActive, clock_.nowMs());
}

void NotchSensor::updateStableLevel(bool isLevelActive, uint32_t now) {
  if (isLevelActive != lastLevelActive_) {
    lastLevelActive_ = isLevelActive;
    lastLevelChangeMs_ = now;
    return;
  }
  if (isLevelDebounced(now) && isLevelActive != isStableClosed_) {
    applyStableLevelChange(isLevelActive);
  }
}

bool NotchSensor::isLevelDebounced(uint32_t now) const {
  return (now - lastLevelChangeMs_) >= config_.debounceMs;
}

void NotchSensor::applyStableLevelChange(bool isLevelActive) {
  isStableClosed_ = isLevelActive;
  if (isLevelActive) {
    pendingClosedEvent_ = true;
  } else {
    pendingOpenEvent_ = true;
  }
}

void NotchSensor::applyConfig(const NotchConfig& config) {
  config_ = config;
  lastLevelActive_ = input_.read();
  lastLevelChangeMs_ = clock_.nowMs();
}

bool NotchSensor::consumeClosedEvent() {
  const bool event = pendingClosedEvent_;
  pendingClosedEvent_ = false;
  return event;
}

bool NotchSensor::consumeOpenEvent() {
  const bool event = pendingOpenEvent_;
  pendingOpenEvent_ = false;
  return event;
}

}  // namespace scanner
