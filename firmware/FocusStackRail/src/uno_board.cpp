#include <Arduino.h>
#include "uno_board.h"
#include "controller.h"
#include "../RailConfig.h"

namespace rail { namespace board {
namespace {
constexpr uint8_t stepPin = 2, dirPin = 3, enableN = 4, nextN = 5, interlock = 6;
Controller controller;

void enter(Phase phase) {
  const bool active = phase == Phase::settling || phase == Phase::ready || phase == Phase::moving;
  digitalWrite(enableN, active ? LOW : HIGH);
  digitalWrite(LED_BUILTIN, phase == Phase::ready ? HIGH : LOW);
  switch (phase) {
    case Phase::ready:
      Serial.print(F("SHOOT ")); Serial.print(controller.frame());
      Serial.print('/'); Serial.print(config::frames);
      Serial.print(F("  commanded_steps=")); Serial.println(controller.steps());
      break;
    case Phase::fault: Serial.println(F("STOP: check limits, reposition and reset.")); break;
    case Phase::done: Serial.println(F("DONE. Driver off. Reposition and reset.")); break;
    default: break;
  }
}
}  // namespace

void begin() {
  digitalWrite(enableN, HIGH); pinMode(enableN, OUTPUT);
  digitalWrite(stepPin, LOW); pinMode(stepPin, OUTPUT);
  digitalWrite(dirPin, config::forwardHigh ? HIGH : LOW); pinMode(dirPin, OUTPUT);
  pinMode(nextN, INPUT_PULLUP); pinMode(interlock, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT); digitalWrite(LED_BUILTIN, LOW);
  Serial.begin(115200);
  Serial.println(F("IDLE: set start by hand. Press NEXT to arm frame 1."));
}

void poll() {
  const Phase before = controller.phase();
  const uint32_t ms = millis();
  const bool down = digitalRead(nextN) == LOW;
  const bool open = digitalRead(interlock) == HIGH;
  if (controller.tick(ms, micros(), down, open)) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(config::pulseHighUs);
    digitalWrite(stepPin, LOW);
  }
  const Phase after = controller.phase();
  if (after != before) enter(after);
  if (after == Phase::fault) digitalWrite(LED_BUILTIN, (ms / 150) % 2);
}
} }  // namespace rail::board
