#include "scanner_core/Logger.h"

namespace scanner {

Logger::Logger(ILogSink& sink, const LogConfig& config) : sink_(sink), config_(config) {}

void Logger::error(const char* message) {
  // docs/05-serial-protocol.md §6: 0 = ERROR.
  sink_.write(0, message);
}

void Logger::debug(const char* message) {
  // docs/05-serial-protocol.md §6: 3 = DEBUG.
  sink_.write(3, message);
}

}  // namespace scanner
