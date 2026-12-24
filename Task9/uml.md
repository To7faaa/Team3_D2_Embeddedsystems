# UML Diagrams

UML documentation for the traffic light junction and pedestrian crossing (one Arduino Uno).

> The Arduino sketch is written in a procedural style. In the class diagram the board is modeled as a class: the global variables of the sketch are its attributes and its functions are its operations.

---

## 1. Class Diagram

```mermaid
classDiagram
    direction LR

    class TrafficController {
        <<Arduino Uno>>
        -State currentState
        -unsigned long stateStartMs
        -unsigned long lastBlinkMs
        -bool pedBlinkOn
        -bool pedRequested
        -bool lastBtnReading
        -unsigned long lastDebounceMs
        +setup() void
        +loop() void
        -enterState(State nextState) void
        -applyOutputs(bool mainR, mainY, mainG, sideR, sideY, sideG, pedR, pedG) void
        -readDebouncedButton(unsigned long now) void
    }

    class PushButton {
        <<Input>>
        -int pin = 10
        -debounce = 50 ms
    }

    class MainLight {
        <<Output>>
        -int redPin = 9
        -int yellowPin = 2
        -int greenPin = 3
    }

    class SideLight {
        <<Output>>
        -int redPin = 4
        -int yellowPin = 5
        -int greenPin = 6
    }

    class PedestrianLight {
        <<Output>>
        -int redPin = 7
        -int greenPin = 8
    }

    TrafficController "1" --> "1" PushButton : reads
    TrafficController "1" --> "1" MainLight : drives
    TrafficController "1" --> "1" SideLight : drives
    TrafficController "1" --> "1" PedestrianLight : drives
```

---

## 2. State Machine Diagram

Each state lasts a fixed time. The only decision is taken at the end of `ALL_RED_2`.

```mermaid
stateDiagram-v2
    [*] --> MAIN_GO
    MAIN_GO --> MAIN_TO_RED : after 5 s
    MAIN_TO_RED --> ALL_RED_1 : after 1.5 s
    ALL_RED_1 --> SIDE_GO : after 1.5 s
    SIDE_GO --> SIDE_TO_RED : after 4 s
    SIDE_TO_RED --> ALL_RED_2 : after 1.5 s
    ALL_RED_2 --> PED_GO : after 1.5 s [pedRequested]
    ALL_RED_2 --> MAIN_GO : after 1.5 s [no request]
    PED_GO --> PED_CLEAR : after 3.5 s
    PED_CLEAR --> ALL_RED_3 : after 2 s
    ALL_RED_3 --> MAIN_GO : after 1.5 s

    MAIN_GO : <b>MAIN_GO</b><br/>Main green, side red, ped red
    MAIN_TO_RED : <b>MAIN_TO_RED</b><br/>Main yellow, side red, ped red
    ALL_RED_1 : <b>ALL_RED_1</b><br/>All red
    SIDE_GO : <b>SIDE_GO</b><br/>Main red, side green, ped red
    SIDE_TO_RED : <b>SIDE_TO_RED</b><br/>Main red, side yellow, ped red
    ALL_RED_2 : <b>ALL_RED_2</b><br/>All red
    PED_GO : <b>PED_GO</b><br/>Cars red, ped green
    PED_GO : entry / pedRequested = false
    PED_CLEAR : <b>PED_CLEAR</b><br/>Cars red, ped green blinking 2 Hz
    ALL_RED_3 : <b>ALL_RED_3</b><br/>All red

```

---

## 3. Sequence Diagram (One Cycle with a Crossing Request)

```mermaid
sequenceDiagram
    actor P as Pedestrian
    participant B as Button (pin 10)
    participant A as Arduino
    participant V as Car lights
    participant L as Ped light

    Note over A,V: MAIN_GO, then MAIN_TO_RED, ALL_RED_1
    A->>V: Side green (SIDE_GO)
    P->>B: Press
    B->>A: HIGH for at least 50 ms
    A->>A: pedRequested = true
    A->>V: Side yellow (SIDE_TO_RED)
    A->>V: All red (ALL_RED_2)
    A->>L: Green 3.5 s (PED_GO)
    A->>A: pedRequested = false
    A->>L: Blink 2 s (PED_CLEAR)
    A->>L: Red (ALL_RED_3)
    A->>V: Main green (MAIN_GO)
```
