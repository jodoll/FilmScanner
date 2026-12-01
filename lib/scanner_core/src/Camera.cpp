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
  if (!hasReached(now, deadlineMs_)) {
    return;
  }
  switch (phase_) {
    case CameraPhase::SETTLE:
      beginFocus(now);
      break;
    case CameraPhase::FOCUS:
      beginShutterPulse(now);
      break;
    case CameraPhase::SHUTTER:
      endShutterPulse(now);
      break;
    case CameraPhase::POST:
      completeSequence();
      break;
    case CameraPhase::IDLE:
    case CameraPhase::DONE:
      break;
  }
}

void Camera::beginFocus(uint32_t now) {
  focus_.write(true);
  phase_ = CameraPhase::FOCUS;
  deadlineMs_ = now + config_.focusMs;
}

void Camera::beginShutterPulse(uint32_t now) {
  shutter_.write(true);
  phase_ = CameraPhase::SHUTTER;
  deadlineMs_ = now + config_.shutterMs;
}

void Camera::endShutterPulse(uint32_t now) {
  focus_.write(false);
  shutter_.write(false);
  if (isPulseAborted_) {
    phase_ = CameraPhase::DONE;
    return;
  }
  phase_ = CameraPhase::POST;
  deadlineMs_ = now + config_.postShotMs;
}

void Camera::completeSequence() {
  phase_ = CameraPhase::DONE;
  isDonePending_ = true;
}

void Camera::abort() {
  if (phase_ == CameraPhase::IDLE || phase_ == CameraPhase::DONE) {
    return;
  }
  if (phase_ == CameraPhase::SHUTTER) {
    isPulseAborted_ = true;  // the pulse still ends at its own deadline
    return;
  }
  focus_.write(false);
  shutter_.write(false);
  phase_ = CameraPhase::DONE;
}

void Camera::applyConfig(const CameraConfig& config) { config_ = config; }

bool Camera::consumeDone() {
  const bool isDone = isDonePending_;
  isDonePending_ = false;
  return isDone;
}

}  // namespace scanner
