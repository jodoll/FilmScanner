#include "scanner_core/NotchSensor.h"

namespace scanner {

NotchSensor::NotchSensor(IInput& input, const NotchConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void NotchSensor::begin() {}

void NotchSensor::update() {}

void NotchSensor::applyConfig(const NotchConfig& config) { config_ = config; }

bool NotchSensor::consumeClosedEvent() { return false; }

bool NotchSensor::consumeOpenEvent() { return false; }

}  // namespace scanner
