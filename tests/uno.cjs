'use strict';
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const { CPU, avrInstruction, AVRIOPort, AVRTimer, AVRUSART, portBConfig,
  portDConfig, timer0Config, usart0Config, PinState } = require('avr8js');

// Load only the application HEX (no bootloader) into an ATmega328P flash image.
function loadImage() {
  const hex = fs.readFileSync(path.join(__dirname, '../build/FocusStackRail.ino.hex'), 'utf8');
  const flash = Buffer.alloc(32768, 0xff);
  for (const line of hex.trim().split(/\r?\n/)) {
    const record = Buffer.from(line.slice(1), 'hex');
    assert.equal(record.reduce((a, b) => a + b, 0) & 255, 0, 'HEX checksum');
    const [length, hi, lo, type] = record;
    if (type === 1) break;
    assert.equal(type, 0, 'expected a 16-bit Uno data record');
    assert.equal(record.copy(flash, hi * 256 + lo, 4, 4 + length), length);
  }
  return Uint16Array.from({ length: flash.length / 2 }, (_, i) => flash.readUInt16LE(2 * i));
}

class Uno {
  constructor({ held = false, open = false } = {}) {
    this.cpu = new CPU(loadImage());
    this.d = new AVRIOPort(this.cpu, portDConfig);
    this.b = new AVRIOPort(this.cpu, portBConfig);
    new AVRTimer(this.cpu, timer0Config);
    const uart = new AVRUSART(this.cpu, usart0Config, 16000000);
    this.log = [];
    uart.onLineTransmit = line => this.log.push(line.trim());
    this.steps = 0;
    this.d.addListener((out, prev) => {
      if ((out & 4) && !(prev & 4)) {
        assert.equal(this.enabled, true, 'STEP while disabled');
        this.steps++;
      }
    });
    this.down(held); this.limit(open); this.run(50);
  }
  run(ms) {
    const end = this.cpu.cycles + ms * 16000;
    while (this.cpu.cycles < end) { avrInstruction(this.cpu); this.cpu.tick(); }
  }
  down(value) { this.d.setPin(5, !value); }
  limit(value) { this.d.setPin(6, value); }
  tap() { this.down(true); this.run(45); this.down(false); this.run(45); }
  get enabled() { return this.d.pinState(4) === PinState.Low; }
  get led() { return this.b.pinState(5) === PinState.High; }
}
module.exports = { Uno };
