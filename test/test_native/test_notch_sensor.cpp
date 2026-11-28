#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeInput.h"
#include "scanner_core/NotchConfig.h"
#include "scanner_core/NotchSensor.h"

namespace scanner {
namespace {

constexpr NotchConfig kConfig{10};

class NotchSensorTest : public ::testing::Test {
 protected:
  FakeInput input_;
  FakeClock clock_;
  NotchSensor notch_{input_, kConfig, clock_};
};

TEST_F(NotchSensorTest, BeginWithOpenInputEmitsNoEvents) {
  notch_.begin();

  EXPECT_FALSE(notch_.consumeClosedEvent());
  EXPECT_FALSE(notch_.consumeOpenEvent());
}

TEST_F(NotchSensorTest, ClosedTransitionAfterDebounceEmitsClosedEvent) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_TRUE(notch_.consumeClosedEvent());
}

TEST_F(NotchSensorTest, StayingClosedDoesNotRearmTheClosedEvent) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeClosedEvent();

  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_FALSE(notch_.consumeClosedEvent());
}

TEST_F(NotchSensorTest, BounceShorterThanTheDebounceWindowEmitsNothing) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs - 1);
  notch_.update();

  input_.setActive(false);
  clock_.advance(1);
  notch_.update();

  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_FALSE(notch_.consumeClosedEvent());
  EXPECT_FALSE(notch_.consumeOpenEvent());
}

TEST_F(NotchSensorTest, OpenTransitionAfterDebounceEmitsOpenEvent) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeClosedEvent();

  input_.setActive(false);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_TRUE(notch_.consumeOpenEvent());
}

TEST_F(NotchSensorTest, StayingOpenDoesNotRearmTheOpenEvent) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeClosedEvent();

  input_.setActive(false);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeOpenEvent();

  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_FALSE(notch_.consumeOpenEvent());
}

TEST_F(NotchSensorTest, ClosedEventFiresAgainAfterTheNotchOpens) {
  notch_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeClosedEvent();

  input_.setActive(false);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  notch_.consumeOpenEvent();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_TRUE(notch_.consumeClosedEvent());
}

TEST_F(NotchSensorTest, NotchClosedAtBootEmitsNoClosedEvent) {
  input_.setActive(true);
  notch_.begin();

  clock_.advance(kConfig.debounceMs);
  notch_.update();
  clock_.advance(kConfig.debounceMs);
  notch_.update();

  EXPECT_FALSE(notch_.consumeClosedEvent());
}

TEST_F(NotchSensorTest, OpenShortlyAfterBootIsDebouncedFromTheChange) {
  input_.setActive(true);
  notch_.begin();

  input_.setActive(false);
  clock_.advance(3);
  notch_.update();

  clock_.advance(kConfig.debounceMs - 3);
  notch_.update();

  EXPECT_FALSE(notch_.consumeOpenEvent());
}

TEST_F(NotchSensorTest, ApplyConfigRestartsTheDebounceWindow) {
  notch_.begin();

  input_.setActive(true);
  notch_.update();

  clock_.advance(5);
  notch_.applyConfig(kConfig);

  clock_.advance(5);
  notch_.update();
  notch_.consumeClosedEvent();

  clock_.advance(5);
  notch_.update();

  EXPECT_TRUE(notch_.consumeClosedEvent());
}

}  // namespace
}  // namespace scanner
