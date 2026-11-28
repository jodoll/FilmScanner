#include "scanner_core/Button.h"

namespace scanner {

Button::Button(IInput& input, const ButtonConfig& config, IClock& clock)
    : input_(input), config_(config), clock_(clock) {}

// Does not adopt the level: a contact held at boot must not look like a press.
void Button::begin() { isIgnoringBootContact_ = input_.read(); }

void Button::update() {
  const bool isLevelActive = input_.read();
  const uint32_t now = clock_.nowMs();

  updatePressedState(isLevelActive, now);

  if (isIgnoringBootContact_) {
    exitIgnoreIfReleased(isLevelActive, now);
    return;
  }
  emitLongPressIfPressedLongEnough(now);
  endPressIfReleased();
}

void Button::updatePressedState(bool isLevelActive, uint32_t now) {
  if (level_.detectEdge(isLevelActive, now, config_.debounceMs) ==
      DebouncedLevel::Edge::BECAME_ACTIVE) {
    pressStartMs_ = now;
  }
}

bool Button::isPressed() const { return level_.stable(); }

void Button::emitLongPressIfPressedLongEnough(uint32_t now) {
  if (isPressed() && !isLongPressEmitted_ && isLongPressDue(now)) {
    pendingEvent_ = ButtonEvent::LONG_PRESS;
    isLongPressEmitted_ = true;
  }
}

bool Button::isLongPressDue(uint32_t now) const {
  return (now - pressStartMs_) >= config_.longPressMs;
}

void Button::exitIgnoreIfReleased(bool isLevelActive, uint32_t now) {
  if (!isLevelActive && level_.rawHasHeldFor(now, config_.debounceMs)) {
    isIgnoringBootContact_ = false;
  }
}

void Button::endPressIfReleased() {
  const bool wasPressInProgress = isPressInProgress_;
  isPressInProgress_ = isPressed();
  if (!wasPressInProgress || isPressInProgress_) {
    return;
  }
  if (isLongPressEmitted_) {
    isLongPressEmitted_ = false;
    return;
  }
  pendingEvent_ = ButtonEvent::SHORT_PRESS;
}

void Button::applyConfig(const ButtonConfig& config) { config_ = config; }

ButtonEvent Button::consumeEvent() {
  const ButtonEvent event = pendingEvent_;
  pendingEvent_ = ButtonEvent::NONE;
  return event;
}

}  // namespace scanner
