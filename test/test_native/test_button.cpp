#include <gtest/gtest.h>

#include "fakes/FakeClock.h"
#include "fakes/FakeInput.h"
#include "scanner_core/Button.h"
#include "scanner_core/ButtonConfig.h"
#include "scanner_core/Types.h"

namespace scanner {
namespace {

constexpr ButtonConfig kConfig{10, 2000};

class ButtonTest : public ::testing::Test {
 protected:
  FakeInput input_;
  FakeClock clock_;
  Button button_{input_, kConfig, clock_};
};

TEST_F(ButtonTest, PressShorterThanDebounceEmitsNothing) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs - 1);
  button_.tick();
  input_.setActive(false);
  clock_.advance(1);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

TEST_F(ButtonTest, ContactHeldAtBootIsIgnoredUntilReleased) {
  input_.setActive(true);

  button_.begin();
  button_.tick();
  input_.setActive(false);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

TEST_F(ButtonTest, NoEventWhenInputDoesNotChange) {
  button_.begin();

  button_.tick();
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

TEST_F(ButtonTest, ShortPressEmitsShortPressOnRelease) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  input_.setActive(false);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::SHORT_PRESS);
}

TEST_F(ButtonTest, PressHeldForLongPressMsEmitsLongPressWhileHeld) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  clock_.advance(kConfig.longPressMs);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::LONG_PRESS);
}

TEST_F(ButtonTest, ReleasingALongPressEmitsNothing) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.longPressMs);
  button_.tick();
  button_.consumeEvent();

  input_.setActive(false);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

TEST_F(ButtonTest, LongPressEmitsLongPressOnlyOnce) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.longPressMs);
  button_.tick();
  button_.consumeEvent();

  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

TEST_F(ButtonTest, ApplyConfigAppliesOnTheNextTick) {
  button_.begin();

  input_.setActive(true);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  // A zero long-press threshold makes the press long on the next update --
  // but only if applyConfig has taken effect.
  button_.applyConfig(ButtonConfig{kConfig.debounceMs, 0});
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::LONG_PRESS);
}

TEST_F(ButtonTest, QuickRepressAfterBootReleaseIsIgnored) {
  input_.setActive(true);

  button_.begin();
  button_.tick();

  input_.setActive(false);
  clock_.advance(5);
  button_.tick();

  input_.setActive(true);
  clock_.advance(1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  input_.setActive(false);
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();
  clock_.advance(kConfig.debounceMs + 1);
  button_.tick();

  EXPECT_EQ(button_.consumeEvent(), ButtonEvent::NONE);
}

}  // namespace
}  // namespace scanner
