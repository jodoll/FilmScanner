#include <gtest/gtest.h>

#include "fakes/FakeStepperMotor.h"
#include "scanner_core/MotionConfig.h"
#include "scanner_core/StepperMotionController.h"

namespace scanner {
namespace {

constexpr MotionConfig kConfig{1000, 500, 400, 25, 5000};
constexpr MotionConfig kZeroBudgetConfig{1000, 500, 400, 25, 0};
constexpr MotionConfig kZeroOffsetConfig{1000, 500, 400, 0, 5000};
constexpr MotionConfig kNegativeOffsetConfig{1000, 500, 400, -25, 5000};

class StepperMotionControllerTest : public ::testing::Test {
 protected:
  void SetUp() override { controller_.applyConfig(kConfig); }

  FakeStepperMotor motor_;
  StepperMotionController controller_{motor_, kConfig};
};

TEST_F(StepperMotionControllerTest, StartJogEnablesAndMovesByAmount) {
  controller_.startJog(200);

  EXPECT_TRUE(motor_.isEnabled());
  EXPECT_EQ(motor_.speedOfLastMove_, kConfig.jogSpeed);
  EXPECT_EQ(motor_.accelerationOfLastMove_, kConfig.acceleration);
  EXPECT_TRUE(motor_.isRunning());
  EXPECT_EQ(motor_.target_, 200);
}

TEST_F(StepperMotionControllerTest, StartSeekMovesByTheSeekBudget) {
  controller_.startSeek();

  EXPECT_TRUE(motor_.isEnabled());
  EXPECT_EQ(motor_.speedOfLastMove_, kConfig.seekSpeed);
  EXPECT_EQ(motor_.accelerationOfLastMove_, kConfig.acceleration);
  EXPECT_TRUE(motor_.isRunning());
  EXPECT_EQ(motor_.target_, kConfig.maxSeekSteps);
}

TEST_F(StepperMotionControllerTest, ApplyOffsetMovesByTheConfiguredOffset) {
  controller_.applyOffset();

  EXPECT_TRUE(motor_.isEnabled());
  EXPECT_TRUE(motor_.isRunning());
  EXPECT_EQ(motor_.target_, kConfig.offsetSteps);
}

TEST_F(StepperMotionControllerTest, ApplyOffsetWithZeroOffsetStartsNoMotion) {
  FakeStepperMotor zeroOffsetMotor;
  StepperMotionController zeroOffsetController{zeroOffsetMotor, kZeroOffsetConfig};

  zeroOffsetController.applyOffset();

  EXPECT_FALSE(zeroOffsetMotor.isRunning());
}

TEST_F(StepperMotionControllerTest, ApplyOffsetWithNegativeOffsetMovesBackward) {
  FakeStepperMotor negativeOffsetMotor;
  StepperMotionController negativeOffsetController{
      negativeOffsetMotor, kNegativeOffsetConfig};

  negativeOffsetController.applyOffset();

  EXPECT_EQ(negativeOffsetMotor.target_, kNegativeOffsetConfig.offsetSteps);
}

TEST_F(StepperMotionControllerTest, TickAdvancesTheMotorWhileEnabled) {
  controller_.enable();

  controller_.tick();

  EXPECT_EQ(motor_.tickCalls_, 1);
}

TEST_F(StepperMotionControllerTest, TickDoesNotAdvanceTheMotorWhileDisabled) {
  controller_.tick();

  EXPECT_EQ(motor_.tickCalls_, 0);
}

TEST_F(StepperMotionControllerTest, StartSeekWithZeroBudgetMovesUnlimited) {
  FakeStepperMotor zeroBudgetMotor;
  StepperMotionController zeroBudgetController{zeroBudgetMotor, kZeroBudgetConfig};

  zeroBudgetController.startSeek();

  EXPECT_EQ(zeroBudgetMotor.target_, 1000000);
}

TEST_F(StepperMotionControllerTest, StopDeceleratesAndStaysEnergized) {
  controller_.startJog(100);

  controller_.stop();

  EXPECT_TRUE(motor_.isRunning());
  EXPECT_TRUE(motor_.isDecelerating_);
  EXPECT_TRUE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, HaltStopsImmediatelyAndStaysEnergized) {
  controller_.startJog(100);

  controller_.halt();

  EXPECT_FALSE(motor_.isRunning());
  EXPECT_TRUE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, EnableEnergizesTheMotor) {
  controller_.enable();

  EXPECT_TRUE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, DisableDeenergizesTheMotor) {
  controller_.enable();

  controller_.disable();

  EXPECT_FALSE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, IdleDeenergizesTheMotor) {
  motor_.enable();  // energized, like after a move

  controller_.idle();

  EXPECT_FALSE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, IdleKeepsMotorEnergizedWhileOverridden) {
  controller_.enable();
  controller_.idle();

  EXPECT_TRUE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, DisableClearsTheMaintenanceOverride) {
  controller_.enable();
  controller_.disable();
  controller_.idle();

  EXPECT_FALSE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, HaltClearsTheMaintenanceOverride) {
  controller_.enable();
  controller_.halt();
  controller_.idle();

  EXPECT_FALSE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, StartSeekClearsTheMaintenanceOverride) {
  controller_.enable();
  controller_.startSeek();
  controller_.idle();

  EXPECT_FALSE(motor_.isEnabled());
}

TEST_F(StepperMotionControllerTest, StartJogClearsMaintenanceOverride) {
  controller_.enable();
  controller_.startJog(100);
  controller_.idle();

  EXPECT_FALSE(motor_.isEnabled());
}

}  // namespace
}  // namespace scanner
