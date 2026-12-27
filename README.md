# Sesame controller

Open [originalfirmpro/originalfirmpro.ino](originalfirmpro/originalfirmpro.ino) in Arduino IDE. Keep all project headers in the same `originalfirmpro` folder as the sketch.

If `originalfirmpro/ap-local.h` is missing, create it and define `AP_PASS` as a quoted Wi-Fi access point password of at least eight characters. Git ignores this file to keep the password local.

Select **ESP32S3 Dev Module** and click **Verify**. To install the firmware, select the board's port and click **Upload**. The robot moves to its standing pose on startup.

## Standing pose

The controller uses the same eight targets at startup, on **Stand**, and when returning to standing after movement. The ESP32 Arduino 3.x LEDC driver gives each servo a separate output.

Face the OLED to read the wiring labels. Looking down with the OLED at the bottom, L1 and L2 are on your left, R1 and R2 on your right. The front pair is closest to the OLED.

| Joint | Left | Right |
|---|---|---|
| Front leg | L4 · 135° | R4 · 31° |
| Front hip | L2 · 10° | R2 · 34° |
| Back leg | L3 · 7° | R3 · 138° |
| Back hip | L1 · 27° | R1 · 60° |

Each servo has its own mounting angle. Check symmetry from above by comparing the feet on either side of the body. A complete pose saved in the controller overrides these firmware defaults across restarts. The firmware skips a saved copy of the original factory pose with R2 at 0° after the R2 mounting change. Other valid custom poses are preserved. The old L2-only setting has no effect.

1. Support the robot so the legs can move freely. Press **Stand** and wait for it to finish.
2. Open **Settings → Manual Motor Control**. The sliders show the last commanded angles before subtrim. The firmware has no sensor for actual joint position.
3. To fine-tune the pose, adjust the sliders a few degrees at a time. Stop if a joint binds or contacts the body.
4. Check all eight values, press **Save all standing angles**, and wait for confirmation. Saving records the displayed targets without moving the motors again.

To restore the defaults, enter the table values and save. Walking and turning use the saved angles as a reference. Each hip sweeps 16° in total. Near a hip travel limit, the sweep shifts inward so both endpoints stay in range. Gesture angles remain separate.

The four legs have a 12° lift command. With the calibrated standing angles, L4 moves from 135° to 123° and R4 from 31° to 43°. L3 moves from 7° to 19° and R3 from 138° to 126°. Verify that all four feet touch a flat surface in Stand and that each foot clears the surface during its step.

### Front hip alignment

![View from above with the OLED at the bottom. R2 is the front hip on the right. The dashed arm shows its former position and the solid arm shows the aligned position.](docs/r2-alignment.svg)

After refitting the R2 horn, the calibrated Stand angles are **R2 34° and L2 10°**. The normal walking stroke for R2 is now 26° to 42°. Check for clearance with the body supported before walking. Turning the assembled leg by hand moves the servo shaft. The ESP32 cannot read that angle and sends the saved command again at startup.

Only use these steps if the horn needs to be refitted after servicing.

1. Support the body with the feet clear. Select **Stand** and let R2 settle at 34°. Disconnect servo power and USB.
2. Find the inner R2 pivot beside the battery holder. If the fitting is removable, take out the center screw and separate the plastic servo horn from the toothed shaft. Stop if the joint is glued or resists separation.
3. Keep the shaft in its Stand position relative to the servo case. Refit the horn on different teeth so R2 mirrors L2, then secure the screw. If the horn stays attached to the body, change the angle of the detached servo and leg together. [Adafruit shows how a removable horn fits the shaft.](https://learn.adafruit.com/bluetooth-light-switch-with-crickit-and-nrf52840?view=all)

Recheck Stand with the feet clear. Stop if a joint binds. Keep the pulse limits unchanged because the usable pulse range depends on the servo. [Pololu explains servo travel limits.](https://www.pololu.com/blog/17/servo-control-interface-in-detail)

## USB walking check

For the ESP32-S3 native USB port, select **USB Mode → Hardware CDC and JTAG** and **USB CDC On Boot → Enabled** before uploading. Open Serial Monitor at 115200 baud with a newline ending. If the OLED is absent at startup, the controller skips display writes.

- `pwm` samples all eight output pins without commanding movement. Each line reports the GPIO, saved angle, commanded angle, LEDC duty and sampled pulse width in microseconds.
- `test forward` and `test backward` start only from Stand. Support the robot with the feet clear before sending either command. Each test runs one short cycle in the chosen direction, reports both diagonals, returns to Stand and prints `TEST done`.
- `test forward 15` and `test backward 15` use the regular walking loop for 15 seconds, then return to Stand. For a ground test, clear the floor in both directions and leave enough slack in the USB cable. Press **Stand** in the controller or send `!` over USB to stop early.

These checks measure signals at the ESP32. Verify physical joint movement by observation.
