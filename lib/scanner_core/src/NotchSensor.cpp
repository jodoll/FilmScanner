#include "scanner_core/NotchSensor.h"

namespace scanner {

NotchSensor::NotchSensor(IInput& input, const NotchConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void NotchSensor::begin() {}

void NotchSensor::update() {
  const bool isLevelActive = input_.read();
  if (isLevelActive && !isClosed_) {
    pendingClosedEvent_ = true;
    isClosed_ = true;
  }
}

void NotchSensor::applyConfig(const NotchConfig& config) { config_ = config; }

bool NotchSensor::consumeClosedEvent() {
  const bool event = pendingClosedEvent_;
  pendingClosedEvent_ = false;
  return event;
}

bool NotchSensor::consumeOpenEvent() { return false; }

}  // namespace scanner
