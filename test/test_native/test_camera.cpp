#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeOutput.h"
#include "scanner_core/Camera.h"
#include "scanner_core/CameraConfig.h"

namespace scanner {
namespace {

constexpr CameraConfig kConfig{100, 50, 40, 200};

class CameraTest : public ::testing::Test {
 protected:
  // Moves the simulated clock to an absolute instant.
  void advanceClockTo(uint32_t now) { clock_.advance(now - clock_.nowMs()); }

  FakeOutput focus_;
  FakeOutput shutter_;
  FakeClock clock_;
  Camera camera_{focus_, shutter_, kConfig, clock_};
};

TEST_F(CameraTest, StartEntersSettleWithoutActivatingAnOutput) {
  camera_.start();

  EXPECT_EQ(camera_.phase(), CameraPhase::SETTLE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
}

TEST_F(CameraTest, SettleDeadlineStartsFocus) {
  camera_.start();

  advanceClockTo(kConfig.settleMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
  EXPECT_TRUE(focus_.isActive());
}

TEST_F(CameraTest, FocusDeadlineStartsShutterWhileFocusStaysHigh) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
  EXPECT_TRUE(shutter_.isActive());
  EXPECT_TRUE(focus_.isActive());
}

TEST_F(CameraTest, ShutterDeadlineReleasesBothOutputsAndEntersPost) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
}

TEST_F(CameraTest, PostShotDeadlineCompletesTheSequenceAndReportsItOnce) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
                 kConfig.postShotMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_TRUE(camera_.consumeDone());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, LateTickDoesNotShortenTheFocusWindow) {
  camera_.start();
  advanceClockTo(kConfig.settleMs + 5);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
}

TEST_F(CameraTest, LateTickDoesNotShortenTheShutterPulse) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + 5);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs + 5 + kConfig.shutterMs - 1);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
}

TEST_F(CameraTest, PostShotDelayIsMeasuredFromTheShutterEnd) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs + 5);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs + 5 +
                 kConfig.postShotMs - 1);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
}

TEST_F(CameraTest, ReachesTheSettleDeadlineAcrossTheMillisRollover) {
  advanceClockTo(0xFFFFFF00u);
  camera_.start();

  advanceClockTo(0x10);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
}

TEST_F(CameraTest, AbortDuringFocusReleasesTheOutputsWithoutFiring) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortDuringSettleLeavesNoPhotoToConsume) {
  camera_.start();

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortedShutterEndsInDoneInsteadOfPost) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();

  camera_.abort();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
}

TEST_F(CameraTest, AbortedShutterHoldsThePulseAndReportsNoPhoto) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  const uint32_t pulseEnd =
      kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs;

  camera_.abort();
  advanceClockTo(pulseEnd - 1);
  camera_.tick();
  const bool isShutterActiveBeforeTheDeadline = shutter_.isActive();
  advanceClockTo(pulseEnd);
  camera_.tick();

  EXPECT_TRUE(isShutterActiveBeforeTheDeadline);
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortDuringPostEndsTheSequenceImmediately) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
}

TEST_F(CameraTest, AbortAfterCompletionKeepsThePendingPhoto) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
                 kConfig.postShotMs);
  camera_.tick();

  camera_.abort();

  EXPECT_TRUE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortWhileIdleLeavesTheCameraIdle) {
  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::IDLE);
}

TEST_F(CameraTest, StartingANewSequenceClearsAnUnconsumedDone) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
                 kConfig.postShotMs);
  camera_.tick();

  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
                 kConfig.postShotMs);
  camera_.start();

  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, StartingANewSequenceForgetsAnAbortedPulse) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  camera_.abort();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  const uint32_t nextStart =
      kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs;
  advanceClockTo(nextStart);
  camera_.start();
  advanceClockTo(nextStart + kConfig.settleMs);
  camera_.tick();
  advanceClockTo(nextStart + kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(nextStart + kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
}

TEST_F(CameraTest, ApplyConfigWhileFocusedChangesTheShutterPulse) {
  camera_.start();
  advanceClockTo(kConfig.settleMs);
  camera_.tick();

  constexpr CameraConfig kLongerShutter{100, 50, 200, 200};
  camera_.applyConfig(kLongerShutter);

  advanceClockTo(kConfig.settleMs + kConfig.focusMs);
  camera_.tick();
  advanceClockTo(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick();

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
}

}  // namespace
}  // namespace scanner
