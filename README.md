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

To restore the defaults, enter the table values and save. Walking and turning use the saved angles as a reference. Each hip sweeps 16° in total and each leg lifts 12° from its standing target. Near a hip travel limit, the sweep shifts inward so both endpoints stay in range. Gesture angles remain separate.

## USB walking check

For the ESP32-S3 native USB port, select **USB Mode → Hardware CDC and JTAG** and **USB CDC On Boot → Enabled** before uploading. Open Serial Monitor at 115200 baud with a newline ending. If the OLED is absent at startup, the controller skips display writes.

- `pwm` samples all eight output pins without commanding movement. Each line reports the GPIO, saved angle, commanded angle, LEDC duty and sampled pulse width in microseconds.
- `test forward` and `test backward` start only from Stand. Support the robot with the feet clear before sending either command. Each test runs one short cycle in the chosen direction, reports both diagonals, returns to Stand and prints `TEST done`.
- `test forward 15` and `test backward 15` use the regular walking loop for 15 seconds, then return to Stand. For a ground test, clear the floor in both directions and leave enough slack in the USB cable. Press **Stand** in the controller or send `!` over USB to stop early.

These checks measure signals at the ESP32. Verify physical joint movement by observation.
