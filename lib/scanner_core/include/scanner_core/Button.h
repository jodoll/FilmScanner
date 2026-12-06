#pragma once

#include "scanner_core/ButtonConfig.h"
#include "scanner_core/DebouncedLevel.h"
#include "scanner_core/IButton.h"
#include "scanner_core/IClock.h"
#include "scanner_core/IInput.h"
#include "scanner_core/Types.h"

namespace scanner {

// Debounced control input: a short press acts on release, a press held for
// longPressMs fires while held, and a contact held at boot is ignored until
// released. See docs/03-architecture.md §7.2.
class Button : public IButton {
 public:
  Button(IInput& input, const ButtonConfig& config, IClock& clock);

  void begin();
  void tick() override;
  void applyConfig(const ButtonConfig& config);
  ButtonEvent consumeEvent() override;

 private:
  void updatePressedState(bool isLevelActive, uint32_t now);
  bool isPressed() const;
  bool isLongPressDue(uint32_t now) const;
  void exitIgnoreIfReleased(bool isLevelActive, uint32_t now);
  void emitLongPressIfPressedLongEnough(uint32_t now);
  void endPressIfReleased();

  IInput& input_;
  ButtonConfig config_;
  IClock& clock_;
  DebouncedLevel level_;
  bool isPressInProgress_ = false;
  bool isLongPressEmitted_ = false;
  bool isIgnoringBootContact_ = false;
  uint32_t pressStartMs_ = 0;
  ButtonEvent pendingEvent_ = ButtonEvent::NONE;
};

}  // namespace scanner
