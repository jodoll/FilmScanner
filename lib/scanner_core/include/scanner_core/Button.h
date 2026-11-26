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
  IInput& input_;
  ButtonConfig config_;
  IClock& clock_;
  bool pressedOnLastUpdate_ = false;
  bool rawActive_ = false;
  bool debouncedActive_ = false;
  bool ignoreUntilRelease_ = false;
  uint32_t rawChangedMs_ = 0;
  ButtonEvent pendingEvent_ = ButtonEvent::NONE;
};

}  // namespace scanner
