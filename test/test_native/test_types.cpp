#include <gtest/gtest.h>

#include <utility>

#include "scanner_core/Types.h"

namespace scanner {
namespace {

// Wire names are pinned to docs/05-serial-protocol.md §4.4: every state is its
// own case, so adding one fails until it is documented.

using StateName = std::pair<State, const char*>;

class StateWireNameTest : public ::testing::TestWithParam<StateName> {};

TEST_P(StateWireNameTest, RendersTheDocumentedName) {
  EXPECT_STREQ(toString(GetParam().first), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    DocumentedStates, StateWireNameTest,
    ::testing::Values(StateName{State::BOOT, "BOOT"},
                      StateName{State::IDLE, "IDLE"},
                      StateName{State::SEEK, "SEEK"},
                      StateName{State::STOPPING, "STOPPING"},
                      StateName{State::OFFSET, "OFFSET"},
                      StateName{State::CAMERA, "CAMERA"},
                      StateName{State::JOG, "JOG"},
                      StateName{State::FAULT, "FAULT"}));

using ModeName = std::pair<Mode, const char*>;

class ModeWireNameTest : public ::testing::TestWithParam<ModeName> {};

TEST_P(ModeWireNameTest, RendersTheDocumentedName) {
  EXPECT_STREQ(toString(GetParam().first), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    DocumentedModes, ModeWireNameTest,
    ::testing::Values(ModeName{Mode::NONE, "NONE"},
                      ModeName{Mode::RUN, "RUN"},
                      ModeName{Mode::SINGLE, "SINGLE"},
                      ModeName{Mode::SHOOT, "SHOOT"}));

using StopReasonName = std::pair<StopReason, const char*>;

class StopReasonWireNameTest : public ::testing::TestWithParam<StopReasonName> {
};

TEST_P(StopReasonWireNameTest, RendersTheDocumentedName) {
  EXPECT_STREQ(toString(GetParam().first), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    DocumentedStopReasons, StopReasonWireNameTest,
    ::testing::Values(StopReasonName{StopReason::NONE, "none"},
                      StopReasonName{StopReason::REQUEST, "request"},
                      StopReasonName{StopReason::ABORT, "abort"},
                      StopReasonName{StopReason::NOTCH_TIMEOUT,
                                     "notch_timeout"},
                      StopReasonName{StopReason::MOTION_TIMEOUT,
                                     "motion_timeout"},
                      StopReasonName{StopReason::ERROR, "error"}));

using ErrorCodeName = std::pair<ErrorCode, const char*>;

class ErrorCodeWireNameTest : public ::testing::TestWithParam<ErrorCodeName> {};

TEST_P(ErrorCodeWireNameTest, RendersTheDocumentedName) {
  EXPECT_STREQ(toString(GetParam().first), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    DocumentedErrorCodes, ErrorCodeWireNameTest,
    ::testing::Values(ErrorCodeName{ErrorCode::NONE, "NONE"},
                      ErrorCodeName{ErrorCode::BAD_COMMAND, "BAD_COMMAND"},
                      ErrorCodeName{ErrorCode::UNKNOWN_KEY, "UNKNOWN_KEY"},
                      ErrorCodeName{ErrorCode::READ_ONLY, "READ_ONLY"},
                      ErrorCodeName{ErrorCode::VALUE_OUT_OF_RANGE,
                                    "VALUE_OUT_OF_RANGE"},
                      ErrorCodeName{ErrorCode::BUSY, "BUSY"},
                      ErrorCodeName{ErrorCode::NOTCH_TIMEOUT, "NOTCH_TIMEOUT"},
                      ErrorCodeName{ErrorCode::MOTION_TIMEOUT, "MOTION_TIMEOUT"},
                      ErrorCodeName{ErrorCode::DRIVER_FAULT, "DRIVER_FAULT"},
                      ErrorCodeName{ErrorCode::DRIVER_UART, "DRIVER_UART"},
                      ErrorCodeName{ErrorCode::EEPROM_INVALID, "EEPROM_INVALID"},
                      ErrorCodeName{ErrorCode::CONFIG_INVALID, "CONFIG_INVALID"},
                      ErrorCodeName{ErrorCode::INTERNAL_ERROR, "INTERNAL"}));

using CameraPhaseName = std::pair<CameraPhase, const char*>;

class CameraPhaseWireNameTest
    : public ::testing::TestWithParam<CameraPhaseName> {};

TEST_P(CameraPhaseWireNameTest, RendersTheDocumentedName) {
  EXPECT_STREQ(toString(GetParam().first), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    DocumentedCameraPhases, CameraPhaseWireNameTest,
    ::testing::Values(CameraPhaseName{CameraPhase::IDLE, "IDLE"},
                      CameraPhaseName{CameraPhase::SETTLE, "SETTLE"},
                      CameraPhaseName{CameraPhase::FOCUS, "FOCUS"},
                      CameraPhaseName{CameraPhase::SHUTTER, "SHUTTER"},
                      CameraPhaseName{CameraPhase::POST, "POST"},
                      CameraPhaseName{CameraPhase::DONE, "DONE"}));

}  // namespace
}  // namespace scanner
