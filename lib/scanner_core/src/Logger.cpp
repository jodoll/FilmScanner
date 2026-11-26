#include "scanner_core/Logger.h"

namespace scanner {

Logger::Logger(ILogSink& sink, const LogConfig& config) : sink_(sink), config_(config) {}

void Logger::error(const char* message) {
  sink_.write(static_cast<uint8_t>(LogLevel::ERROR), message);
}

void Logger::debug(const char* message) {
  sink_.write(static_cast<uint8_t>(LogLevel::DEBUG), message);
}

}  // namespace scanner
