#include <stdio.h>

#include "scanner_core/Logger.h"

namespace scanner {

Logger::Logger(ILogSink& sink, const LogConfig& config) : sink_(sink), config_(config) {}

void Logger::error(const char* format, ...) {
  va_list args;
  va_start(args, format);
  writeAt(static_cast<uint8_t>(LogLevel::ERROR), format, args);
  va_end(args);
}

void Logger::warn(const char* format, ...) {
  va_list args;
  va_start(args, format);
  writeAt(static_cast<uint8_t>(LogLevel::WARN), format, args);
  va_end(args);
}

void Logger::debug(const char* format, ...) {
  va_list args;
  va_start(args, format);
  writeAt(static_cast<uint8_t>(LogLevel::DEBUG), format, args);
  va_end(args);
}

void Logger::info(const char* format, ...) {
  va_list args;
  va_start(args, format);
  writeAt(static_cast<uint8_t>(LogLevel::INFO), format, args);
  va_end(args);
}

void Logger::applyConfig(const LogConfig& config) {
  config_ = config;
}

void Logger::writeAt(uint8_t level, const char* format, va_list args) {
  if (level > config_.level) {
    return;
  }
  vsnprintf(buffer_, sizeof(buffer_), format, args);
  sink_.write(level, buffer_);
}

}  // namespace scanner
