#include <gtest/gtest.h>

#include "fakes/FakeLogSink.h"
#include "scanner_core/LogConfig.h"
#include "scanner_core/Logger.h"

namespace scanner {
namespace {

constexpr LogConfig kInfoLevel{2};  // docs/05 §6: the default level is INFO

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

}  // namespace
}  // namespace scanner
