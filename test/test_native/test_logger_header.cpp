// Logger.h must be self-contained: it is included before anything else in this
// translation unit, so it cannot borrow declarations from another include.
#include "scanner_core/Logger.h"

#include <gtest/gtest.h>

#include "fakes/FakeLogSink.h"

namespace scanner {
namespace {

TEST(LoggerHeader, CompilesStandaloneAndLogs) {
  FakeLogSink sink;
  Logger logger{sink, LogConfig{2}};

  logger.info("standalone");

  ASSERT_TRUE(sink.hasLine());
  EXPECT_STREQ(sink.lastMessage(), "standalone");
}

}  // namespace
}  // namespace scanner
