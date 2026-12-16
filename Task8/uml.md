# Task 8 – UML Diagrams

UML documentation for the traffic speed detection and pedestrian signal system (one Arduino Uno with an HC-SR04 ultrasonic sensor).

> The Arduino sketch is written in a procedural style. In the class diagram the board is modeled as a class: the global variables of the sketch are its attributes and its functions are its operations.

---

## 1. Class Diagram

```mermaid
classDiagram
    direction LR

    class SpeedController {
        <<Arduino Uno>>
        -unsigned long SAMPLE_INTERVAL_MS = 100
        -int WINDOW_SIZE = 5
        -float[] distSamples
        -int sampleIndex
        -int sampleCount
        -bool hasPrevMeasurement
        -float prevFilteredDistCm
        -unsigned long prevTimeMs
        -unsigned long lastSampleTimeMs
        +setup() void
        +loop() void
        -readDistanceCm() float
        -addAndGetAverage(float newVal) float
        -updateLights(float speedCmPerSec) void
    }

    class UltrasonicSensor {
        <<Input>>
        -int trigPin = 9
        -int echoPin = 10
        -timeout = 30000 us
    }

    class SpeedIndicator {
        <<Output>>
        -int greenPin = 2
        -int yellowPin = 3
        -int redPin = 4
    }

    class PedestrianLight {
        <<Output>>
        -int redPin = 5
        -int greenPin = 6
    }

    class SerialMonitor {
        <<Output>>
        -int baudRate = 9600
    }

    SpeedController "1" --> "1" UltrasonicSensor : reads
    SpeedController "1" --> "1" SpeedIndicator : drives
    SpeedController "1" --> "1" PedestrianLight : drives
    SpeedController "1" --> "1" SerialMonitor : logs to
```

---

## 2. State Machine Diagram

The speed is evaluated once per valid sample (every 100 ms). Any speed level can change directly to any other. A missing echo causes no state change, so the LEDs keep their last setting.

```mermaid
stateDiagram-v2
    [*] --> Idle

    Idle : All LEDs OFF
    Idle : waiting for first valid echo

    Safe : Safe speed (below 20 cm/s)
    Safe : Speed GREEN, Pedestrian GREEN

    Near : Close to limit (20 to 30 cm/s)
    Near : Speed YELLOW, Pedestrian GREEN

    Fast : Too fast (above 30 cm/s)
    Fast : Speed RED, Pedestrian RED

    Idle --> Safe : first valid reading (speed = 0)

    Safe --> Near : 20 <= speed <= 30
    Safe --> Fast : speed > 30
    Near --> Safe : speed < 20
    Near --> Fast : speed > 30
    Fast --> Safe : speed < 20
    Fast --> Near : 20 <= speed <= 30
```

---

## 3. Sequence Diagram (One Sampling Cycle)

```mermaid
sequenceDiagram
    actor Vehicle
    participant Sensor as UltrasonicSensor
    participant Ctrl as SpeedController
    participant SpeedLED as SpeedIndicator
    participant PedLight as PedestrianLight
    participant Serial as SerialMonitor

    loop every 100 ms
        Ctrl->>Sensor: 10 us trigger pulse
        Sensor->>Vehicle: ultrasonic burst
        Vehicle-->>Sensor: echo (if in range)
        Sensor-->>Ctrl: echo pulse duration

        alt no echo within 30000 us
            Ctrl->>Serial: "Out of range / No echo"
        else valid echo
            Ctrl->>Ctrl: convert to distance
            Ctrl->>Ctrl: addAndGetAverage(distance)
            Ctrl->>Ctrl: speed = abs((d1 - d2) / dt), 0 on first reading

            alt speed < 20 cm/s
                Ctrl->>SpeedLED: green ON
                Ctrl->>PedLight: green ON
            else 20 <= speed <= 30 cm/s
                Ctrl->>SpeedLED: yellow ON
                Ctrl->>PedLight: green ON
            else speed > 30 cm/s
                Ctrl->>SpeedLED: red ON
                Ctrl->>PedLight: red ON
            end

            Ctrl->>Serial: distance, speed, pedestrian light
        end
    end
```
