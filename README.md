# Smart Automatic Lamp (Arduino / Elegoo Uno R3)

An automatic light-sensing lamp indicator built with an **Elegoo Uno R3**, a photoresistor (LDR) voltage divider on `A0`, and a 5V LED on **Digital Pin 7**. The sketch uses hysteresis and software debouncing to prevent rapid switching and optical feedback oscillation.

## Overview
- **Input:** Photoresistor (LDR) paired with a `10kΩ` resistor forming a voltage divider on `A0`.
- **Output:** 5V LED with a current-limiting resistor (`220Ω`–`330Ω`) connected to `Pin 7` and `GND`.
- **Control Logic:**
  - Turns **ON** when `A0` drops to or below `DARK_ON_THRESHOLD` (`300`).
  - Turns **OFF** when `A0` rises to or above `LIGHT_OFF_THRESHOLD` (`600`), creating a wide hysteresis band.
  - Enforces a `300 ms` minimum interval (`DEBOUNCE_MS`) between state changes.
 
## Watch the Video Demo: https://youtube.com/shorts/T2OEzMV7PnI?feature=share






## Hardware & Iteration Notes
- **Simplified Architecture:** Originally prototyped with a 12V relay/strip path, then streamlined to a direct 5V LED circuit on `Pin 7` for clean, reliable operation.
- **Solving Optical Feedback:** Early testing showed light from the LED hitting the photoresistor and causing rapid on/off cycling. Widening the turn-off threshold and adding debounce time stabilized switching without requiring a physical light shield.

## Circuit & Build Photos
### Full Setup & Wiring
![Full Wiring](media/smart-automatic-lamp-Wiring.png)

### Breadboard & Arduino Connections
![Breadboard Wiring](media/smart-automatic-lamp-breadboard-wiring.png)

![Arduino Wiring](media/smart-automatic-lamp-arduino-wiring.png)

### Side View
![Side View Wiring](media/smart-automatic-lamp-sideview-wiring.png)

## Serial Monitor Output
Prints live `A0` analog values, `Pin 7` digital state, and lamp status (`ON` / `OFF`) at `9600` baud:

![Serial Monitor Output](media/Serial-monitor-output.png)

```text
A0: 532 | LED Pin 7: LOW (OFF) | Lamp: OFF
A0: 78  | LED Pin 7: HIGH (ON) | Lamp: ON
