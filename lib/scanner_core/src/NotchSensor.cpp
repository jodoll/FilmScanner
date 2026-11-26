#include "scanner_core/NotchSensor.h"

namespace scanner {

NotchSensor::NotchSensor(IInput& input, const NotchConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void NotchSensor::begin() {}

void NotchSensor::update() {
  const bool isLevelActive = input_.read();
  const uint32_t now = clock_.nowMs();
  if (isLevelActive != lastLevelActive_) {
    lastLevelActive_ = isLevelActive;
    lastLevelChangeMs_ = now;
  } else if ((now - lastLevelChangeMs_) >= config_.debounceMs) {
    if (isLevelActive && !isClosed_) {
      pendingClosedEvent_ = true;
      isClosed_ = true;
    } else if (!isLevelActive && isClosed_) {
      pendingOpenEvent_ = true;
      isClosed_ = false;
    }
  }
}

void NotchSensor::applyConfig(const NotchConfig& config) { config_ = config; }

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
