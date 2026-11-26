#pragma once

#include "scanner_core/ButtonConfig.h"
#include "scanner_core/IClock.h"
#include "scanner_core/IInput.h"
#include "scanner_core/Types.h"

namespace scanner {

// Debounced control input: a short press acts on release, a press held for
// longPressMs fires while held, and a contact held at boot is ignored until
// released. See docs/03-architecture.md §7.2.
class Button {
 public:
  Button(IInput& input, const ButtonConfig& config, IClock& clock);

  void begin();
  void update();
  void applyConfig(const ButtonConfig& config);
  ButtonEvent consumeEvent();

 private:
  void updatePressedState(bool isLevelActive, uint32_t now);
  bool isLevelDebounced(uint32_t now) const;
  bool isLongPressDue(uint32_t now) const;
  void exitIgnoreIfReleased(bool isLevelActive, uint32_t now);
  void emitLongPressIfPressedLongEnough(uint32_t now);
  void endPressIfReleased();

  IInput& input_;
  ButtonConfig config_;
  IClock& clock_;
  bool lastLevelActive_ = false;
  uint32_t lastLevelChangeMs_ = 0;
  bool isPressed_ = false;
  bool isPressInProgress_ = false;
  bool isLongPressEmitted_ = false;
  bool isIgnoringBootContact_ = false;
  uint32_t pressStartMs_ = 0;
  ButtonEvent pendingEvent_ = ButtonEvent::NONE;
};

}  // namespace scanner
