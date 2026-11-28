#include "scanner_core/Logger.h"

namespace scanner {

Logger::Logger(ILogSink& sink, const LogConfig& config) : sink_(sink), config_(config) {}

void Logger::error(const char* message) {
  write(static_cast<uint8_t>(LogLevel::ERROR), message);
}

void Logger::debug(const char* message) {
  write(static_cast<uint8_t>(LogLevel::DEBUG), message);
}

void Logger::info(const char* message) {
  write(static_cast<uint8_t>(LogLevel::INFO), message);
}

void Logger::applyConfig(const LogConfig& config) {
  config_ = config;
}

void Logger::write(uint8_t level, const char* message) {
  if (level > config_.level) {
    return;
  }
  sink_.write(level, message);
}

}  // namespace scanner
