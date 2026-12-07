#include <gtest/gtest.h>

#include "scanner_core/Config.h"

namespace scanner {
namespace {

// ---------------------------------------------------------------------------
// Factory defaults
// ---------------------------------------------------------------------------
TEST(ConfigDefaults, MatchTheDocumentedFactoryValues) {
  const Config config = defaultConfig();

  EXPECT_EQ(config.driver.microsteps, 16);
  EXPECT_EQ(config.driver.runCurrentMa, 900);
  EXPECT_EQ(config.driver.holdCurrentPercent, 50);
  EXPECT_TRUE(config.driver.stealthChop);

  EXPECT_EQ(config.motion.seekSpeed, 400);
  EXPECT_EQ(config.motion.acceleration, 2000);
  EXPECT_EQ(config.motion.jogSpeed, 200);
  EXPECT_EQ(config.motion.offsetSteps, 0);
  EXPECT_EQ(config.motion.maxSeekSteps, 0u);

  EXPECT_EQ(config.notch.debounceMs, 10);
  EXPECT_EQ(config.button.debounceMs, 20);
  EXPECT_EQ(config.button.longPressMs, 2000);
  EXPECT_EQ(config.run.notchTimeoutMs, 15000);
  EXPECT_EQ(config.run.statusPeriodMs, 0);

  EXPECT_EQ(config.camera.settleMs, 200);
  EXPECT_EQ(config.camera.focusMs, 300);
  EXPECT_EQ(config.camera.shutterMs, 150);
  EXPECT_EQ(config.camera.postShotMs, 300);

  EXPECT_EQ(config.log.level, 2);
}

// ---------------------------------------------------------------------------
// microsteps
// ---------------------------------------------------------------------------
Config withMicrosteps(uint16_t value) {
  Config config = defaultConfig();
  config.driver.microsteps = value;
  return config;
}

class MicrostepsAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(MicrostepsAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withMicrosteps(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(DocumentedValues, MicrostepsAccepted,
                         ::testing::Values(1, 2, 4, 8, 16, 32, 64));

class MicrostepsRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(MicrostepsRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withMicrosteps(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OtherValues, MicrostepsRejected,
                         ::testing::Values(0, 3, 128));

// ---------------------------------------------------------------------------
// runCurrentMa
// ---------------------------------------------------------------------------
Config withRunCurrentMa(uint16_t value) {
  Config config = defaultConfig();
  config.driver.runCurrentMa = value;
  return config;
}

class RunCurrentAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(RunCurrentAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withRunCurrentMa(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, RunCurrentAccepted,
                         ::testing::Values(100, 900, 2000));

class RunCurrentRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(RunCurrentRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withRunCurrentMa(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, RunCurrentRejected,
                         ::testing::Values(99, 2001));

// ---------------------------------------------------------------------------
// holdCurrentPercent
// ---------------------------------------------------------------------------
Config withHoldCurrentPercent(uint8_t value) {
  Config config = defaultConfig();
  config.driver.holdCurrentPercent = value;
  return config;
}

class HoldCurrentAccepted : public ::testing::TestWithParam<uint8_t> {};

TEST_P(HoldCurrentAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withHoldCurrentPercent(GetParam())),
            ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, HoldCurrentAccepted,
                         ::testing::Values(0, 50, 100));

class HoldCurrentRejected : public ::testing::TestWithParam<uint8_t> {};

TEST_P(HoldCurrentRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withHoldCurrentPercent(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, HoldCurrentRejected,
                         ::testing::Values(101, 255));

// ---------------------------------------------------------------------------
// seekSpeed
// ---------------------------------------------------------------------------
Config withSeekSpeed(uint16_t value) {
  Config config = defaultConfig();
  config.motion.seekSpeed = value;
  return config;
}

class SeekSpeedAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(SeekSpeedAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withSeekSpeed(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, SeekSpeedAccepted,
                         ::testing::Values(50, 400, 2000));

class SeekSpeedRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(SeekSpeedRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withSeekSpeed(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, SeekSpeedRejected,
                         ::testing::Values(49, 2001, 65535));

// ---------------------------------------------------------------------------
// acceleration
// ---------------------------------------------------------------------------
Config withAcceleration(uint16_t value) {
  Config config = defaultConfig();
  config.motion.acceleration = value;
  return config;
}

class AccelerationAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(AccelerationAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withAcceleration(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, AccelerationAccepted,
                         ::testing::Values(100, 2000, 20000));

class AccelerationRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(AccelerationRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withAcceleration(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, AccelerationRejected,
                         ::testing::Values(99, 20001, 65535));

// ---------------------------------------------------------------------------
// jogSpeed
// ---------------------------------------------------------------------------
Config withJogSpeed(uint16_t value) {
  Config config = defaultConfig();
  config.motion.jogSpeed = value;
  return config;
}

class JogSpeedAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(JogSpeedAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withJogSpeed(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, JogSpeedAccepted,
                         ::testing::Values(50, 200, 1000));

class JogSpeedRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(JogSpeedRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withJogSpeed(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, JogSpeedRejected,
                         ::testing::Values(49, 1001, 65535));

// ---------------------------------------------------------------------------
// offsetSteps
// ---------------------------------------------------------------------------
Config withOffsetSteps(int32_t value) {
  Config config = defaultConfig();
  config.motion.offsetSteps = value;
  return config;
}

class OffsetStepsAccepted : public ::testing::TestWithParam<int32_t> {};

TEST_P(OffsetStepsAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withOffsetSteps(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, OffsetStepsAccepted,
                         ::testing::Values(-5000, 0, 5000));

class OffsetStepsRejected : public ::testing::TestWithParam<int32_t> {};

TEST_P(OffsetStepsRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withOffsetSteps(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, OffsetStepsRejected,
                         ::testing::Values(-5001, 5001, 2147483647));

// ---------------------------------------------------------------------------
// maxSeekSteps
// ---------------------------------------------------------------------------
Config withMaxSeekSteps(uint32_t value) {
  Config config = defaultConfig();
  config.motion.maxSeekSteps = value;
  return config;
}

class MaxSeekStepsAccepted : public ::testing::TestWithParam<uint32_t> {};

TEST_P(MaxSeekStepsAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withMaxSeekSteps(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(DisabledAndInRange, MaxSeekStepsAccepted,
                         ::testing::Values(0u, 100u, 500000u, 1000000u));

class MaxSeekStepsRejected : public ::testing::TestWithParam<uint32_t> {};

TEST_P(MaxSeekStepsRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withMaxSeekSteps(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, MaxSeekStepsRejected,
                         ::testing::Values(1u, 99u, 1000001u));

// ---------------------------------------------------------------------------
// notchDebounceMs
// ---------------------------------------------------------------------------
Config withNotchDebounceMs(uint16_t value) {
  Config config = defaultConfig();
  config.notch.debounceMs = value;
  return config;
}

class NotchDebounceAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(NotchDebounceAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withNotchDebounceMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, NotchDebounceAccepted,
                         ::testing::Values(2, 10, 100));

class NotchDebounceRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(NotchDebounceRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withNotchDebounceMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, NotchDebounceRejected,
                         ::testing::Values(1, 101, 65535));

// ---------------------------------------------------------------------------
// buttonDebounceMs
// ---------------------------------------------------------------------------
Config withButtonDebounceMs(uint16_t value) {
  Config config = defaultConfig();
  config.button.debounceMs = value;
  return config;
}

class ButtonDebounceAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(ButtonDebounceAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withButtonDebounceMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, ButtonDebounceAccepted,
                         ::testing::Values(5, 20, 100));

class ButtonDebounceRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(ButtonDebounceRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withButtonDebounceMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, ButtonDebounceRejected,
                         ::testing::Values(4, 101, 65535));

// ---------------------------------------------------------------------------
// longPressMs
// ---------------------------------------------------------------------------
Config withLongPressMs(uint16_t value) {
  Config config = defaultConfig();
  config.button.longPressMs = value;
  return config;
}

class LongPressAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(LongPressAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withLongPressMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, LongPressAccepted,
                         ::testing::Values(500, 2000, 10000));

class LongPressRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(LongPressRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withLongPressMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, LongPressRejected,
                         ::testing::Values(499, 10001, 65535));

// ---------------------------------------------------------------------------
// longPressMs against buttonDebounceMs
// ---------------------------------------------------------------------------
struct ButtonTiming {
  uint16_t debounceMs;
  uint16_t longPressMs;
};

Config withButtonTiming(ButtonTiming timing) {
  Config config = defaultConfig();
  config.button.debounceMs = timing.debounceMs;
  config.button.longPressMs = timing.longPressMs;
  return config;
}

class LongPressLongerThanDebounce
    : public ::testing::TestWithParam<ButtonTiming> {};

TEST_P(LongPressLongerThanDebounce, IsAccepted) {
  ASSERT_EQ(validateConfig(withButtonTiming(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(EveryCombination, LongPressLongerThanDebounce,
                         ::testing::Values(ButtonTiming{5, 500},
                                           ButtonTiming{100, 500}));

class LongPressNotLongerThanDebounce
    : public ::testing::TestWithParam<ButtonTiming> {};

TEST_P(LongPressNotLongerThanDebounce, IsRejected) {
  ASSERT_EQ(validateConfig(withButtonTiming(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(EqualOrShorter, LongPressNotLongerThanDebounce,
                         ::testing::Values(ButtonTiming{600, 500},
                                           ButtonTiming{600, 600}));

// ---------------------------------------------------------------------------
// notchTimeoutMs
// ---------------------------------------------------------------------------
Config withNotchTimeoutMs(uint16_t value) {
  Config config = defaultConfig();
  config.run.notchTimeoutMs = value;
  return config;
}

class NotchTimeoutAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(NotchTimeoutAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withNotchTimeoutMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, NotchTimeoutAccepted,
                         ::testing::Values(1000, 15000, 60000));

class NotchTimeoutRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(NotchTimeoutRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withNotchTimeoutMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, NotchTimeoutRejected,
                         ::testing::Values(999, 60001, 65535));

// ---------------------------------------------------------------------------
// settleMs
// ---------------------------------------------------------------------------
Config withSettleMs(uint16_t value) {
  Config config = defaultConfig();
  config.camera.settleMs = value;
  return config;
}

class SettleAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(SettleAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withSettleMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, SettleAccepted,
                         ::testing::Values(0, 200, 5000));

class SettleRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(SettleRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withSettleMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, SettleRejected,
                         ::testing::Values(5001, 65535));

// ---------------------------------------------------------------------------
// focusMs
// ---------------------------------------------------------------------------
Config withFocusMs(uint16_t value) {
  Config config = defaultConfig();
  config.camera.focusMs = value;
  return config;
}

class FocusAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(FocusAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withFocusMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, FocusAccepted,
                         ::testing::Values(0, 300, 5000));

class FocusRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(FocusRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withFocusMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, FocusRejected,
                         ::testing::Values(5001, 65535));

// ---------------------------------------------------------------------------
// shutterMs
// ---------------------------------------------------------------------------
Config withShutterMs(uint16_t value) {
  Config config = defaultConfig();
  config.camera.shutterMs = value;
  return config;
}

class ShutterAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(ShutterAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withShutterMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, ShutterAccepted,
                         ::testing::Values(10, 150, 2000));

class ShutterRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(ShutterRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withShutterMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(OutsideTheRange, ShutterRejected,
                         ::testing::Values(9, 2001, 65535));

// ---------------------------------------------------------------------------
// postShotMs
// ---------------------------------------------------------------------------
Config withPostShotMs(uint16_t value) {
  Config config = defaultConfig();
  config.camera.postShotMs = value;
  return config;
}

class PostShotAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(PostShotAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withPostShotMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, PostShotAccepted,
                         ::testing::Values(0, 300, 5000));

class PostShotRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(PostShotRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withPostShotMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, PostShotRejected,
                         ::testing::Values(5001, 65535));

// ---------------------------------------------------------------------------
// logLevel
// ---------------------------------------------------------------------------
Config withLogLevel(uint8_t value) {
  Config config = defaultConfig();
  config.log.level = value;
  return config;
}

class LogLevelAccepted : public ::testing::TestWithParam<uint8_t> {};

TEST_P(LogLevelAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withLogLevel(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(EveryLevel, LogLevelAccepted,
                         ::testing::Values(0, 1, 2, 3));

class LogLevelRejected : public ::testing::TestWithParam<uint8_t> {};

TEST_P(LogLevelRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withLogLevel(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, LogLevelRejected,
                         ::testing::Values(4, 255));

// ---------------------------------------------------------------------------
// statusPeriodMs
// ---------------------------------------------------------------------------
Config withStatusPeriodMs(uint16_t value) {
  Config config = defaultConfig();
  config.run.statusPeriodMs = value;
  return config;
}

class StatusPeriodAccepted : public ::testing::TestWithParam<uint16_t> {};

TEST_P(StatusPeriodAccepted, IsAccepted) {
  ASSERT_EQ(validateConfig(withStatusPeriodMs(GetParam())), ErrorCode::NONE);
}

INSTANTIATE_TEST_SUITE_P(BoundariesAndDefault, StatusPeriodAccepted,
                         ::testing::Values(0, 1000, 60000));

class StatusPeriodRejected : public ::testing::TestWithParam<uint16_t> {};

TEST_P(StatusPeriodRejected, IsRejected) {
  ASSERT_EQ(validateConfig(withStatusPeriodMs(GetParam())),
            ErrorCode::VALUE_OUT_OF_RANGE);
}

INSTANTIATE_TEST_SUITE_P(AboveTheRange, StatusPeriodRejected,
                         ::testing::Values(60001, 65535));

}  // namespace
}  // namespace scanner
