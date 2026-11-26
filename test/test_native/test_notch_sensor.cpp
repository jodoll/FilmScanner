#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeInput.h"
#include "scanner_core/NotchConfig.h"
#include "scanner_core/NotchSensor.h"

namespace scanner {
namespace {

constexpr NotchConfig kConfig{10};

class NotchSensorTest : public ::testing::Test {
 protected:
  FakeInput input_;
  FakeClock clock_;
  NotchSensor notch_{input_, kConfig, clock_};
};

TEST_F(NotchSensorTest, BeginWithOpenInputEmitsNoEvents) {
  notch_.begin();

  EXPECT_FALSE(notch_.consumeClosedEvent());
  EXPECT_FALSE(notch_.consumeOpenEvent());
}

}  // namespace
}  // namespace scanner
