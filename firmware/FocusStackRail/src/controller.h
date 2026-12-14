#pragma once
#include <stdint.h>

namespace rail {
enum class Phase : uint8_t { idle, settling, ready, moving, done, fault };

// One call per input sample. A true result commands exactly one STEP pulse.
// The caller supplies both clocks; the controller never reads a pin or waits.
class Controller {
 public:
  bool tick(uint32_t ms, uint32_t us, bool nextDown, bool interlockOpen);
  Phase phase() const { return phase_; }
  uint16_t frame() const { return frame_; }
  uint32_t steps() const { return steps_; }

 private:
  bool pressed(uint32_t ms, bool down);
  void settle(uint32_t ms);
  Phase phase_ = Phase::idle;
  uint16_t frame_ = 1;
  uint32_t steps_ = 0, target_ = 0;
  uint32_t settleStartMs_ = 0, lastStepUs_ = 0, changedMs_ = 0;
  bool rawDown_ = true, armed_ = false;
};
}  // namespace rail
