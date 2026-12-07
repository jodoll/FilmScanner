#pragma once

namespace scanner {

// Reports whether the motion hardware is in a fault state. A source without
// readback always reports no fault.
class IFaultSource {
 public:
  virtual ~IFaultSource() = default;
  virtual bool hasFault() const = 0;
};

}  // namespace scanner
