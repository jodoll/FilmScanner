#include "scanner_core/Types.h"

namespace scanner {

const char* toString(State state) {
  if (state == State::BOOT) {
    return "BOOT";
  }
  return "";
}

}  // namespace scanner
