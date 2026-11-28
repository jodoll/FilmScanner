#include "scanner_core/NotchSensor.h"

namespace scanner {

NotchSensor::NotchSensor(IInput& input, const NotchConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void NotchSensor::begin() { level_.begin(input_.read(), clock_.nowMs()); }

void NotchSensor::update() {
  const bool isLevelActive = input_.read();
  updateStableLevel(isLevelActive, clock_.nowMs());
}

void NotchSensor::updateStableLevel(bool isLevelActive, uint32_t now) {
  const DebouncedLevel::Edge edge =
      level_.detectEdge(isLevelActive, now, config_.debounceMs);
  if (edge == DebouncedLevel::Edge::BECAME_ACTIVE) {
    pendingClosedEvent_ = true;
  } else if (edge == DebouncedLevel::Edge::BECAME_INACTIVE) {
    pendingOpenEvent_ = true;
  }
}

void NotchSensor::applyConfig(const NotchConfig& config) {
  config_ = config;
  level_.restartWindow(input_.read(), clock_.nowMs());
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
