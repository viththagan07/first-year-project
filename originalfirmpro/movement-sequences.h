#pragma once

#include <Arduino.h>

enum ServoName : uint8_t {
  R1 = 0, 
  R2 = 1,
  L1 = 2,
  L2 = 3,
  R4 = 4,
  R3 = 5,
  L3 = 6,
  L4 = 7
};

const String ServoNames[]={"R1","R2","L1","L2","R4","R3","L3","L4"};

inline int servoNameToIndex(const String& servo) {
  if (servo == "L1") return L1;
  if (servo == "L2") return L2;
  if (servo == "L3") return L3;
  if (servo == "L4") return L4;
  if (servo == "R1") return R1;
  if (servo == "R2") return R2;
  if (servo == "R3") return R3;
  if (servo == "R4") return R4;
  return -1;
}

enum FaceAnimMode : uint8_t {
  FACE_ANIM_LOOP = 0,
  FACE_ANIM_ONCE = 1,
  FACE_ANIM_BOOMERANG = 2
};

// External globals and helpers used by movement/pose sequences
extern int frameDelay;
extern int walkCycles;
extern String currentCommand;
extern uint8_t standAngles[8];

extern void setServoAngle(uint8_t channel, int angle);
extern void setFace(const String& faceName);
extern void setFaceMode(FaceAnimMode mode);
extern void setFaceWithMode(const String& faceName, FaceAnimMode mode);
extern void delayWithFace(unsigned long ms);
extern void enterIdle();
extern bool pressingCheck(String cmd, int ms);
extern void reportServoPwm(const char* phase);

// Pose/animation prototypes
void runRestPose();
void runStandPose(int face = 1);
void runWavePose();
void runDancePose();
void runSwimPose();
void runPointPose();
void runPushupPose();
void runBowPose();
void runCutePose();
void runFreakyPose();
void runWormPose();
void runShakePose();
void runShrugPose();
void runDeadPose();
void runCrabPose();
void runWalkPose();
void runWalkBackward();
void runTurnLeft();
void runTurnRight();

// Left and right are from the robot's perspective. Keep the physical channel
// numbers above stable for GPIOs, subtrim and manual motor commands.
struct Limb {
  ServoName hip, leg;
  int8_t forwardSign, liftDegrees;

  void swingHip(bool forward) const {
    // Shift the whole stroke away from an endpoint. R2 stands at 0 degrees,
    // so clipping a symmetric stroke there would lose half its travel.
    constexpr int halfStride = 8;
    const int center = constrain((int)standAngles[hip], halfStride, 180 - halfStride);
    setServoAngle(hip, center + (forward ? halfStride : -halfStride) * forwardSign);
  }

  void lift() const { setServoAngle(leg, constrain(standAngles[leg] + liftDegrees, 0, 180)); }
  void plant() const { setServoAngle(leg, standAngles[leg]); }
};

// On this assembly, a forward hip swing increases the left angles and
// decreases the right angles. The foot lifts are independent of travel.
//                          hip leg  forward  lift
constexpr Limb frontLeft  = {L2, L4,     1,   -12};
constexpr Limb frontRight = {R2, R4,    -1,    12};
constexpr Limb backLeft   = {L1, L3,     1,    12};
constexpr Limb backRight  = {R1, R3,    -1,   -12};

// ====== POSES ======
inline void runRestPose() {
  Serial.println(F("REST"));
  setFaceWithMode("rest", FACE_ANIM_BOOMERANG);
  for (int i = 0; i < 8; i++) setServoAngle(i, 90);
}

inline void runStandPose(int face) {
  Serial.println(F("STAND"));
  if (face == 1) setFaceWithMode("stand", FACE_ANIM_ONCE);
  // Keep the staggered hip-first sequence, indexing the pose by motor ID.
  const ServoName order[] = {R2, R1, L2, L1, R3, R4, L4, L3};
  for (ServoName channel : order) setServoAngle(channel, standAngles[channel]);
  if (face == 1) enterIdle();
}

inline void runWavePose() {
  Serial.println(F("WAVE"));
  setFaceWithMode("wave", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(backRight.leg, 80);
  setServoAngle(frontLeft.leg, 180);
  setServoAngle(backLeft.hip, 90);
  setServoAngle(frontRight.hip, 100);
  delayWithFace(200);
  setServoAngle(frontLeft.leg, 180);
  delayWithFace(300);
  for (int i = 0; i < 4; i++) {
    setServoAngle(frontLeft.leg, 180); delayWithFace(300);
    setServoAngle(frontLeft.leg, 100); delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "wave") currentCommand = "";
}

inline void runDancePose() {
  Serial.println(F("DANCE"));
  setFaceWithMode("dance", FACE_ANIM_LOOP);
  setServoAngle(frontRight.hip, 90);
  setServoAngle(backRight.hip, 90);
  setServoAngle(frontLeft.hip, 90);
  setServoAngle(backLeft.hip, 90);
  setServoAngle(backRight.leg, 160);
  setServoAngle(frontRight.leg, 160);
  setServoAngle(frontLeft.leg, 10);
  setServoAngle(backLeft.leg, 10);
  delayWithFace(300);
  for (int i = 0; i < 5; i++) {
    setServoAngle(backRight.leg, 115);
    setServoAngle(frontRight.leg, 115);
    setServoAngle(frontLeft.leg, 10);
    setServoAngle(backLeft.leg, 10);
    delayWithFace(300);
    setServoAngle(backRight.leg, 160);
    setServoAngle(frontRight.leg, 160);
    setServoAngle(frontLeft.leg, 65);
    setServoAngle(backLeft.leg, 65);
    delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "dance") currentCommand = "";
}

inline void runSwimPose() {
  Serial.println(F("SWIM"));
  setFaceWithMode("swim", FACE_ANIM_ONCE);
  for (int i = 0; i < 8; i++) setServoAngle(i, 90);
  for (int i = 0; i < 4; i++) {
    setServoAngle(frontRight.hip, 135);
    setServoAngle(backRight.hip, 45);
    setServoAngle(frontLeft.hip, 45);
    setServoAngle(backLeft.hip, 135);
    delayWithFace(400);
    setServoAngle(frontRight.hip, 90);
    setServoAngle(backRight.hip, 90);
    setServoAngle(frontLeft.hip, 90);
    setServoAngle(backLeft.hip, 90);
    delayWithFace(400);
  }
  runStandPose(1);
  if (currentCommand == "swim") currentCommand = "";
}

inline void runPointPose() {
  Serial.println(F("POINT"));
  setFaceWithMode("point", FACE_ANIM_BOOMERANG);
  setServoAngle(backLeft.hip, 90);
  setServoAngle(frontRight.hip, 135);
  setServoAngle(backRight.hip, 100);
  setServoAngle(backLeft.leg, 180);
  setServoAngle(frontLeft.hip, 25);
  setServoAngle(frontLeft.leg, 145);
  setServoAngle(backRight.leg, 80);
  setServoAngle(frontRight.leg, 170);
  delayWithFace(2000);
  runStandPose(1);
  if (currentCommand == "point") currentCommand = "";
}

inline void runPushupPose() {
  Serial.println(F("PUSHUP"));
  setFaceWithMode("pushup", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontLeft.hip, 0);
  setServoAngle(frontRight.hip, 180);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(frontRight.leg, 90);
  delayWithFace(500);
  for (int i = 0; i < 4; i++) {
    setServoAngle(frontLeft.leg, 0);
    setServoAngle(frontRight.leg, 180);
    delayWithFace(600);
    setServoAngle(frontLeft.leg, 90);
    setServoAngle(frontRight.leg, 90);
    delayWithFace(500);
  }
  runStandPose(1);
  if (currentCommand == "pushup") currentCommand = "";
}

inline void runBowPose() {
  Serial.println(F("BOW"));
  setFaceWithMode("bow", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontLeft.hip, 0);
  setServoAngle(frontRight.hip, 180);
  setServoAngle(frontLeft.leg, 0);
  setServoAngle(frontRight.leg, 180);
  setServoAngle(backLeft.hip, 180);
  setServoAngle(backRight.hip, 0);
  setServoAngle(backRight.leg, 0);
  setServoAngle(backLeft.leg, 180);
  delayWithFace(600);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(frontRight.leg, 90);
  delayWithFace(3000);
  runStandPose(1);
  if (currentCommand == "bow") currentCommand = "";
}

inline void runCutePose() {
  Serial.println(F("CUTE"));
  setFaceWithMode("cute", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(backLeft.hip, 160);
  setServoAngle(backRight.hip, 20);
  setServoAngle(backRight.leg, 180);
  setServoAngle(backLeft.leg, 0);

  setServoAngle(frontLeft.hip, 0);
  setServoAngle(frontRight.hip, 180);
  setServoAngle(frontLeft.leg, 180);
  setServoAngle(frontRight.leg, 0);
  delayWithFace(200);
  for (int i = 0; i < 5; i++) {
    setServoAngle(backRight.leg, 180);
    setServoAngle(backLeft.leg, 45);
    delayWithFace(300);
    setServoAngle(backRight.leg, 135);
    setServoAngle(backLeft.leg, 0);
    delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "cute") currentCommand = "";
}

inline void runFreakyPose() {
  Serial.println(F("FREAKY"));
  setFaceWithMode("freaky", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontLeft.hip, 0);
  setServoAngle(frontRight.hip, 180);
  setServoAngle(backLeft.hip, 180);
  setServoAngle(backRight.hip, 0);
  setServoAngle(backRight.leg, 90);
  setServoAngle(frontRight.leg, 0);
  delayWithFace(200);
  for (int i = 0; i < 3; i++) {
    setServoAngle(frontRight.leg, 25);
    delayWithFace(400);
    setServoAngle(frontRight.leg, 0);
    delayWithFace(400);
  }
  runStandPose(1);
  if (currentCommand == "freaky") currentCommand = "";
}

inline void runWormPose() {
  Serial.println(F("WORM"));
  setFaceWithMode("worm", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontRight.hip, 180);
  setServoAngle(backRight.hip, 0);
  setServoAngle(frontLeft.hip, 0);
  setServoAngle(backLeft.hip, 180);
  setServoAngle(backRight.leg, 90);
  setServoAngle(frontRight.leg, 90);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(backLeft.leg, 90);
  delayWithFace(200);
  for(int i=0; i<5; i++) {
    setServoAngle(frontRight.leg, 45);
    setServoAngle(frontLeft.leg, 135);
    setServoAngle(backRight.leg, 45);
    setServoAngle(backLeft.leg, 135);
    delayWithFace(300);
    setServoAngle(frontRight.leg, 135);
    setServoAngle(frontLeft.leg, 45);
    setServoAngle(backRight.leg, 135);
    setServoAngle(backLeft.leg, 45);
    delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "worm") currentCommand = "";
}

inline void runShakePose() {
  Serial.println(F("SHAKE"));
  setFaceWithMode("shake", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontRight.hip, 135);
  setServoAngle(frontLeft.hip, 45);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(frontRight.leg, 90);
  setServoAngle(backLeft.hip, 90);
  setServoAngle(backRight.hip, 90);
  delayWithFace(200);
  for(int i=0; i<5; i++) {
    setServoAngle(backRight.leg, 45);
    setServoAngle(backLeft.leg, 135);
    delayWithFace(300);
    setServoAngle(backRight.leg, 0);
    setServoAngle(backLeft.leg, 180);
    delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "shake") currentCommand = "";
}

inline void runShrugPose() {
  Serial.println(F("SHRUG"));
  runStandPose(0);
  setFaceWithMode("dead", FACE_ANIM_ONCE);
  delayWithFace(200);
  setServoAngle(frontRight.leg, 90);
  setServoAngle(backRight.leg, 90);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(backLeft.leg, 90);
  delayWithFace(1000);
  setFaceWithMode("shrug", FACE_ANIM_ONCE);
  setServoAngle(frontRight.leg, 0);
  setServoAngle(backRight.leg, 180);
  setServoAngle(frontLeft.leg, 180);
  setServoAngle(backLeft.leg, 0);
  delayWithFace(1500);
  runStandPose(1);
  if (currentCommand == "shrug") currentCommand = "";
}

inline void runDeadPose() {
  Serial.println(F("DEAD"));
  runStandPose(0);
  setFaceWithMode("dead", FACE_ANIM_BOOMERANG);
  delayWithFace(200);
  setServoAngle(frontRight.leg, 90);
  setServoAngle(backRight.leg, 90);
  setServoAngle(frontLeft.leg, 90);
  setServoAngle(backLeft.leg, 90);
  if (currentCommand == "dead") currentCommand = "";
}

inline void runCrabPose() {
  Serial.println(F("CRAB"));
  setFaceWithMode("crab", FACE_ANIM_ONCE);
  runStandPose(0);
  delayWithFace(200);
  setServoAngle(frontRight.hip, 90);
  setServoAngle(backRight.hip, 90);
  setServoAngle(frontLeft.hip, 90);
  setServoAngle(backLeft.hip, 90);
  setServoAngle(backRight.leg, 0);
  setServoAngle(frontRight.leg, 180);
  setServoAngle(frontLeft.leg, 45);
  setServoAngle(backLeft.leg, 135);
  for(int i=0; i<5; i++) {
    setServoAngle(backRight.leg, 45);
    setServoAngle(frontRight.leg, 135);
    setServoAngle(frontLeft.leg, 0);
    setServoAngle(backLeft.leg, 180);
    delayWithFace(300);
    setServoAngle(backRight.leg, 0);
    setServoAngle(frontRight.leg, 180);
    setServoAngle(frontLeft.leg, 45);
    setServoAngle(backLeft.leg, 135);
    delayWithFace(300);
  }
  runStandPose(1);
  if (currentCommand == "crab") currentCommand = "";
}

// --- MOVEMENT ANIMATIONS ---
// Reverse straight travel while retaining the original left/right turn
// pulses. Keep the command name intact so release and direction changes work.
inline void runGait(const String& cmd, bool testCycle = false) {
  const bool leftForward = cmd == "forward" || cmd == "left";
  const bool rightForward = cmd == "forward" || cmd == "right";
  setFaceWithMode("walk", FACE_ANIM_LOOP);

  // Establish support even if the previous command was Rest.
  frontLeft.plant();
  backRight.plant();
  if (!pressingCheck(cmd, frameDelay)) return;
  frontRight.lift();
  backLeft.lift();
  if (!pressingCheck(cmd, frameDelay)) return;

  while (currentCommand == cmd) {
    // The lifted diagonal swings in the direction of travel. The planted
    // diagonal pushes in the opposite direction to move the body.
    frontRight.swingHip(rightForward);
    backLeft.swingHip(leftForward);
    frontLeft.swingHip(!leftForward);
    backRight.swingHip(!rightForward);
    if (!pressingCheck(cmd, frameDelay)) return;
    if (testCycle) reportServoPwm("swing-R2-L1");

    // Land both feet before lifting the other diagonal.
    frontRight.plant();
    backLeft.plant();
    frontLeft.lift();
    backRight.lift();
    if (!pressingCheck(cmd, frameDelay)) return;

    frontLeft.swingHip(leftForward);
    backRight.swingHip(rightForward);
    frontRight.swingHip(!rightForward);
    backLeft.swingHip(!leftForward);
    if (!pressingCheck(cmd, frameDelay)) return;
    if (testCycle) {
      reportServoPwm("swing-L2-R1");
      currentCommand = "";
      break;
    }

    frontLeft.plant();
    backRight.plant();
    frontRight.lift();
    backLeft.lift();
    if (!pressingCheck(cmd, frameDelay)) return;
  }

  runStandPose(1);
}

inline void runWalkPose()     { Serial.println(F("WALK FORWARD"));  runGait("forward"); }
inline void runWalkBackward() { Serial.println(F("WALK BACKWARD")); runGait("backward"); }
inline void runTurnLeft()     { Serial.println(F("TURN LEFT"));     runGait("left"); }
inline void runTurnRight()    { Serial.println(F("TURN RIGHT"));    runGait("right"); }
