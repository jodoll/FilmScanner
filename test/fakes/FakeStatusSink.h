#pragma once

#include "scanner_core/IStatusSink.h"

namespace scanner {

// Test double: records every status handed to the sink.
class FakeStatusSink : public IStatusSink {
 public:
  void write(const StatusSnapshot& status) override {
    last_ = status;
    ++writeCalls_;
  }

  int writeCalls_ = 0;
  StatusSnapshot last_{};
};

}  // namespace scanner
