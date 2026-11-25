# Task 6 – Pedestrian & Car Traffic Light

## Description

This task controls a car traffic light and a pedestrian traffic light using two Arduino Uno boards connected in a **master/slave** arrangement over a serial (UART) link. The circuit was built and simulated in Tinkercad.

- **Pedestrian Arduino (master):** reads the push button, runs all the timing, drives the pedestrian LEDs and sends the current case number to the car Arduino.
- **Car Arduino (slave):** receives the case number and turns on the matching car light.

The pedestrian board is the master because it is the one with the input (the button). Communication is one-way: master TX is connected to slave RX, and the grounds are common.

## Pin Connections

| Board | Pin | Connected to |
|---|---|---|
| Pedestrian (master) | 5 | Pedestrian green LED |
| Pedestrian (master) | 6 | Pedestrian red LED |
| Pedestrian (master) | 13 | Push button |
| Pedestrian (master) | 1 (TX) | Car Arduino RX |
| Car (slave) | 2 | Car red LED |
| Car (slave) | 3 | Car yellow LED |
| Car (slave) | 4 | Car green LED |
| Car (slave) | 0 (RX) | Pedestrian Arduino TX |

## Logic

The master works as a state machine with five cases. After each case change it sends the case number (`1` to `5`) to the slave, which shows the matching car light.

| Case | Car light | Pedestrian light | Duration | Next case |
|---|---|---|---|---|
| 1 | Green | Red | 10 s | 2 (or 5 if the button is pressed) |
| 2 | Yellow | Red | 5 s | 3 |
| 3 | Red | Green | 10 s | 4 |
| 4 | Yellow | Green blinking | 5 s | 1 |
| 5 | Green blinking | Red | 2 s | 2 |

- **Normal cycle:** 1 → 2 → 3 → 4 → 1
- **Button cycle:** 1 → 5 → 2 → 3 → 4 → 1

```mermaid
stateDiagram-v2
    [*] --> Case1
    Case1 --> Case2: 10 s elapsed
    Case1 --> Case5: button pressed
    Case5 --> Case2: 2 s elapsed
    Case2 --> Case3: 5 s elapsed
    Case3 --> Case4: 10 s elapsed
    Case4 --> Case1: 5 s elapsed
```

### Design decisions

- In case 2 the pedestrian red stays **solid**, because the pedestrians are already stopped and a blinking red could be misread as a signal to go.
- In case 4 the pedestrian green **blinks** to warn that the crossing time is ending.
- In case 5 the car green blinks for 2 s to warn the drivers before the yellow starts.

### Button

- The button is checked only during case 1.
- It is accepted in the first 8 seconds of the car green and ignored in the last 2 seconds.
- It is debounced, and only a new press counts.
- A valid press switches the system to case 5.

## Files

* [`src/PEDESTRIAN_ARDUINO_MASTER.ino`](src/PEDESTRIAN_ARDUINO_MASTER.ino) – master sketch (pedestrian board)
* [`src/CAR_ARDUINO_SLAVE.ino`](src/CAR_ARDUINO_SLAVE.ino) – slave sketch (car board)
* [`uml.md`](uml.md) – Diagrams (class diagram-state diagram-sequence diagram)

## Photos and videos for simulation and the hardware
* [`Assets/TInkercad_Master&Slave.png`](Assets/TInkercad_Master&Slave.png) – Tinkercad simulation
* [`Assets/Task6_hardware.MOV`](Assets/Task6_hardware.MOV) – Hardware video
