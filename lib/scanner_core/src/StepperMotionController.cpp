#include "scanner_core/StepperMotionController.h"

namespace scanner {

namespace {
constexpr int32_t kUnlimitedSeekSteps = 1000000;
}  // namespace

StepperMotionController::StepperMotionController(IStepperMotor& motor,
                                                 const MotionConfig& config)
    : motor_(motor), config_(config) {}

void StepperMotionController::startSeek() {
  override_ = false;
  motor_.enable();
  motor_.setMaxSpeed(config_.seekSpeed);
  motor_.setAcceleration(config_.acceleration);
  const int32_t budget = config_.maxSeekSteps == 0
                             ? kUnlimitedSeekSteps
                             : static_cast<int32_t>(config_.maxSeekSteps);
  motor_.moveBy(budget);
}

void StepperMotionController::applyOffset() {
  motor_.enable();
  if (config_.offsetSteps == 0) {
    return;
  }
  motor_.moveBy(config_.offsetSteps);
}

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

void StepperMotionController::tick() {
  if (!motor_.isEnabled()) {
    return;
  }
  motor_.tick();
}

bool StepperMotionController::isMoving() const { return motor_.isRunning(); }

bool StepperMotionController::isEnabled() const { return motor_.isEnabled(); }

int32_t StepperMotionController::position() const { return motor_.position(); }

}  // namespace scanner
