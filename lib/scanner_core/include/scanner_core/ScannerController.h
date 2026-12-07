#pragma once

#include <stdint.h>

#include "scanner_core/IButton.h"
#include "scanner_core/ICamera.h"
#include "scanner_core/IClock.h"
#include "scanner_core/IEventSink.h"
#include "scanner_core/IMotionController.h"
#include "scanner_core/INotchSensor.h"
#include "scanner_core/IStatusSink.h"
#include "scanner_core/RunConfig.h"
#include "scanner_core/StateMachine.h"

namespace scanner {

// Orchestrator: drives the state machine and runs its entry and exit actions.
// See docs/03-architecture.md §6.3 and §7.6.
class ScannerController {
 public:
  ScannerController(IMotionController& motion, INotchSensor& notch,
                    IButton& button, ICamera& camera, IClock& clock,
                    IEventSink& events, IStatusSink& status,
                    const RunConfig& config);

  void begin();
  void tick();
  void applyConfig(const RunConfig& config);

  ErrorCode startContinuousRun();
  ErrorCode scanOneFrame();
  ErrorCode shootCurrentFrame();
  ErrorCode jog(int32_t amount);
  ErrorCode stop();
  ErrorCode abort();
  ErrorCode enable();
  ErrorCode disable();

  State state() const;
  Mode mode() const;
  StatusSnapshot snapshot() const;

 private:
  void handleButtonEvent(ButtonEvent event);
  void applyResult(const Result& result);
  void runExitActions(State previous, State next, StopReason reason);
  void runEntryActions(State state);
  void applyAnnouncements(const Result& result);
  void emitStopReason(EventType type, StopReason reason);

  IMotionController& motion_;
  INotchSensor& notch_;
  IButton& button_;
  ICamera& camera_;
  IClock& clock_;
  IEventSink& events_;
  IStatusSink& status_;
  RunConfig config_;
  StateMachine machine_;
  uint32_t seekDeadlineMs_ = 0;
  uint32_t statusDeadlineMs_ = 0;
  uint32_t frames_ = 0;
  uint32_t runFrames_ = 0;
  int32_t pendingJogAmount_ = 0;
};

}  // namespace scanner
