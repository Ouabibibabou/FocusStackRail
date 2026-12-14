#pragma once
#include <stdint.h>

namespace rail { namespace config {
constexpr uint16_t fullStepsPerRev = 200, microsteps = 8;
constexpr uint32_t leadUm = 2000;  // Travel per revolution, not thread pitch.
constexpr uint16_t frames = 21, spacingUm = 100;
constexpr uint32_t settleMs = 800, pulsePeriodUs = 2000, debounceMs = 30;
constexpr uint8_t pulseHighUs = 4;
constexpr bool forwardHigh = true;

// index is zero-based; round the absolute target, never the interval.
constexpr uint64_t target(uint16_t index) {
  return (uint64_t(index) * spacingUm * fullStepsPerRev * microsteps + leadUm / 2) / leadUm;
}
static_assert(leadUm && frames && fullStepsPerRev, "Invalid mechanical configuration");
static_assert(microsteps == 1 || microsteps == 2 || microsteps == 4 ||
              microsteps == 8 || microsteps == 16, "Unsupported A4988 subdivision");
static_assert(uint64_t(spacingUm) * fullStepsPerRev * microsteps >= leadUm, "Spacing below one microstep");
static_assert(target(frames - 1) <= UINT32_MAX, "Stack exceeds step counter capacity");
static_assert(pulsePeriodUs >= 100 && pulseHighUs >= 2 && pulseHighUs + 2 < pulsePeriodUs,
              "Invalid step timing");
} }  // namespace rail::config
