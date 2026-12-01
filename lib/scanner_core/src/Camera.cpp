#include "scanner_core/Camera.h"

namespace scanner {

namespace {

// docs/03-architecture.md §8: deadline comparisons must survive the wrap.
bool hasReached(uint32_t now, uint32_t deadline) {
  return static_cast<int32_t>(now - deadline) >= 0;
}

}  // namespace

Camera::Camera(IOutput& focus, IOutput& shutter, const CameraConfig& config)
    : focus_(focus), shutter_(shutter), config_(config) {}

void Camera::start(uint32_t now) {
  phase_ = CameraPhase::SETTLE;
  deadlineMs_ = now + config_.settleMs;
  isDonePending_ = false;
  isPulseAborted_ = false;
}

void Camera::tick(uint32_t now) {
  if (phase_ == CameraPhase::SETTLE && hasReached(now, deadlineMs_)) {
    focus_.write(true);
    phase_ = CameraPhase::FOCUS;
    deadlineMs_ = now + config_.focusMs;
  } else if (phase_ == CameraPhase::FOCUS && hasReached(now, deadlineMs_)) {
    shutter_.write(true);
    phase_ = CameraPhase::SHUTTER;
    deadlineMs_ = now + config_.shutterMs;
  } else if (phase_ == CameraPhase::SHUTTER && hasReached(now, deadlineMs_)) {
    focus_.write(false);
    shutter_.write(false);
    if (isPulseAborted_) {
      phase_ = CameraPhase::DONE;
    } else {
      phase_ = CameraPhase::POST;
      deadlineMs_ = now + config_.postShotMs;
    }
  } else if (phase_ == CameraPhase::POST && hasReached(now, deadlineMs_)) {
    phase_ = CameraPhase::DONE;
    isDonePending_ = true;
  }
}

void Camera::abort() {
  if (phase_ == CameraPhase::SETTLE || phase_ == CameraPhase::FOCUS) {
    focus_.write(false);
    shutter_.write(false);
    phase_ = CameraPhase::DONE;
  } else if (phase_ == CameraPhase::SHUTTER) {
    isPulseAborted_ = true;
  } else if (phase_ == CameraPhase::POST) {
    phase_ = CameraPhase::DONE;
  }
}

bool Camera::consumeDone() {
  const bool isDone = isDonePending_;
  isDonePending_ = false;
  return isDone;
}

}  // namespace scanner
