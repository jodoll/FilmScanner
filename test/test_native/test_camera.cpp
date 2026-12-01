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

TEST_F(CameraTest, SettleDeadlineStartsFocus) {
  camera_.start(0);

  camera_.tick(kConfig.settleMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
  EXPECT_TRUE(focus_.isActive());
}

TEST_F(CameraTest, FocusDeadlineStartsShutterWhileFocusStaysHigh) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);

  camera_.tick(kConfig.settleMs + kConfig.focusMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
  EXPECT_TRUE(shutter_.isActive());
  EXPECT_TRUE(focus_.isActive());
}

TEST_F(CameraTest, ShutterDeadlineReleasesBothOutputsAndEntersPost) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);

  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
}

TEST_F(CameraTest, PostShotDeadlineCompletesTheSequenceAndReportsItOnce) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
               kConfig.postShotMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_TRUE(camera_.consumeDone());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, LateTickDoesNotShortenTheFocusWindow) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs + 5);

  camera_.tick(kConfig.settleMs + kConfig.focusMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
}

TEST_F(CameraTest, LateTickDoesNotShortenTheShutterPulse) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + 5);

  camera_.tick(kConfig.settleMs + kConfig.focusMs + 5 + kConfig.shutterMs - 1);

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
}

TEST_F(CameraTest, PostShotDelayIsMeasuredFromTheShutterEnd) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs + 5);

  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs + 5 +
               kConfig.postShotMs - 1);

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
}

TEST_F(CameraTest, ReachesTheSettleDeadlineAcrossTheMillisRollover) {
  camera_.start(0xFFFFFF00u);

  camera_.tick(0x10);

  EXPECT_EQ(camera_.phase(), CameraPhase::FOCUS);
}

TEST_F(CameraTest, AbortDuringFocusReleasesTheOutputsWithoutFiring) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortDuringSettleLeavesNoPhotoToConsume) {
  camera_.start(0);

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
  EXPECT_FALSE(focus_.isActive());
  EXPECT_FALSE(shutter_.isActive());
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortedShutterEndsInDoneInsteadOfPost) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);

  camera_.abort();
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
}

TEST_F(CameraTest, AbortedShutterHoldsThePulseAndReportsNoPhoto) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  const uint32_t pulseEnd =
      kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs;

  camera_.abort();
  camera_.tick(pulseEnd - 1);
  const bool isShutterActiveBeforeTheDeadline = shutter_.isActive();
  camera_.tick(pulseEnd);

  EXPECT_TRUE(isShutterActiveBeforeTheDeadline);
  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortDuringPostEndsTheSequenceImmediately) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::DONE);
}

TEST_F(CameraTest, AbortAfterCompletionKeepsThePendingPhoto) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
               kConfig.postShotMs);

  camera_.abort();

  EXPECT_TRUE(camera_.consumeDone());
}

TEST_F(CameraTest, AbortWhileIdleLeavesTheCameraIdle) {
  camera_.abort();

  EXPECT_EQ(camera_.phase(), CameraPhase::IDLE);
}

TEST_F(CameraTest, StartingANewSequenceClearsAnUnconsumedDone) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
               kConfig.postShotMs);

  camera_.start(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs +
                kConfig.postShotMs);

  EXPECT_FALSE(camera_.consumeDone());
}

TEST_F(CameraTest, StartingANewSequenceForgetsAnAbortedPulse) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.abort();
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  const uint32_t nextStart =
      kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs;
  camera_.start(nextStart);
  camera_.tick(nextStart + kConfig.settleMs);
  camera_.tick(nextStart + kConfig.settleMs + kConfig.focusMs);
  camera_.tick(nextStart + kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::POST);
}

TEST_F(CameraTest, ApplyConfigWhileFocusedChangesTheShutterPulse) {
  camera_.start(0);
  camera_.tick(kConfig.settleMs);

  constexpr CameraConfig kLongerShutter{100, 50, 200, 200};
  camera_.applyConfig(kLongerShutter);

  camera_.tick(kConfig.settleMs + kConfig.focusMs);
  camera_.tick(kConfig.settleMs + kConfig.focusMs + kConfig.shutterMs);

  EXPECT_EQ(camera_.phase(), CameraPhase::SHUTTER);
}

}  // namespace
}  // namespace scanner
