# Sesame controller

Open [originalfirmpro/originalfirmpro.ino](originalfirmpro/originalfirmpro.ino) in Arduino IDE. Keep all project headers in the same `originalfirmpro` folder as the sketch.

If `originalfirmpro/ap-local.h` is missing, create it and define `AP_PASS` as a quoted Wi-Fi access point password of at least eight characters. Git ignores this file to keep the password local.

Select **ESP32S3 Dev Module** and click **Verify**. To install the firmware, select the board's port and click **Upload**. The robot moves to its standing pose on startup.

## Standing pose

The controller uses the same eight targets at startup, on **Stand**, and when returning to standing after movement. The ESP32 Arduino 3.x LEDC driver gives each servo a separate output.

| Joint | Left | Right |
|---|---|---|
| Front leg | L4 · 147° | R4 · 31° |
| Front hip | L2 · 10° | R2 · 0° |
| Back leg | L3 · 7° | R3 · 138° |
| Back hip | L1 · 27° | R1 · 60° |

These are the firmware defaults. The old L2-only setting does not add another offset. A complete pose saved from the new controller replaces the defaults across restarts.

1. Support the robot so the legs can move freely. Press **Stand** and wait for it to finish.
2. Open **Settings → Manual Motor Control**. The sliders show the last commanded angles before subtrim. The firmware has no sensor for actual joint position.
3. To fine-tune the pose, adjust the sliders a few degrees at a time. Stop if a joint binds or contacts the body.
4. Check all eight values, press **Save all standing angles**, and wait for confirmation. Saving records the displayed targets without moving the motors again.

To restore the defaults, enter the table values and save. Walking and gesture endpoints are defined separately in `movement-sequences.h` and need their own physical checks.
