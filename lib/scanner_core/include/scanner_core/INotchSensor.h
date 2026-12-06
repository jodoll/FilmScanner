#pragma once

namespace scanner {

// Debounced notch edge events. Debounce and polarity stay in the
// implementation; consumers only see that the notch closed or opened.
class INotchSensor {
 public:
  virtual ~INotchSensor() = default;

  virtual void tick() = 0;
  virtual bool consumeClosedEvent() = 0;
  virtual bool consumeOpenEvent() = 0;
};

}  // namespace scanner
