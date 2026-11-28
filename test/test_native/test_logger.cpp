#include <gtest/gtest.h>

#include <cstring>
#include <inttypes.h>
#include <string>

#include "fakes/FakeLogSink.h"
#include "scanner_core/LogConfig.h"
#include "scanner_core/Logger.h"

namespace scanner {
namespace {

constexpr LogConfig kInfoLevel{2};  // docs/05 §6: the default level is INFO
constexpr LogConfig kWarnLevel{1};
constexpr LogConfig kDebugLevel{3};

class LoggerTest : public ::testing::Test {
 protected:
  FakeLogSink sink_;
  Logger logger_{sink_, kInfoLevel};
};

TEST_F(LoggerTest, ErrorMessageReachesSinkWithLevelZero) {
  logger_.error("run failed");

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(sink_.lastLevel(), 0);
  EXPECT_STREQ(sink_.lastMessage(), "run failed");
}

TEST_F(LoggerTest, DebugMessageReachesSinkAtDebugLevel) {
  Logger logger{sink_, kDebugLevel};

  logger.debug("step timing");

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(sink_.lastLevel(), 3);
  EXPECT_STREQ(sink_.lastMessage(), "step timing");
}

TEST_F(LoggerTest, DebugMessageIsDroppedAtInfoLevel) {
  logger_.debug("step timing");

  EXPECT_FALSE(sink_.hasLine());
}

TEST_F(LoggerTest, InfoMessageReachesSinkWithLevelTwo) {
  logger_.info("run started");

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(sink_.lastLevel(), 2);
  EXPECT_STREQ(sink_.lastMessage(), "run started");
}

TEST_F(LoggerTest, WarnMessageReachesSinkWithLevelOne) {
  Logger logger{sink_, kWarnLevel};

  logger.warn("eeprom invalid, defaults loaded");

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(sink_.lastLevel(), 1);
  EXPECT_STREQ(sink_.lastMessage(), "eeprom invalid, defaults loaded");
}

TEST_F(LoggerTest, FormatArgumentsAreRenderedIntoMessage) {
  logger_.info("pos=%" PRId32 " of=%" PRIu32, static_cast<int32_t>(-42), 7u);

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_STREQ(sink_.lastMessage(), "pos=-42 of=7");
}

TEST_F(LoggerTest, OversizedMessageIsTruncatedToLineBuffer) {
  const std::string oversized(120, 'x');

  logger_.info("%s", oversized.c_str());

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(strlen(sink_.lastMessage()), Logger::kLineBufferSize - 1u);
}

TEST_F(LoggerTest, ApplyConfigRaisesLevelImmediately) {
  logger_.debug("step timing");
  ASSERT_FALSE(sink_.hasLine());

  logger_.applyConfig(kDebugLevel);

  logger_.debug("step timing");
  EXPECT_TRUE(sink_.hasLine());
}

class LoggerErrorVisibilityTest : public ::testing::TestWithParam<uint8_t> {
 protected:
  FakeLogSink sink_;
  Logger logger_{sink_, LogConfig{GetParam()}};
};

TEST_P(LoggerErrorVisibilityTest, ErrorPassesAtEveryConfiguredLevel) {
  logger_.error("run failed");

  ASSERT_TRUE(sink_.hasLine());
  EXPECT_EQ(sink_.lastLevel(), 0);
  EXPECT_STREQ(sink_.lastMessage(), "run failed");
}

INSTANTIATE_TEST_SUITE_P(ConfiguredLevels, LoggerErrorVisibilityTest,
                         ::testing::Values(0, 1, 2, 3));

}  // namespace
}  // namespace scanner
