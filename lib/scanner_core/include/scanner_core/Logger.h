#pragma once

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
  Logger(ILogSink& sink, const LogConfig& config);

  void error(const char* message);
  void debug(const char* message);
  void info(const char* message);

  void applyConfig(const LogConfig& config);

 private:
  void write(uint8_t level, const char* message);

  ILogSink& sink_;
  LogConfig config_;
};

}  // namespace scanner
