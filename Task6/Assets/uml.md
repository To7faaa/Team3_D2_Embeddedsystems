# Task 6 – UML Diagrams

UML documentation for the pedestrian and car traffic light system (two Arduino Uno boards in a master/slave arrangement over UART).

> The Arduino sketches are written in a procedural style. In the class diagram each board is modeled as a class: the global variables of the sketch are its attributes and its functions are its operations.

---

## 1. Class Diagram

```mermaid
classDiagram
    direction LR

    class State {
        <<enumeration>>
        CASE_1_CAR_GREEN
        CASE_2_CAR_YELLOW_BEFORE_RED
        CASE_3_CAR_RED
        CASE_4_CAR_YELLOW_BEFORE_GREEN
        CASE_5_CAR_GREEN_BLINK
    }

    class PedestrianController {
        <<Master>>
        -State currentState
        -unsigned long stateStartTime
        -unsigned long lastSendTime
        -bool buttonEvent
        -bool stableButtonPressed
        +setup() void
        +loop() void
        -changeState(int newState) void
        -sendState() void
        -setPedestrian(bool red, bool green) void
        -blinkOn() bool
        -updateButton() void
    }

    class CarController {
        <<Slave>>
        -char currentCase
        +setup() void
        +loop() void
        -setCar(bool red, bool yellow, bool green) void
        -blinkOn() bool
    }

    class PushButton {
        <<Input>>
        -int pin = 13
        -unsigned long debounceTime = 50 ms
        -activeLevel = HIGH
    }

    class PedestrianLight {
        <<Output>>
        -int greenPin = 5
        -int redPin = 6
    }

    class CarLight {
        <<Output>>
        -int redPin = 2
        -int yellowPin = 3
        -int greenPin = 4
    }

    PedestrianController --> State : uses
    PedestrianController "1" --> "1" PushButton : reads
    PedestrianController "1" --> "1" PedestrianLight : drives
    CarController "1" --> "1" CarLight : drives
    PedestrianController "1" --> "1" CarController : sends case number 1 to 5 (UART, one way)
```

---

## 2. State Machine Diagram (Master)

```mermaid
stateDiagram-v2
    [*] --> Case1

    Case1 : Case 1 - Car GREEN, Pedestrian RED
    Case1 : entry / send 1
    Case1 : duration 10 s, button checked

    Case2 : Case 2 - Car YELLOW, Pedestrian RED
    Case2 : entry / send 2
    Case2 : duration 5 s

    Case3 : Case 3 - Car RED, Pedestrian GREEN
    Case3 : entry / send 3
    Case3 : duration 10 s

    Case4 : Case 4 - Car YELLOW, Pedestrian GREEN blinking
    Case4 : entry / send 4
    Case4 : duration 5 s

    Case5 : Case 5 - Car GREEN blinking, Pedestrian RED
    Case5 : entry / send 5
    Case5 : duration 2 s

    Case1 --> Case2 : 10 s elapsed
    Case1 --> Case5 : new button press in first 8 s
    Case5 --> Case2 : 2 s elapsed
    Case2 --> Case3 : 5 s elapsed
    Case3 --> Case4 : 10 s elapsed
    Case4 --> Case1 : 5 s elapsed
```

---

## 3. Sequence Diagram (Button Press Scenario)

The button is pressed during the car green phase. The master moves to case 5 and then continues through the normal cycle.

```mermaid
sequenceDiagram
    actor Pedestrian
    participant Button as PushButton
    participant Master as PedestrianController (Master)
    participant PedLight as PedestrianLight
    participant Slave as CarController (Slave)
    participant CarLight as CarLight

    Note over Master,Slave: Case 1 - Car GREEN, Pedestrian RED (10 s)
    Master->>Slave: send 1
    Slave->>CarLight: green ON
    Master->>PedLight: red ON

    Pedestrian->>Button: press (within first 8 s of case 1)
    Button->>Master: new press detected (debounced)

    Note over Master,Slave: Case 5 - Car GREEN blinking, Pedestrian RED (2 s)
    Master->>Slave: send 5
    Slave->>CarLight: green blinking
    Master->>PedLight: red ON

    Note over Master,Slave: Case 2 - Car YELLOW, Pedestrian RED (5 s)
    Master->>Slave: send 2
    Slave->>CarLight: yellow ON
    Master->>PedLight: red ON

    Note over Master,Slave: Case 3 - Car RED, Pedestrian GREEN (10 s)
    Master->>Slave: send 3
    Slave->>CarLight: red ON
    Master->>PedLight: green ON

    Note over Master,Slave: Case 4 - Car YELLOW, Pedestrian GREEN blinking (5 s)
    Master->>Slave: send 4
    Slave->>CarLight: yellow ON
    Master->>PedLight: green blinking

    Note over Master,Slave: Back to Case 1
    Master->>Slave: send 1
    Slave->>CarLight: green ON
    Master->>PedLight: red ON
```

---

## Files

- `pedestrian_master.ino` – master sketch (pedestrian board)
- `car_slave.ino` – slave sketch (car board)
- `README.md` – task description
