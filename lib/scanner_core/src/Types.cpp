#include "scanner_core/Types.h"

namespace scanner {

const char* toString(State state) {
  switch (state) {
    case State::BOOT:
      return "BOOT";
    case State::IDLE:
      return "IDLE";
    case State::SEEK:
      return "SEEK";
    case State::STOPPING:
      return "STOPPING";
    case State::OFFSET:
      return "OFFSET";
    case State::CAMERA:
      return "CAMERA";
    case State::JOG:
      return "JOG";
    case State::FAULT:
      return "FAULT";
  }
  return "";
}

const char* toString(Mode mode) {
  switch (mode) {
    case Mode::NONE:
      return "NONE";
    case Mode::RUN:
      return "RUN";
    case Mode::SINGLE:
      return "SINGLE";
    case Mode::SHOOT:
      return "SHOOT";
  }
  return "";
}

const char* toString(StopReason reason) {
  switch (reason) {
    case StopReason::NONE:
      return "none";
    case StopReason::REQUEST:
      return "request";
    case StopReason::ABORT:
      return "abort";
    case StopReason::NOTCH_TIMEOUT:
      return "notch_timeout";
    case StopReason::MOTION_TIMEOUT:
      return "motion_timeout";
    case StopReason::ERROR:
      return "error";
  }
  return "";
}

const char* toString(ErrorCode error) {
  switch (error) {
    case ErrorCode::NONE:
      return "NONE";
    case ErrorCode::BAD_COMMAND:
      return "BAD_COMMAND";
    case ErrorCode::UNKNOWN_KEY:
      return "UNKNOWN_KEY";
    case ErrorCode::READ_ONLY:
      return "READ_ONLY";
    case ErrorCode::VALUE_OUT_OF_RANGE:
      return "VALUE_OUT_OF_RANGE";
    case ErrorCode::BUSY:
      return "BUSY";
    case ErrorCode::NOTCH_TIMEOUT:
      return "NOTCH_TIMEOUT";
    case ErrorCode::MOTION_TIMEOUT:
      return "MOTION_TIMEOUT";
    case ErrorCode::DRIVER_FAULT:
      return "DRIVER_FAULT";
    case ErrorCode::DRIVER_UART:
      return "DRIVER_UART";
    case ErrorCode::EEPROM_INVALID:
      return "EEPROM_INVALID";
    case ErrorCode::CONFIG_INVALID:
      return "CONFIG_INVALID";
    case ErrorCode::INTERNAL_ERROR:
      return "INTERNAL";
  }
  return "";
}

const char* toString(CameraPhase phase) {
  switch (phase) {
    case CameraPhase::IDLE:
      return "IDLE";
    case CameraPhase::SETTLE:
      return "SETTLE";
    case CameraPhase::FOCUS:
      return "FOCUS";
    case CameraPhase::SHUTTER:
      return "SHUTTER";
    case CameraPhase::POST:
      return "POST";
    case CameraPhase::DONE:
      return "DONE";
  }
  return "";
}

const char* toString(EventType type) {
  switch (type) {
    case EventType::READY:
      return "READY";
    case EventType::RUN_STARTED:
      return "RUN_STARTED";
    case EventType::RUN_STOPPED:
      return "RUN_STOPPED";
    case EventType::FRAME_STARTED:
      return "FRAME_STARTED";
    case EventType::FRAME_DONE:
      return "FRAME_DONE";
    case EventType::NOTCH:
      return "NOTCH";
    case EventType::JOG_DONE:
      return "JOG_DONE";
    case EventType::JOG_STOPPED:
      return "JOG_STOPPED";
    case EventType::STEP_DONE:
      return "STEP_DONE";
    case EventType::STEP_FAILED:
      return "STEP_FAILED";
    case EventType::STEP_STOPPED:
      return "STEP_STOPPED";
    case EventType::SHOT_DONE:
      return "SHOT_DONE";
    case EventType::SHOT_STOPPED:
      return "SHOT_STOPPED";
    case EventType::FAULT:
      return "FAULT";
    case EventType::CONFIG_SAVED:
      return "CONFIG_SAVED";
    case EventType::CONFIG_RESET:
      return "CONFIG_RESET";
    case EventType::MOTOR_STATE:
      return "MOTOR_STATE";
  }
  return "";
}

}  // namespace scanner
