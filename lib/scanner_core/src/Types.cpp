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

}  // namespace scanner
