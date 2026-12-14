#include "controller.h"
#include "../RailConfig.h"

namespace rail {
bool Controller::pressed(uint32_t ms, bool down) {
  if (rawDown_ != down) {
    rawDown_ = down;
    changedMs_ = ms;
  }
  if (ms - changedMs_ < config::debounceMs) return false;
  if (!down) { armed_ = true; return false; }
  if (!armed_) return false;
  armed_ = false;
  return true;
}

void Controller::settle(uint32_t ms) {
  phase_ = Phase::settling;
  settleStartMs_ = ms;
}

bool Controller::tick(uint32_t ms, uint32_t us, bool down, bool interlockOpen) {
  if (interlockOpen) phase_ = Phase::fault;  // Latched; always wins over motion.
  if (phase_ == Phase::fault || phase_ == Phase::done) return false;
  const bool next = pressed(ms, down);
  switch (phase_) {
    case Phase::idle:
      if (next) settle(ms);
      break;
    case Phase::settling:
      if (ms - settleStartMs_ >= config::settleMs) {
        phase_ = Phase::ready;
        armed_ = false;  // A held button must not acknowledge the next shot.
      }
      break;
    case Phase::ready:
      if (!next) break;
      if (frame_ == config::frames) {
        phase_ = Phase::done;
      } else {
        target_ = static_cast<uint32_t>(config::target(frame_));
        ++frame_;
        lastStepUs_ = us;
        phase_ = Phase::moving;
      }
      break;
    case Phase::moving:
      if (us - lastStepUs_ >= config::pulsePeriodUs) {
        lastStepUs_ = us;  // Do not emit catch-up bursts after a late poll.
        if (++steps_ == target_) settle(ms);
        return true;
      }
      break;
    default: break;
  }
  return false;
}
}  // namespace rail
