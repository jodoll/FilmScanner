#include "scanner_core/Button.h"

namespace scanner {

Button::Button(IInput& input, const ButtonConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void Button::begin() { ignoreUntilRelease_ = input_.read(); }

void Button::update() {
  const bool active = input_.read();
  if (ignoreUntilRelease_) {
    pressedOnLastUpdate_ = active;
    if (!active) {
      ignoreUntilRelease_ = false;
    }
    return;
  }
  const bool wasActive = pressedOnLastUpdate_;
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
