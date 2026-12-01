#include "scanner_core/Camera.h"

namespace scanner {

Camera::Camera(IOutput& focus, IOutput& shutter, const CameraConfig& config)
    : focus_(focus), shutter_(shutter), config_(config) {}

void Camera::start(uint32_t now) {
  phase_ = CameraPhase::SETTLE;
  deadlineMs_ = now + config_.settleMs;
}

void Camera::tick(uint32_t now) {
  if (phase_ == CameraPhase::SETTLE && now >= deadlineMs_) {
    focus_.write(true);
    phase_ = CameraPhase::FOCUS;
    deadlineMs_ = now + config_.focusMs;
  } else if (phase_ == CameraPhase::FOCUS && now >= deadlineMs_) {
    shutter_.write(true);
    phase_ = CameraPhase::SHUTTER;
    deadlineMs_ = now + config_.shutterMs;
  } else if (phase_ == CameraPhase::SHUTTER && now >= deadlineMs_) {
    focus_.write(false);
    shutter_.write(false);
    phase_ = CameraPhase::POST;
    deadlineMs_ = now + config_.postShotMs;
  } else if (phase_ == CameraPhase::POST && now >= deadlineMs_) {
    phase_ = CameraPhase::DONE;
    isDonePending_ = true;
  }
}

bool Camera::consumeDone() {
  const bool isDone = isDonePending_;
  isDonePending_ = false;
  return isDone;
}

}  // namespace scanner
