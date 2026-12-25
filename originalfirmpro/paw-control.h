#pragma once

#include <stdint.h>
#include "movement-sequences.h"

// All angles are logical, before per-servo subtrim. The normal servo writer
// also remembers its last targets so a new session can ease out of any pose.
namespace PawControl {
enum Phase { Idle, Waiting, Sitting, Tracking, Lowering, Standing };
Phase phase = Idle;
uint32_t lastFrame = 0, lastWrite = 0;
uint32_t lastStep[8] = {};
uint8_t nextChannel = 0;
// The joystick's sweep is independent of the resting hip angle.
constexpr int waveCenter = 135;
int hip = waveCenter, knee = 90;
int position[8] = {90, 90, 90, 90, 90, 90, 90, 90};
constexpr uint32_t timeoutMs = 1200;

inline bool busy() { return phase != Idle; }
inline bool receiving() { return phase == Waiting || phase == Sitting || phase == Tracking; }

inline void stop() {
  if (phase == Waiting) phase = Idle;
  else if (phase == Sitting || phase == Tracking) phase = Lowering;
}

inline void expire(uint32_t now) {
  if (receiving() && now - lastFrame >= timeoutMs) stop();
}

// Reserve control first. A lost start response must never move the robot.
inline void start(uint32_t now) {
  phase = Waiting;
  lastFrame = now;
}

inline void aim(uint32_t now, int x, int y) {
  if (phase == Waiting) phase = Sitting;
  lastFrame = now;
  hip = waveCenter + x * 45 / 100;
  knee = 90 - y * 90 / 100;
}

// Lower the rear before lifting the front right leg. Put the foot back
// down before straightening the rear. Never block the web server here.
inline void tick(uint32_t now, uint32_t motorDelayMs, void (*writeAngle)(uint8_t, int)) {
  expire(now);
  // Keep servicing HTTP between writes, including the final delay before unlocking.
  if (phase == Idle || phase == Waiting || now - lastWrite < motorDelayMs) return;
  int targets[8];
  for (uint8_t i = 0; i < 8; ++i) targets[i] = standAngles[i];
  if (phase != Standing) {
    targets[backRight.hip] = 60;
    targets[backRight.leg] = 78;
    targets[backLeft.hip] = 120;
    targets[backLeft.leg] = 102;
  }
  if (phase == Tracking) {
    targets[frontRight.hip] = hip;
    targets[frontRight.leg] = knee;
  }
  bool settled = true;
  // Rotate the first channel so a moving hip cannot starve the knee.
  const uint8_t first = nextChannel;
  for (uint8_t offset = 0; offset < 8; ++offset) {
    const uint8_t i = (first + offset) % 8;
    // An interrupted sit may start from REST or a manually adjusted pose.
    // Hold the support legs where they are until the front foot is down.
    if (phase == Lowering && i != frontRight.hip && i != frontRight.leg) continue;
    const int delta = targets[i] - position[i];
    if (!delta) continue;
    if (now - lastStep[i] < 25) {
      settled = false;
      continue;
    }
    const int step = delta < -5 ? -5 : (delta > 5 ? 5 : delta);
    position[i] += step;
    writeAngle(i, position[i]);
    lastStep[i] = lastWrite = now;
    nextChannel = (i + 1) % 8;
    if (motorDelayMs) return;
    if (step != delta) settled = false;
  }
  if (!settled) return;
  if (phase == Sitting) phase = Tracking;
  else if (phase == Lowering) phase = Standing;
  else if (phase == Standing) phase = Idle;
}
}  // namespace PawControl
