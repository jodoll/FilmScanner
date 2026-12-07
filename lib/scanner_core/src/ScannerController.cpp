#include "scanner_core/ScannerController.h"

namespace scanner {

namespace {

bool isMotionActivity(State state) {
  return state == State::SEEK || state == State::STOPPING ||
         state == State::OFFSET || state == State::JOG;
}

// docs/03-architecture.md §8: deadline comparisons must survive the wrap.
bool hasReached(uint32_t now, uint32_t deadline) {
  return static_cast<int32_t>(now - deadline) >= 0;
}

bool hasAnnouncement(uint16_t announcements, Announcement fact) {
  return (announcements & static_cast<uint16_t>(fact)) != 0;
}

}  // namespace

ScannerController::ScannerController(IMotionController& motion,
                                     INotchSensor& notch, IButton& button,
                                     ICamera& camera, IClock& clock,
                                     IEventSink& events, IStatusSink& status,
                                     const RunConfig& config)
    : motion_(motion),
      notch_(notch),
      button_(button),
      camera_(camera),
      clock_(clock),
      events_(events),
      status_(status),
      config_(config) {}

void ScannerController::begin() {
  applyResult(machine_.bootCompleted());
  statusDeadlineMs_ = clock_.nowMs() + config_.statusPeriodMs;
}

void ScannerController::tick() {
  const uint32_t now = clock_.nowMs();
  handleButtonEvent(button_.consumeEvent());
  if (notch_.consumeClosedEvent()) {
    applyResult(machine_.notchDetected());
  }
  if (isMotionActivity(machine_.state()) && !motion_.isMoving()) {
    applyResult(machine_.motionCompleted());
  }
  if (camera_.consumeDone()) {
    applyResult(machine_.pictureTaken());
  }
  if (machine_.state() == State::SEEK &&
      hasReached(now, seekDeadlineMs_)) {
    applyResult(machine_.notchTimedOut());
  }
  if (config_.statusPeriodMs > 0 &&
      hasReached(now, statusDeadlineMs_)) {
    status_.write(snapshot());
    statusDeadlineMs_ = now + config_.statusPeriodMs;
  }
}

void ScannerController::applyConfig(const RunConfig& config) { config_ = config; }

void ScannerController::handleButtonEvent(ButtonEvent event) {
  switch (event) {
    case ButtonEvent::SHORT_PRESS:
      applyResult(machine_.buttonPressedShort());
      break;
    case ButtonEvent::LONG_PRESS:
      applyResult(machine_.buttonPressedLong());
      break;
    case ButtonEvent::NONE:
      break;
  }
}

void ScannerController::applyResult(const Result& result) {
  if (result.previous == result.state) {
    return;
  }
  runExitActions(result.previous, result.state, result.reason);
  runEntryActions(result.state);
  updateCounters(result.announcements);
  emitAnnouncements(result);
}

void ScannerController::updateCounters(uint16_t announcements) {
  if (hasAnnouncement(announcements, Announcement::RUN_STARTED)) {
    runFrames_ = 0;
  }
  if (hasAnnouncement(announcements, Announcement::FRAME_DONE)) {
    ++frames_;
    ++runFrames_;
  }
}

void ScannerController::emitAnnouncements(const Result& result) {
  const uint16_t announcements = result.announcements;
  if (hasAnnouncement(announcements, Announcement::NOTCH)) {
    events_.emit(Event{EventType::NOTCH, 0, motion_.position(), 0});
  }
  if (hasAnnouncement(announcements, Announcement::RUN_STARTED)) {
    events_.emit(Event{EventType::RUN_STARTED, 0, 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::FRAME_STARTED)) {
    events_.emit(Event{EventType::FRAME_STARTED, 0,
                       static_cast<int32_t>(runFrames_ + 1), 0});
  }
  if (hasAnnouncement(announcements, Announcement::FRAME_DONE)) {
    events_.emit(Event{EventType::FRAME_DONE, 0,
                       static_cast<int32_t>(runFrames_), motion_.position()});
  }
  if (hasAnnouncement(announcements, Announcement::STEP_DONE)) {
    events_.emit(Event{EventType::STEP_DONE, 0, motion_.position(), 0});
  }
  if (hasAnnouncement(announcements, Announcement::STEP_STOPPED)) {
    events_.emit(Event{EventType::STEP_STOPPED,
                       static_cast<uint8_t>(result.reason), 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::STEP_FAILED)) {
    events_.emit(Event{EventType::STEP_FAILED,
                       static_cast<uint8_t>(machine_.lastError()), 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::JOG_DONE)) {
    events_.emit(Event{EventType::JOG_DONE, 0, pendingJogAmount_,
                       motion_.position()});
  }
  if (hasAnnouncement(announcements, Announcement::JOG_STOPPED)) {
    events_.emit(Event{EventType::JOG_STOPPED,
                       static_cast<uint8_t>(result.reason), 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::SHOT_DONE)) {
    events_.emit(Event{EventType::SHOT_DONE, 0, 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::SHOT_STOPPED)) {
    events_.emit(Event{EventType::SHOT_STOPPED,
                       static_cast<uint8_t>(result.reason), 0, 0});
  }
  if (hasAnnouncement(announcements, Announcement::RUN_STOPPED)) {
    events_.emit(Event{EventType::RUN_STOPPED,
                       static_cast<uint8_t>(result.reason),
                       static_cast<int32_t>(runFrames_), 0});
  }
}

void ScannerController::runExitActions(State previous, State next,
                                       StopReason reason) {
  if (previous == State::SEEK && next == State::STOPPING) {
    motion_.stop();
  } else if (reason != StopReason::NONE && isMotionActivity(previous)) {
    motion_.halt();
  }
  if (reason != StopReason::NONE && previous == State::CAMERA) {
    camera_.abort();
  }
}

void ScannerController::runEntryActions(State state) {
  switch (state) {
    case State::SEEK:
      seekDeadlineMs_ = clock_.nowMs() + config_.notchTimeoutMs;
      motion_.startSeek();
      break;
    case State::OFFSET:
      motion_.applyOffset();
      break;
    case State::CAMERA:
      camera_.start();
      break;
    case State::JOG:
      motion_.startJog(pendingJogAmount_);
      break;
    case State::IDLE:
    case State::FAULT:
      motion_.idle();
      break;
    case State::BOOT:
    case State::STOPPING:
      break;
  }
}

ErrorCode ScannerController::startContinuousRun() {
  const Result result = machine_.startContinuousRun();
  if (result.error != ErrorCode::NONE) {
    return result.error;
  }
  applyResult(result);
  return ErrorCode::NONE;
}

ErrorCode ScannerController::scanOneFrame() {
  const Result result = machine_.scanOneFrame();
  if (result.error != ErrorCode::NONE) {
    return result.error;
  }
  runFrames_ = 0;
  applyResult(result);
  return ErrorCode::NONE;
}

ErrorCode ScannerController::shootCurrentFrame() {
  const Result result = machine_.shootCurrentFrame();
  if (result.error != ErrorCode::NONE) {
    return result.error;
  }
  applyResult(result);
  return ErrorCode::NONE;
}

ErrorCode ScannerController::jog(int32_t amount) {
  if (amount == 0) {
    return ErrorCode::VALUE_OUT_OF_RANGE;
  }
  const Result result = machine_.jog();
  if (result.error != ErrorCode::NONE) {
    return result.error;
  }
  pendingJogAmount_ = amount;
  applyResult(result);
  return ErrorCode::NONE;
}

ErrorCode ScannerController::stop() {
  const Result result = machine_.stop();
  if (result.error != ErrorCode::NONE) {
    return result.error;
  }
  applyResult(result);
  return ErrorCode::NONE;
}

ErrorCode ScannerController::abort() {
  const Result result = machine_.abort();
  if (result.previous == result.state) {
    motion_.halt();
    motion_.idle();
  } else {
    applyResult(result);
  }
  return result.error;
}

ErrorCode ScannerController::enable() {
  if (machine_.state() != State::IDLE) {
    return ErrorCode::BUSY;
  }
  motion_.enable();
  events_.emit(Event{EventType::MOTOR_STATE, 1, 0, 0});
  return ErrorCode::NONE;
}

ErrorCode ScannerController::disable() {
  if (machine_.state() != State::IDLE) {
    return ErrorCode::BUSY;
  }
  motion_.disable();
  events_.emit(Event{EventType::MOTOR_STATE, 0, 0, 0});
  return ErrorCode::NONE;
}

StatusSnapshot ScannerController::snapshot() const {
  StatusSnapshot status{};
  status.state = machine_.state();
  status.mode = machine_.mode();
  status.stopRequested = machine_.stopRequested();
  status.motorEnabled = motion_.isEnabled();
  status.camera = camera_.phase();
  status.pos = motion_.position();
  status.frames = frames_;
  status.runFrames = runFrames_;
  status.lastError = machine_.lastError();
  status.uptimeMs = clock_.nowMs();
  return status;
}

State ScannerController::state() const { return machine_.state(); }

Mode ScannerController::mode() const { return machine_.mode(); }

}  // namespace scanner
