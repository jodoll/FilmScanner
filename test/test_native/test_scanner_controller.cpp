#include <gtest/gtest.h>

#include "fakes/FakeButton.h"
#include "fakes/FakeCamera.h"
#include "fakes/FakeMotionController.h"
#include "fakes/FakeNotchSensor.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

class ControllerTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeNotchSensor notch_;
  FakeButton button_;
  FakeCamera camera_;
  ScannerController controller_{motion_, notch_, button_, camera_};
};

TEST_F(ControllerTest, StartsInBootUntilBeginCompletes) {
  ASSERT_EQ(controller_.state(), State::BOOT);
}

TEST_F(ControllerTest, BeginCompletesBootAndIdlesTheMotor) {
  controller_.begin();

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.idleCalls_, 1);
}

TEST_F(ControllerTest, TickAdvancesMotion) {
  controller_.tick();

  EXPECT_EQ(motion_.tickCalls_, 1);
}

TEST_F(ControllerTest, TickAdvancesNotchSensor) {
  controller_.tick();

  EXPECT_EQ(notch_.tickCalls_, 1);
}

TEST_F(ControllerTest, ShortPressInIdleEntersSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);

  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

TEST_F(ControllerTest, LongPressInIdleEntersSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::LONG_PRESS);

  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

TEST_F(ControllerTest, TickAdvancesTheCamera) {
  controller_.tick();

  EXPECT_EQ(camera_.tickCalls_, 1);
}

}  // namespace
}  // namespace scanner
