#pragma once

#include "scanner_core/IMotionController.h"
#include "scanner_core/IStepperMotor.h"
#include "scanner_core/MotionConfig.h"

namespace scanner {

// IMotionController over a STEP/DIR motor. Owns units, speeds, the enable
// policy and the maintenance override. See docs/03-architecture.md §7.5.
class StepperMotionController : public IMotionController {
 public:
  StepperMotionController(IStepperMotor& motor, const MotionConfig& config);

  void startSeek() override;
  void applyOffset() override;
  void startJog(int32_t amount) override;
  void stop() override;
  void halt() override;
  void idle() override;
  void enable() override;
  void disable() override;

  void applyConfig(const MotionConfig& config) override;
  void tick() override;

  bool isMoving() const override;
  bool isEnabled() const override;
  int32_t position() const override;

 private:
  IStepperMotor& motor_;
  MotionConfig config_;
  bool override_ = false;
};

}  // namespace scanner
