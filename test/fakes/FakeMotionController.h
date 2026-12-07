#pragma once

#include "scanner_core/IMotionController.h"

namespace scanner {

// Records the activity-level calls made by the controller and models a move:
// a start leaves the motor running until the test calls finishMove(). Reports
// position through position_.
class FakeMotionController : public IMotionController {
 public:
  void startSeek() override {
    ++seekCalls_;
    isMoving_ = true;
  }
  void applyOffset() override {
    ++offsetCalls_;
    isMoving_ = movesOnOffset_;
  }
  void startJog(int32_t amount) override {
    ++jogCalls_;
    lastJogAmount_ = amount;
    isMoving_ = true;
  }
  void stop() override {
    ++stopCalls_;
    isMoving_ = true;
  }
  void halt() override {
    ++haltCalls_;
    isMoving_ = false;
  }
  void idle() override {
    ++idleCalls_;
    isMoving_ = false;
  }
  void enable() override { ++enableCalls_; }
  void disable() override { ++disableCalls_; }
  void applyConfig(const MotionConfig& config) override {
    config_ = config;
    ++applyConfigCalls_;
  }
  void tick() override { ++tickCalls_; }
  bool isMoving() const override { return isMoving_; }
  bool isEnabled() const override { return isEnabled_; }
  int32_t position() const override { return position_; }

  void finishMove() { isMoving_ = false; }

  int seekCalls_ = 0;
  int offsetCalls_ = 0;
  int jogCalls_ = 0;
  int32_t lastJogAmount_ = 0;
  int stopCalls_ = 0;
  int haltCalls_ = 0;
  int idleCalls_ = 0;
  int enableCalls_ = 0;
  int disableCalls_ = 0;
  int applyConfigCalls_ = 0;
  int tickCalls_ = 0;
  MotionConfig config_{};
  bool isMoving_ = false;
  bool isEnabled_ = false;
  bool movesOnOffset_ = true;
  int32_t position_ = 0;
};

}  // namespace scanner
