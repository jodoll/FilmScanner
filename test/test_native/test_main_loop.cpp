#include <gtest/gtest.h>

#include "fakes/FakeButton.h"
#include "fakes/FakeCamera.h"
#include "fakes/FakeClock.h"
#include "fakes/FakeEventSink.h"
#include "fakes/FakeMotionController.h"
#include "fakes/FakeNotchSensor.h"
#include "fakes/FakeStatusSink.h"
#include "scanner_core/MainLoop.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

class MainLoopTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeNotchSensor notch_;
  FakeButton button_;
  FakeCamera camera_;
  FakeClock clock_;
  FakeEventSink events_;
  FakeStatusSink status_;
  ScannerController controller_{motion_, notch_, button_, camera_, clock_,
                                events_, status_, RunConfig{15000, 0}};
  MainLoop loop_{notch_, button_, motion_, camera_, controller_};
};

TEST_F(MainLoopTest, TickAdvancesTheNotchSensor) {
  loop_.tick();

  EXPECT_EQ(notch_.tickCalls_, 1);
}

TEST_F(MainLoopTest, TickAdvancesTheButton) {
  loop_.tick();

  EXPECT_EQ(button_.tickCalls_, 1);
}

TEST_F(MainLoopTest, TickAdvancesMotion) {
  loop_.tick();

  EXPECT_EQ(motion_.tickCalls_, 1);
}

TEST_F(MainLoopTest, TickAdvancesTheCamera) {
  loop_.tick();

  EXPECT_EQ(camera_.tickCalls_, 1);
}

TEST_F(MainLoopTest, TickRunsTheController) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);

  loop_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

}  // namespace
}  // namespace scanner
