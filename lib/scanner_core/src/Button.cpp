#include "scanner_core/Button.h"

namespace scanner {

Button::Button(IInput& input, const ButtonConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

void Button::begin() { isIgnoringBootContact_ = input_.read(); }

void Button::update() {
  const bool isLevelActive = input_.read();
  const uint32_t now = clock_.nowMs();

  updatePressedState(isLevelActive, now);

  if (isIgnoringBootContact_) {
    exitIgnoreOnRelease(isLevelActive);
    return;
  }
  emitShortPressOnRelease();
}

void Button::updatePressedState(bool isLevelActive, uint32_t now) {
  if (isLevelActive != lastLevelActive_) {
    lastLevelActive_ = isLevelActive;
    lastLevelChangeMs_ = now;
  } else if (isLevelStableLongEnough(now)) {
    isPressed_ = isLevelActive;
  }
}

bool Button::isLevelStableLongEnough(uint32_t now) const {
  return (now - lastLevelChangeMs_) >= config_.debounceMs;
}

void Button::exitIgnoreOnRelease(bool isLevelActive) {
  if (!isLevelActive) {
    isIgnoringBootContact_ = false;
    isPressInProgress_ = false;  // the boot press never belonged to this detector
  }
}

void Button::emitShortPressOnRelease() {
  const bool wasPressInProgress = isPressInProgress_;
  isPressInProgress_ = isPressed_;
  if (wasPressInProgress && !isPressInProgress_) {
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
