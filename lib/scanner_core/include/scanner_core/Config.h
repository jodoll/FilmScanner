#pragma once

#include "scanner_core/ButtonConfig.h"
#include "scanner_core/CameraConfig.h"
#include "scanner_core/DriverConfig.h"
#include "scanner_core/LogConfig.h"
#include "scanner_core/MotionConfig.h"
#include "scanner_core/NotchConfig.h"
#include "scanner_core/RunConfig.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// The aggregate owned by ConfigManager. Each slice is defined next to the class
// that consumes it.
struct Config {
  NotchConfig  notch;
  ButtonConfig button;
  CameraConfig camera;
  MotionConfig motion;
  RunConfig    run;
  DriverConfig driver;
  LogConfig    log;
};

// Factory defaults from docs/06-configuration.md §7.
Config defaultConfig();

// Returns VALUE_OUT_OF_RANGE when a value is outside its documented range or a
// cross-field rule fails, otherwise NONE.
ErrorCode validateConfig(const Config& config);

}  // namespace scanner
