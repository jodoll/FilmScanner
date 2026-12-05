#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeInput.h"
#include "fakes/FakeMotionController.h"
#include "scanner_core/NotchConfig.h"
#include "scanner_core/NotchSensor.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

constexpr NotchConfig kNotchConfig{10};

class ControllerTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeInput notchInput_;
  FakeClock clock_;
  NotchSensor notch_{notchInput_, kNotchConfig, clock_};
  ScannerController controller_{motion_, notch_};
};

TEST_F(ControllerTest, StartsInBootUntilBeginCompletes) {
  ASSERT_EQ(controller_.state(), State::BOOT);
}

TEST_F(ControllerTest, BeginCompletesBootAndIdlesTheMotor) {
  controller_.begin(0);

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.idleCalls_, 1);
}

TEST_F(ControllerTest, TickPollsMotion) {
  controller_.tick(0);

  EXPECT_EQ(motion_.pollCalls_, 1);
}

TEST_F(ControllerTest, TickSamplesNotchSensor) {
  notch_.begin();
  notchInput_.setActive(true);

  clock_.advance(kNotchConfig.debounceMs);
  controller_.tick(clock_.nowMs());
  clock_.advance(kNotchConfig.debounceMs);
  controller_.tick(clock_.nowMs());

  EXPECT_TRUE(notch_.consumeClosedEvent());
}

}  // namespace
}  // namespace scanner
