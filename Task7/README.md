# Task 7 – Dual-Sensor Traffic Light Detection

## Description

This task implements a traffic-light-style LED indicator driven by two proximity/object sensors—an **ultrasonic sensor** and an **IR sensor**—on a single Arduino board.

- **Default state (`CLEAR`):** The **green LED** stays on while no object is detected by either sensor.
- **Detection state (`DETECTED`):** If the ultrasonic sensor detects an object within **30 cm** or the IR sensor triggers (`LOW`), the **red LED** turns on and the **green LED** turns off.
- **Serial feedback:** Every **200 ms**, the sketch reads both sensors, updates the LEDs, and prints sensor readings and status to the Serial Monitor at `9600` baud.

## Pin Connections

| Component | Pin | Connected to |
|---|---|---|
| Ultrasonic sensor | 9 (`TRIG_PIN`) | Trigger input |
| Ultrasonic sensor | 10 (`ECHO_PIN`) | Echo output |
| IR sensor | 7 (`IR_PIN`) | Digital signal output |
| Red LED | 5 (`RED_LED_PIN`) | Red indicator LED |
| Green LED | 4 (`GREEN_LED_PIN`) | Green indicator LED |

## Logic

The loop runs every **200 ms** and evaluates both sensors using a logical OR (`ultrasonicDetected || irDetected`).

| Condition | Ultrasonic (`<= 30 cm`) | IR (`LOW`) | Red LED | Green LED | Serial status |
|---|---|---|---|---|---|
| Clear (no object) | False | False | OFF | ON | `GREEN (CLEAR)` |
| Ultrasonic triggered | True | False | ON | OFF | `RED (DETECTED)` |
| IR triggered | False | True | ON | OFF | `RED (DETECTED)` |
| Both triggered | True | True | ON | OFF | `RED (DETECTED)` |

- **Ultrasonic calculation:** Sends a 10 µs trigger pulse, reads the echo pulse duration with a `30000` µs timeout, and converts time to distance via `duration * 0.0343 / 2` (returns `-1` on timeout / `NO ECHO`).
- **IR detection:** Active-low check (`digitalRead(IR_PIN) == LOW`).

## Files

- [`SRC/Sensors.ino`](SRC/Sensors.ino) – The code

## Photos and videos for simulation and the hardware

- [`Assets/Task7_Video.mp4`](Assets/Task7_Video.mp4) – hardware video
