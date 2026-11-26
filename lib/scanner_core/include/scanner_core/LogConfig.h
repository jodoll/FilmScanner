#pragma once

#include <stdint.h>

namespace scanner {

// Wire levels per docs/05-serial-protocol.md §6.
enum class LogLevel : uint8_t {
  ERROR = 0,
  WARN = 1,
  INFO = 2,
  DEBUG = 3,
};

struct LogConfig {
  uint8_t level;
};

}  // namespace scanner
