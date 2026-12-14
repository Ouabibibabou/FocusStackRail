'use strict';
const test = require('node:test');
const assert = require('node:assert/strict');
const { Uno } = require('./uno.cjs');

test('default stack: first shot stationary, 20 moves, no return after final ACK', () => {
  const u = new Uno();
  assert.equal(u.enabled, false);
  u.tap(); u.run(850);
  for (let i = 0; i < 21; i++) {
    assert.equal(u.led, true);
    assert.equal(u.enabled, true);
    assert.equal(u.steps, i * 80);
    assert.equal(u.log.at(-1), `SHOOT ${i + 1}/21  commanded_steps=${i * 80}`);
    u.tap();
    if (i < 20) { assert.equal(u.led, false); u.run(1000); }
  }
  u.tap(); u.run(200);
  assert.equal(u.enabled, false);
  assert.equal(u.led, false);
  assert.equal(u.steps, 1600);
  assert.match(u.log.at(-1), /^DONE/);
});

test('held at boot, contact bounce and held across READY cannot advance', () => {
  const u = new Uno({ held: true });
  u.run(100); assert.equal(u.enabled, false);
  u.down(false); u.run(50);
  for (let n = 0; n < 3; n++) { u.down(true); u.run(8); u.down(false); u.run(8); }
  assert.equal(u.enabled, false);
  u.down(true); u.run(900);
  assert.equal(u.led, true); assert.equal(u.steps, 0);
  u.down(false); u.run(45); u.tap(); u.run(1000);
  assert.equal(u.steps, 80);
});

test('open at boot stays latched after circuit closes', () => {
  const u = new Uno({ open: true });
  u.limit(false); u.tap(); u.run(900);
  assert.equal(u.enabled, false); assert.equal(u.steps, 0);
  assert.match(u.log.at(-1), /^STOP/);
});

test('opening the interlock during motion releases the driver and cancels remaining steps', () => {
  const u = new Uno(); u.tap(); u.run(850); u.tap();
  const count = u.steps;
  assert.ok(count > 0 && count < 80);
  u.limit(true); u.run(10);
  assert.equal(u.enabled, false); assert.equal(u.steps, count);
  u.limit(false); u.tap(); u.run(1000);
  assert.equal(u.steps, count); assert.match(u.log.at(-1), /^STOP/);
});
