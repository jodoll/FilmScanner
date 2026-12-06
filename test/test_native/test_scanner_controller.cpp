#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeInput.h"
#include "fakes/FakeMotionController.h"
#include "fakes/FakeOutput.h"
#include "scanner_core/Button.h"
#include "scanner_core/ButtonConfig.h"
#include "scanner_core/Camera.h"
#include "scanner_core/CameraConfig.h"
#include "scanner_core/NotchConfig.h"
#include "scanner_core/NotchSensor.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

constexpr NotchConfig kNotchConfig{10};
constexpr ButtonConfig kButtonConfig{10, 2000};
constexpr CameraConfig kCameraConfig{100, 50, 40, 200};

class ControllerTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeInput notchInput_;
  FakeInput buttonInput_;
  FakeOutput focus_;
  FakeOutput shutter_;
  FakeClock clock_;
  NotchSensor notch_{notchInput_, kNotchConfig, clock_};
  Button button_{buttonInput_, kButtonConfig, clock_};
  Camera camera_{focus_, shutter_, kCameraConfig, clock_};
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

TEST_F(ControllerTest, TickSamplesNotchSensor) {
  notch_.begin();
  notchInput_.setActive(true);

  clock_.advance(kNotchConfig.debounceMs);
  controller_.tick();
  clock_.advance(kNotchConfig.debounceMs);
  controller_.tick();

  EXPECT_TRUE(notch_.consumeClosedEvent());
}

TEST_F(ControllerTest, ShortPressInIdleEntersSeek) {
  controller_.begin();
  button_.begin();
  buttonInput_.setActive(true);

  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();
  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();

  buttonInput_.setActive(false);
  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();
  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

TEST_F(ControllerTest, LongPressInIdleEntersSeek) {
  controller_.begin();
  button_.begin();
  buttonInput_.setActive(true);

  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();
  clock_.advance(kButtonConfig.debounceMs + 1);
  controller_.tick();

  clock_.advance(kButtonConfig.longPressMs);
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

TEST_F(ControllerTest, TickAdvancesTheCamera) {
  camera_.start();

  clock_.advance(kCameraConfig.settleMs);
  controller_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
}

}  // namespace
}  // namespace scanner
