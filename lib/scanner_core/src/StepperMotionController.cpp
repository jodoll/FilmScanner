#include "scanner_core/StepperMotionController.h"

namespace scanner {

StepperMotionController::StepperMotionController(IStepperMotor& motor,
                                                 const MotionConfig& config)
    : motor_(motor), config_(config) {}

void StepperMotionController::startSeek() {
  motor_.enable();
  motor_.setMaxSpeed(config_.seekSpeed);
  motor_.setAcceleration(config_.acceleration);
  motor_.moveBy(config_.maxSeekSteps);
}

void StepperMotionController::applyOffset() {}

void StepperMotionController::startJog(int32_t amount) {
  override_ = false;
  motor_.enable();
  motor_.setMaxSpeed(config_.jogSpeed);
  motor_.setAcceleration(config_.acceleration);
  motor_.moveBy(amount);
}

void StepperMotionController::stop() { motor_.stop(); }

void StepperMotionController::halt() {
  override_ = false;
  motor_.halt();
}

void StepperMotionController::idle() {
  if (override_) {
    return;
  }
  motor_.disable();
}

void StepperMotionController::enable() {
  override_ = true;
  motor_.enable();
}

void StepperMotionController::disable() {
  override_ = false;
  motor_.disable();
}

void StepperMotionController::applyConfig(const MotionConfig& config) {
  config_ = config;
}

void StepperMotionController::poll() {}

bool StepperMotionController::isMoving() const { return motor_.isRunning(); }

bool StepperMotionController::isEnabled() const { return motor_.isEnabled(); }

int32_t StepperMotionController::position() const { return motor_.position(); }

}  // namespace scanner
