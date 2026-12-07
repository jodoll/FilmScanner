#pragma once

#include <stdint.h>

#include "scanner_core/IEventSink.h"

namespace scanner {

// Test double: records emitted events in order.
class FakeEventSink : public IEventSink {
 public:
  void emit(const Event& event) override {
    if (count_ < kMaxEvents) {
      events_[count_++] = event;
    }
  }

  uint8_t count() const { return count_; }
  const Event& at(uint8_t index) const { return events_[index]; }

 private:
  static constexpr uint8_t kMaxEvents = 16;

  Event events_[kMaxEvents]{};
  uint8_t count_ = 0;
};

}  // namespace scanner
