# Task 8 – Speed Detection with an Ultrasonic Sensor

## Description

This task uses an HC-SR04 ultrasonic sensor and one Arduino Uno to measure how fast an object moves towards or away from the sensor. Three LEDs show the speed level, and a pedestrian signal turns red when the object is too fast.

The main goal is to understand how an ultrasonic sensor measures distance and how speed can be calculated from it.

## Pin Connections

| Arduino pin | Connected to |
|---|---|
| 5V | HC-SR04 VCC |
| GND | HC-SR04 GND and LED grounds |
| 9 | HC-SR04 TRIG |
| 10 | HC-SR04 ECHO |
| 2 | Speed green LED |
| 3 | Speed yellow LED |
| 4 | Speed red LED |
| 5 | Pedestrian red LED |
| 6 | Pedestrian green LED |

## How It Works

### 1. Distance

The Arduino sends a 10 µs pulse to the TRIG pin. The sensor emits an ultrasonic burst and measures the time until the echo returns.

```
distance (cm) = duration (µs) × 0.0343 / 2
```

The result is divided by 2 because the sound travels to the object and back.

### 2. Filtering

A new reading is taken every 100 ms. The average of the last 5 readings is used to reduce sensor noise.

### 3. Speed

```
speed (cm/s) = | previous distance − current distance | / time difference (s)
```

The absolute value is used, so the speed is measured in both directions.

## Logic

| Speed | Speed LED | Pedestrian light |
|---|---|---|
| Below 20 cm/s | Green | Green |
| 20 to 30 cm/s | Yellow | Green |
| Above 30 cm/s | Red | Red |

If no echo is received, the Serial Monitor shows `Out of range / No echo` and the LEDs keep their last state.

## Serial Monitor

The average distance, speed and pedestrian light state are printed at 9600 baud.

![Serial Monitor output](Assets/Serial_Monitor.png)

## Simulation

![Tinkercad circuit](Assets/Tinkercad_Task8.png)

## Files

- [`SRC/Speed_Detection.ino`](SRC/Speed_Detection.ino) – Arduino sketch
- [`uml.md`](uml.md) – UML diagrams (class, state machine and sequence)
- [`Assets/Task8_Video.mp4`](Assets/Task8_Video.mp4) – Hardware video
