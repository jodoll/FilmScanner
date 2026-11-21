#include "scanner_core/Button.h"

namespace scanner {

Button::Button(IInput& input, const ButtonConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void Button::begin() {}

void Button::update() {
  const bool wasActive = pressedOnLastUpdate_;
  const bool active = input_.read();
  pressedOnLastUpdate_ = active;
  if (wasActive && !active) {
    pendingEvent_ = ButtonEvent::SHORT_PRESS;
  }
}

void Button::applyConfig(const ButtonConfig& config) { config_ = config; }

ButtonEvent Button::consumeEvent() {
  const ButtonEvent event = pendingEvent_;
  pendingEvent_ = ButtonEvent::NONE;
  return event;
}

}  // namespace scanner
