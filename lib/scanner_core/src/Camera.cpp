#include "scanner_core/Camera.h"

namespace scanner {

Camera::Camera(IOutput& focus, IOutput& shutter, const CameraConfig& config)
    : focus_(focus), shutter_(shutter), config_(config) {}

void Camera::start(uint32_t) { phase_ = CameraPhase::SETTLE; }

}  // namespace scanner
