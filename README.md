# Smart Gate with Arduino Uno

This project builds a small automatic gate using an Arduino Uno, an HC-SR04 ultrasonic sensor, and a servo motor. When an object comes closer than 15 cm, the gate opens to 90 degrees and stays open for 2 seconds after the object leaves.

- **Demo video:** (https://drive.google.com/file/d/1_rg0UYfA8aXInNE7UBZqlbpPI63AKyo7/view?usp=drive_link)
- **Board:** Arduino Uno
- **Language:** C++ (Arduino `Servo.h`)

## How It Works
- The **HC-SR04** ultrasonic sensor checks distance every 80 ms using a non-blocking `millis()` timer.
- If a car or hand is detected within 15 cm, the servo rotates to `90°` to open the barrier.
- A 2-second hold timer (`HOLD_DELAY`) keeps the gate open until nothing is nearby, then returns it to `0°`.
- Distance values are printed to the Serial Monitor at `9600` baud for debugging.

## Hardware and Wiring
- **Arduino Uno** (powered via USB in the test setup)
- **HC-SR04 ultrasonic sensor** (mounted on a breadboard)
- **Servo motor** (acting as a gate arm; clamped to the desk in the bench test)
- **Breadboard and jumper wires**

| Component | Arduino Uno Pin | Notes |
| --- | --- | --- |
| HC-SR04 `TRIG` | `D9` | Output trigger pulse |
| HC-SR04 `ECHO` | `D10` | Input echo pulse |
| Servo signal | `D6` | PWM control (`gateServo.attach(6)`) |
| Power / Ground | `5V` / `GND` | Shared ground across board, sensor, and servo |

> Note: For a permanent build, power the servo from a separate 5V supply with a common `GND` to avoid voltage drops during heavy loads.

## Project Structure
```text
arduino-uno-project/
├── README.md
└── firmware/
    └── gate_controller/
        └── gate_controller.ino
