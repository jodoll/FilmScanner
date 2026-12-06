#pragma once

#include "scanner_core/IButton.h"

namespace scanner {

// Scripted control-input event. tick() only counts; the test sets the event and
// the controller consumes it.
class FakeButton : public IButton {
 public:
  void tick() override { ++tickCalls_; }

  ButtonEvent consumeEvent() override {
    ButtonEvent event = event_;
    event_ = ButtonEvent::NONE;
    return event;
  }

  void setEvent(ButtonEvent event) { event_ = event; }

  int tickCalls_ = 0;

 private:
  ButtonEvent event_ = ButtonEvent::NONE;
};

}  // namespace scanner
