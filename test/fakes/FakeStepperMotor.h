#pragma once

#include "scanner_core/IStepperMotor.h"

namespace scanner {

// Records what the motion controller asked for; the test reads the fields.
// Movement advances only via finishMove(), so tests control time.
class FakeStepperMotor : public IStepperMotor {
 public:
  void enable() override { isEnabled_ = true; }
  void disable() override { isEnabled_ = false; }
  bool isEnabled() const override { return isEnabled_; }
  void setMaxSpeed(uint16_t stepsPerSecond) override {
    maxSpeed_ = stepsPerSecond;
  }
  void setAcceleration(uint16_t stepsPerSecond2) override {
    acceleration_ = stepsPerSecond2;
  }
  void moveTo(int32_t absolutePosition) override {
    if (!isEnabled_) {
      return;
    }
    target_ = absolutePosition;
    speedOfLastMove_ = maxSpeed_;
    accelerationOfLastMove_ = acceleration_;
    isDecelerating_ = false;
    isRunning_ = true;
  }
  void moveBy(int32_t steps) override {
    if (!isEnabled_) {
      return;
    }
    target_ += steps;
    speedOfLastMove_ = maxSpeed_;
    accelerationOfLastMove_ = acceleration_;
    isDecelerating_ = false;
    isRunning_ = true;
  }
  void tick() override { tickCalls_ += 1; }
  void stop() override { isDecelerating_ = true; }  // pulses continue until rest
  void halt() override {
    isRunning_ = false;
    isDecelerating_ = false;
    target_ = position_;  // the remaining move is abandoned
  }
  int32_t position() const override { return position_; }
  bool isRunning() const override { return isRunning_; }

  // Test control: complete the commanded move instantly.
  void finishMove() {
    position_ = target_;
    isRunning_ = false;
    isDecelerating_ = false;
  }

  bool isEnabled_ = false;
  bool isRunning_ = false;
  bool isDecelerating_ = false;
  int tickCalls_ = 0;
  uint16_t maxSpeed_ = 0;
  uint16_t acceleration_ = 0;  // 0 = instant, the fake's default
  uint16_t speedOfLastMove_ = 0;
  uint16_t accelerationOfLastMove_ = 0;
  int32_t position_ = 0;
  int32_t target_ = 0;
};

}  // namespace scanner
