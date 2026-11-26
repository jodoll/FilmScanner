#pragma once

#include <string.h>

#include "scanner_core/ILogSink.h"

namespace scanner {

// Test double: records the last line handed to the sink. The message pointer
// only stays valid during write(), so the line is copied.
class FakeLogSink : public ILogSink {
 public:
  void write(uint8_t level, const char* message) override {
    hasLine_ = true;
    lastLevel_ = level;
    strncpy(message_, message, sizeof(message_) - 1);
    message_[sizeof(message_) - 1] = '\0';
  }

  bool hasLine() const { return hasLine_; }
  uint8_t lastLevel() const { return lastLevel_; }
  const char* lastMessage() const { return message_; }

 private:
  static constexpr uint8_t kBufferSize = 128;

  bool hasLine_ = false;
  uint8_t lastLevel_ = 0;
  char message_[kBufferSize] = "";
};

}  // namespace scanner
