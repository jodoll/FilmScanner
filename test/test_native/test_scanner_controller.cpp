#include <gtest/gtest.h>

#include "fakes/FakeMotionController.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

class ControllerTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  ScannerController controller_{motion_};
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

}  // namespace
}  // namespace scanner
