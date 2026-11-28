#pragma once

#include <stdarg.h>

#include "scanner_core/ILogSink.h"
#include "scanner_core/LogConfig.h"

namespace scanner {

// Level filtering and fixed-buffer formatting for one log line. A message is
// forwarded to the sink when its level is at or below the configured level;
// the sink receives the structured level and rendered message, and the HAL
// renders the "LOG <LEVEL>" wire prefix. See docs/03-architecture.md §3 and
// docs/05-serial-protocol.md §6.
class Logger {
 public:
  static constexpr uint8_t kLineBufferSize = 96;  // docs/03 §10: log line 96 bytes

  Logger(ILogSink& sink, const LogConfig& config);

  void error(const char* format, ...) __attribute__((format(printf, 2, 3)));
  void warn(const char* format, ...) __attribute__((format(printf, 2, 3)));
  void debug(const char* format, ...) __attribute__((format(printf, 2, 3)));
  void info(const char* format, ...) __attribute__((format(printf, 2, 3)));

  void applyConfig(const LogConfig& config);

 private:
  void writeAt(uint8_t level, const char* format, va_list args);

  ILogSink& sink_;
  LogConfig config_;
  char buffer_[kLineBufferSize];
};

}  // namespace scanner
