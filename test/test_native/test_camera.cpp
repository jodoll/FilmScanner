#include <gtest/gtest.h>

#include "fakes/FakeOutput.h"
#include "scanner_core/Camera.h"
#include "scanner_core/CameraConfig.h"

namespace scanner {
namespace {

constexpr CameraConfig kConfig{100, 50, 40, 200};

class CameraTest : public ::testing::Test {
 protected:
  FakeOutput focus_;
  FakeOutput shutter_;
  Camera camera_{focus_, shutter_, kConfig};
};

TEST_F(CameraTest, StartEntersSettleWithoutActivatingAnOutput) {
  camera_.start(0);

  EXPECT_EQ(camera_.phase(), CameraPhase::SETTLE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
}

}  // namespace
}  // namespace scanner
