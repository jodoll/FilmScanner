#include "scanner_core/Button.h"

namespace scanner {

Button::Button(IInput& input, const ButtonConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void Button::begin() { ignoreUntilRelease_ = input_.read(); }

void Button::update() {
  const bool active = input_.read();
  const uint32_t now = clock_.nowMs();
  if (active != rawActive_) {
    rawActive_ = active;
    rawChangedMs_ = now;
  } else if ((now - rawChangedMs_) >= config_.debounceMs) {
    debouncedActive_ = active;
  }

  if (ignoreUntilRelease_) {
    if (!active) {
      ignoreUntilRelease_ = false;
      pressedOnLastUpdate_ = false;
    }
    return;
  }
  const bool wasActive = pressedOnLastUpdate_;
  pressedOnLastUpdate_ = debouncedActive_;
  if (wasActive && !debouncedActive_) {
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
