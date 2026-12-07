#include <gtest/gtest.h>

#include "fakes/FakeButton.h"
#include "fakes/FakeCamera.h"
#include "fakes/FakeClock.h"
#include "fakes/FakeEventSink.h"
#include "fakes/FakeMotionController.h"
#include "fakes/FakeNotchSensor.h"
#include "fakes/FakeStatusSink.h"
#include "scanner_core/ScannerController.h"

namespace scanner {
namespace {

constexpr uint16_t kNotchTimeoutMs = 15000;
constexpr uint16_t kStatusPeriodDisabled = 0;
constexpr uint16_t kStatusPeriodMs = 1000;

class ControllerTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeNotchSensor notch_;
  FakeButton button_;
  FakeCamera camera_;
  FakeClock clock_;
  FakeEventSink events_;
  FakeStatusSink status_;
  ScannerController controller_{
      motion_, notch_, button_, camera_, clock_, events_, status_,
      RunConfig{kNotchTimeoutMs, kStatusPeriodDisabled}};
};

class PeriodicStatusTest : public ::testing::Test {
 protected:
  FakeMotionController motion_;
  FakeNotchSensor notch_;
  FakeButton button_;
  FakeCamera camera_;
  FakeClock clock_;
  FakeEventSink events_;
  FakeStatusSink status_;
  ScannerController controller_{
      motion_, notch_, button_, camera_, clock_, events_, status_,
      RunConfig{kNotchTimeoutMs, kStatusPeriodMs}};
};

TEST_F(ControllerTest, StartsInBootUntilBeginCompletes) {
  ASSERT_EQ(controller_.state(), State::BOOT);
}

TEST_F(ControllerTest, BeginCompletesBootAndIdlesTheMotor) {
  controller_.begin();

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.idleCalls_, 1);
}

TEST_F(ControllerTest, ScanOneFrameStartsASingleFrameFromIdle) {
  controller_.begin();

  EXPECT_EQ(controller_.scanOneFrame(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::SEEK);
  EXPECT_EQ(controller_.mode(), Mode::SINGLE);
}

TEST_F(ControllerTest, ScanOneFrameResetsTheFrameIndex) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  camera_.setDone();
  controller_.tick();
  button_.setEvent(ButtonEvent::LONG_PRESS);
  controller_.tick();

  ASSERT_EQ(controller_.scanOneFrame(), ErrorCode::NONE);
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();

  ASSERT_GT(events_.count(), 0);
  const Event& lastEvent = events_.at(events_.count() - 1);
  EXPECT_EQ(lastEvent.type, EventType::FRAME_STARTED);
  EXPECT_EQ(lastEvent.value, 1);
}

TEST_F(ControllerTest, SingleFrameDoneReportsThePosition) {
  controller_.begin();
  ASSERT_EQ(controller_.scanOneFrame(), ErrorCode::NONE);
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.position_ = 1358;

  camera_.setDone();
  controller_.tick();

  ASSERT_GT(events_.count(), 0);
  const Event& lastEvent = events_.at(events_.count() - 1);
  EXPECT_EQ(lastEvent.type, EventType::STEP_DONE);
  EXPECT_EQ(lastEvent.value, 1358);
}

TEST_F(ControllerTest, ApplyConfigUsesTheNewNotchTimeoutForTheNextSeek) {
  controller_.begin();
  controller_.applyConfig(RunConfig{5000, kStatusPeriodDisabled});
  ASSERT_EQ(controller_.startContinuousRun(), ErrorCode::NONE);

  clock_.advance(5000);
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, SingleFrameTimeoutReportsTheError) {
  controller_.begin();
  ASSERT_EQ(controller_.scanOneFrame(), ErrorCode::NONE);

  clock_.advance(kNotchTimeoutMs);
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::STEP_FAILED);
  EXPECT_EQ(events_.at(0).code, static_cast<uint8_t>(ErrorCode::NOTCH_TIMEOUT));
  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, SingleFrameStopReportsTheReason) {
  controller_.begin();
  ASSERT_EQ(controller_.scanOneFrame(), ErrorCode::NONE);

  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::STEP_STOPPED);
  EXPECT_EQ(events_.at(0).code, static_cast<uint8_t>(StopReason::REQUEST));
  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, JogStartsAManualMove) {
  controller_.begin();

  EXPECT_EQ(controller_.jog(100), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::JOG);
  EXPECT_EQ(motion_.jogCalls_, 1);
  EXPECT_EQ(motion_.lastJogAmount_, 100);
}

TEST_F(ControllerTest, JogRejectsZeroSteps) {
  controller_.begin();

  EXPECT_EQ(controller_.jog(0), ErrorCode::VALUE_OUT_OF_RANGE);
  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.jogCalls_, 0);
}

TEST_F(ControllerTest, JogDoneReportsTheStepsAndPosition) {
  controller_.begin();
  ASSERT_EQ(controller_.jog(100), ErrorCode::NONE);
  motion_.position_ = 100;

  motion_.finishMove();
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::JOG_DONE);
  EXPECT_EQ(events_.at(0).value, 100);
  EXPECT_EQ(events_.at(0).value2, 100);
}

TEST_F(ControllerTest, JogStopReportsTheReason) {
  controller_.begin();
  ASSERT_EQ(controller_.jog(-100), ErrorCode::NONE);

  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::JOG_STOPPED);
  EXPECT_EQ(events_.at(0).code, static_cast<uint8_t>(StopReason::REQUEST));
  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, ShootRunsTheCameraOnce) {
  controller_.begin();

  EXPECT_EQ(controller_.shootCurrentFrame(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::CAMERA);
  EXPECT_EQ(controller_.mode(), Mode::SHOOT);
  EXPECT_EQ(camera_.startCalls_, 1);
}

TEST_F(ControllerTest, ShotDoneEmitsShotDone) {
  controller_.begin();
  ASSERT_EQ(controller_.shootCurrentFrame(), ErrorCode::NONE);

  camera_.setDone();
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::SHOT_DONE);
  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, ShotStopReportsTheReason) {
  controller_.begin();
  ASSERT_EQ(controller_.shootCurrentFrame(), ErrorCode::NONE);

  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::SHOT_STOPPED);
  EXPECT_EQ(events_.at(0).code, static_cast<uint8_t>(StopReason::REQUEST));
  EXPECT_EQ(camera_.abortCalls_, 1);
  EXPECT_EQ(controller_.state(), State::IDLE);
}

TEST_F(ControllerTest, AbortInIdleHaltsAndIdlesTheMotor) {
  controller_.begin();

  EXPECT_EQ(controller_.abort(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.haltCalls_, 1);
  EXPECT_EQ(motion_.idleCalls_, 2);
}

TEST_F(ControllerTest, AbortDuringARunHaltsAndEndsTheRun) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  EXPECT_EQ(controller_.abort(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.haltCalls_, 1);
  EXPECT_EQ(motion_.idleCalls_, 2);
  ASSERT_GE(events_.count(), 2);
  const Event& lastEvent = events_.at(events_.count() - 1);
  EXPECT_EQ(lastEvent.type, EventType::RUN_STOPPED);
  EXPECT_EQ(lastEvent.code, static_cast<uint8_t>(StopReason::ABORT));
}

TEST_F(ControllerTest, StartBeginsAContinuousRun) {
  controller_.begin();

  EXPECT_EQ(controller_.startContinuousRun(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::SEEK);
  EXPECT_EQ(controller_.mode(), Mode::RUN);
}

TEST_F(ControllerTest, StopDuringARunEndsAfterTheCurrentFrame) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  EXPECT_EQ(controller_.stop(), ErrorCode::NONE);
  EXPECT_EQ(controller_.state(), State::SEEK);

  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  camera_.setDone();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::IDLE);
  const Event& lastEvent = events_.at(events_.count() - 1);
  EXPECT_EQ(lastEvent.type, EventType::RUN_STOPPED);
  EXPECT_EQ(lastEvent.code, static_cast<uint8_t>(StopReason::REQUEST));
  EXPECT_EQ(lastEvent.value, 1);
}

TEST_F(ControllerTest, EnableKeepsTheMotorEnergized) {
  controller_.begin();

  EXPECT_EQ(controller_.enable(), ErrorCode::NONE);
  EXPECT_EQ(motion_.enableCalls_, 1);
  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::MOTOR_STATE);
  EXPECT_EQ(events_.at(0).code, 1);
}

TEST_F(ControllerTest, DisableReleasesTheMotor) {
  controller_.begin();

  EXPECT_EQ(controller_.disable(), ErrorCode::NONE);
  EXPECT_EQ(motion_.disableCalls_, 1);
  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::MOTOR_STATE);
  EXPECT_EQ(events_.at(0).code, 0);
}

TEST_F(ControllerTest, EnableOutsideIdleIsRejected) {
  controller_.begin();
  ASSERT_EQ(controller_.startContinuousRun(), ErrorCode::NONE);

  EXPECT_EQ(controller_.enable(), ErrorCode::BUSY);
  EXPECT_EQ(motion_.enableCalls_, 0);
  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::RUN_STARTED);
}

TEST_F(ControllerTest, DisableOutsideIdleIsRejected) {
  controller_.begin();
  ASSERT_EQ(controller_.startContinuousRun(), ErrorCode::NONE);

  EXPECT_EQ(controller_.disable(), ErrorCode::BUSY);
  EXPECT_EQ(motion_.disableCalls_, 0);
  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::RUN_STARTED);
}

TEST_F(ControllerTest, SnapshotReportsTheCurrentStatus) {
  controller_.begin();
  motion_.position_ = 1358;
  motion_.isEnabled_ = true;
  camera_.setPhase(CameraPhase::SHUTTER);
  clock_.advance(12345);

  const StatusSnapshot status = controller_.snapshot();

  EXPECT_EQ(status.state, State::IDLE);
  EXPECT_EQ(status.mode, Mode::NONE);
  EXPECT_FALSE(status.stopRequested);
  EXPECT_TRUE(status.motorEnabled);
  EXPECT_EQ(status.camera, CameraPhase::SHUTTER);
  EXPECT_EQ(status.pos, 1358);
  EXPECT_EQ(status.frames, 0u);
  EXPECT_EQ(status.runFrames, 0u);
  EXPECT_EQ(status.lastError, ErrorCode::NONE);
  EXPECT_EQ(status.uptimeMs, 12345u);
}

TEST_F(PeriodicStatusTest, WritesAStatusWhenThePeriodElapses) {
  controller_.begin();
  clock_.advance(kStatusPeriodMs);

  controller_.tick();

  ASSERT_EQ(status_.writeCalls_, 1);
  EXPECT_EQ(status_.last_.state, State::IDLE);
}

TEST_F(ControllerTest, ShortPressInIdleEntersSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);

  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

TEST_F(ControllerTest, ShortPressInIdleStartsTheSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);

  controller_.tick();

  EXPECT_EQ(motion_.seekCalls_, 1);
}

TEST_F(ControllerTest, NotchInSeekStopsAndEntersStopping) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  notch_.setClosedEvent();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::STOPPING);
  EXPECT_EQ(motion_.stopCalls_, 1);
}

TEST_F(ControllerTest, MotionCompletionAfterStoppingAppliesTheOffset) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();

  motion_.finishMove();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::OFFSET);
  EXPECT_EQ(motion_.offsetCalls_, 1);
}

TEST_F(ControllerTest, MotionCompletionAfterOffsetStartsTheCamera) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();

  motion_.finishMove();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::CAMERA);
  EXPECT_EQ(camera_.startCalls_, 1);
}

TEST_F(ControllerTest, ZeroOffsetReachesTheCameraOnTheNextTick) {
  controller_.begin();
  motion_.movesOnOffset_ = false;
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();

  controller_.tick();
  EXPECT_EQ(controller_.state(), State::OFFSET);

  controller_.tick();
  EXPECT_EQ(controller_.state(), State::CAMERA);
  EXPECT_EQ(motion_.offsetCalls_, 1);
  EXPECT_EQ(camera_.startCalls_, 1);
}

TEST_F(ControllerTest, NotchInIdleDoesNotIdleTheMotorAgain) {
  controller_.begin();

  notch_.setClosedEvent();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.idleCalls_, 1);
}

TEST_F(ControllerTest, NotchInOffsetDoesNotRepeatTheOffset) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();

  notch_.setClosedEvent();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::OFFSET);
  EXPECT_EQ(motion_.offsetCalls_, 1);
}

TEST_F(ControllerTest, NotchInCameraDoesNotRestartTheShot) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();

  notch_.setClosedEvent();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::CAMERA);
  EXPECT_EQ(camera_.startCalls_, 1);
}

TEST_F(ControllerTest, CameraDoneAfterRunFrameStartsTheNextSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();

  camera_.setDone();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
  EXPECT_EQ(motion_.seekCalls_, 2);
  EXPECT_EQ(camera_.abortCalls_, 0);
}

TEST_F(ControllerTest, CameraDoneWithStopPendingEndsTheRun) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  camera_.setDone();
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.idleCalls_, 2);
  EXPECT_EQ(camera_.abortCalls_, 1);
  EXPECT_EQ(motion_.seekCalls_, 1);
}

TEST_F(ControllerTest, SeekTimesOutWhenTheNotchDoesNotClose) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  clock_.advance(kNotchTimeoutMs);
  controller_.tick();

  EXPECT_EQ(controller_.state(), State::IDLE);
  EXPECT_EQ(motion_.haltCalls_, 1);
  EXPECT_EQ(motion_.idleCalls_, 2);
}

TEST_F(ControllerTest, RunStartEmitsRunStarted) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);

  controller_.tick();

  ASSERT_EQ(events_.count(), 1);
  EXPECT_EQ(events_.at(0).type, EventType::RUN_STARTED);
}

TEST_F(ControllerTest, NotchEmitsTheMotionPosition) {
  controller_.begin();
  motion_.position_ = 1290;
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  notch_.setClosedEvent();
  controller_.tick();

  ASSERT_EQ(events_.count(), 2);
  EXPECT_EQ(events_.at(1).type, EventType::NOTCH);
  EXPECT_EQ(events_.at(1).value, 1290);
}

TEST_F(ControllerTest, FirstFrameStartsAtIndexOne) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();

  controller_.tick();

  ASSERT_EQ(events_.count(), 3);
  EXPECT_EQ(events_.at(2).type, EventType::FRAME_STARTED);
  EXPECT_EQ(events_.at(2).value, 1);
}

TEST_F(ControllerTest, FrameDoneReportsTheIndexAndPosition) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.position_ = 1358;

  camera_.setDone();
  controller_.tick();

  ASSERT_EQ(events_.count(), 4);
  EXPECT_EQ(events_.at(3).type, EventType::FRAME_DONE);
  EXPECT_EQ(events_.at(3).value, 1);
  EXPECT_EQ(events_.at(3).value2, 1358);
}

TEST_F(ControllerTest, RunStopReportsTheReasonAndFrames) {
  controller_.begin();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();
  notch_.setClosedEvent();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  motion_.finishMove();
  controller_.tick();
  button_.setEvent(ButtonEvent::SHORT_PRESS);
  controller_.tick();

  camera_.setDone();
  controller_.tick();

  ASSERT_EQ(events_.count(), 5);
  EXPECT_EQ(events_.at(4).type, EventType::RUN_STOPPED);
  EXPECT_EQ(events_.at(4).code, static_cast<uint8_t>(StopReason::REQUEST));
  EXPECT_EQ(events_.at(4).value, 1);
}

TEST_F(ControllerTest, LongPressInIdleEntersSeek) {
  controller_.begin();
  button_.setEvent(ButtonEvent::LONG_PRESS);

  controller_.tick();

  EXPECT_EQ(controller_.state(), State::SEEK);
}

}  // namespace
}  // namespace scanner
