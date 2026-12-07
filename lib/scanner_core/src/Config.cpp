#include "scanner_core/Config.h"

namespace scanner {

namespace {

constexpr uint16_t kRunCurrentMinMa = 100;
constexpr uint16_t kRunCurrentMaxMa = 2000;
constexpr uint8_t kHoldCurrentMaxPercent = 100;

constexpr uint16_t kSeekSpeedMinStepsPerSecond = 50;
constexpr uint16_t kSeekSpeedMaxStepsPerSecond = 2000;
constexpr uint16_t kAccelerationMinStepsPerSecond2 = 100;
constexpr uint16_t kAccelerationMaxStepsPerSecond2 = 20000;
constexpr uint16_t kJogSpeedMinStepsPerSecond = 50;
constexpr uint16_t kJogSpeedMaxStepsPerSecond = 1000;
constexpr int32_t kOffsetStepsMin = -5000;
constexpr int32_t kOffsetStepsMax = 5000;
constexpr uint32_t kMaxSeekStepsMinWhenEnabled = 100;
constexpr uint32_t kMaxSeekStepsMax = 1000000;

constexpr uint16_t kNotchDebounceMinMs = 2;
constexpr uint16_t kNotchDebounceMaxMs = 100;
constexpr uint16_t kButtonDebounceMinMs = 5;
constexpr uint16_t kButtonDebounceMaxMs = 100;
constexpr uint16_t kLongPressMinMs = 500;
constexpr uint16_t kLongPressMaxMs = 10000;
constexpr uint16_t kNotchTimeoutMinMs = 1000;
constexpr uint16_t kNotchTimeoutMaxMs = 60000;
constexpr uint16_t kStatusPeriodMaxMs = 60000;
constexpr uint16_t kSettleMaxMs = 5000;
constexpr uint16_t kFocusMaxMs = 5000;
constexpr uint16_t kShutterMinMs = 10;
constexpr uint16_t kShutterMaxMs = 2000;
constexpr uint16_t kPostShotMaxMs = 5000;

constexpr uint8_t kHighestLogLevel = static_cast<uint8_t>(LogLevel::DEBUG);

bool isInUnsignedRange(uint32_t value, uint32_t minimum, uint32_t maximum) {
  return value >= minimum && value <= maximum;
}

bool isInSignedRange(int32_t value, int32_t minimum, int32_t maximum) {
  return value >= minimum && value <= maximum;
}

bool isMicrosteps(uint16_t value) {
  switch (value) {
    case 1:
    case 2:
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
      return true;
    default:
      return false;
  }
}

}  // namespace

Config defaultConfig() {
  Config config{};
  config.driver.microsteps = 16;
  config.driver.runCurrentMa = 900;
  config.driver.holdCurrentPercent = 50;
  config.driver.stealthChop = true;

  config.motion.seekSpeed = 400;
  config.motion.acceleration = 2000;
  config.motion.jogSpeed = 200;
  config.motion.offsetSteps = 0;
  config.motion.maxSeekSteps = 0;

  config.notch.debounceMs = 10;
  config.button.debounceMs = 20;
  config.button.longPressMs = 2000;
  config.run.notchTimeoutMs = 15000;
  config.run.statusPeriodMs = 0;

  config.camera.settleMs = 200;
  config.camera.focusMs = 300;
  config.camera.shutterMs = 150;
  config.camera.postShotMs = 300;

  config.log.level = static_cast<uint8_t>(LogLevel::INFO);
  return config;
}

ErrorCode validateConfig(const Config& config) {
  if (!isMicrosteps(config.driver.microsteps)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.driver.runCurrentMa, kRunCurrentMinMa,
                         kRunCurrentMaxMa)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (config.driver.holdCurrentPercent > kHoldCurrentMaxPercent) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.motion.seekSpeed, kSeekSpeedMinStepsPerSecond,
                         kSeekSpeedMaxStepsPerSecond)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.motion.acceleration,
                         kAccelerationMinStepsPerSecond2,
                         kAccelerationMaxStepsPerSecond2)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.motion.jogSpeed, kJogSpeedMinStepsPerSecond,
                         kJogSpeedMaxStepsPerSecond)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInSignedRange(config.motion.offsetSteps, kOffsetStepsMin,
                       kOffsetStepsMax)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.motion.maxSeekSteps, 0u, kMaxSeekStepsMax)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (config.motion.maxSeekSteps != 0 &&
      config.motion.maxSeekSteps < kMaxSeekStepsMinWhenEnabled) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.notch.debounceMs, kNotchDebounceMinMs,
                         kNotchDebounceMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.button.debounceMs, kButtonDebounceMinMs,
                         kButtonDebounceMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.button.longPressMs, kLongPressMinMs,
                         kLongPressMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (config.button.longPressMs <= config.button.debounceMs) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.run.notchTimeoutMs, kNotchTimeoutMinMs,
                         kNotchTimeoutMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.run.statusPeriodMs, 0, kStatusPeriodMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.camera.settleMs, 0, kSettleMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.camera.focusMs, 0, kFocusMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.camera.shutterMs, kShutterMinMs,
                         kShutterMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (!isInUnsignedRange(config.camera.postShotMs, 0, kPostShotMaxMs)) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  if (config.log.level > kHighestLogLevel) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  return ErrorCode::NONE;
}

}  // namespace scanner
