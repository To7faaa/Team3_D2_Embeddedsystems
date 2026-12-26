# Traffic Light Junction with Pedestrian Crossing

## Description

This task uses one Arduino Uno to control a junction with a main road, a side road and a pedestrian crossing. Two of the traffic lights (D1 and D2) belong to the main road and work together, D3 belongs to the side road, and a push button requests the pedestrian crossing.

The main goal is to understand how a state machine with `millis()` can control timed signals while still reading a button, without using `delay()`.

![Animated junction showing the traffic lights and the pedestrian crossing](Assets/T_intersection_Animation.svg)

## Pin Connections

| Arduino pin | Connected to |
|---|---|
| GND | LED grounds and button pull-down resistor |
| 5V | Push button |
| 2 | Main yellow LED (D1 + D2) |
| 3 | Main green LED (D1 + D2) |
| 4 | Side red LED (D3) |
| 5 | Side yellow LED (D3) |
| 6 | Side green LED (D3) |
| 7 | Pedestrian red LED |
| 8 | Pedestrian green LED |
| 9 | Main red LED (D1 + D2) |
| 10 | Push button (external pull-down to GND) |

## How It Works

### 1. State Machine

The junction moves through nine states, each with a fixed duration. The time in the current state is measured with `millis()`.

### 2. Button

The button is debounced for 50 ms. A press is remembered and served after the side road has finished. Presses during the pedestrian green and blinking phases are ignored.

### 3. Safety

All lights are red for 1.5 s between conflicting directions. The code also blocks conflicting green lights before writing to the pins.

## Logic

| State | Main | Side | Pedestrian | Duration |
|---|---|---|---|---|
| `MAIN_GO` | Green | Red | Red | 5 s |
| `MAIN_TO_RED` | Yellow | Red | Red | 1.5 s |
| `ALL_RED_1` | Red | Red | Red | 1.5 s |
| `SIDE_GO` | Red | Green | Red | 4 s |
| `SIDE_TO_RED` | Red | Yellow | Red | 1.5 s |
| `ALL_RED_2` | Red | Red | Red | 1.5 s |
| `PED_GO` | Red | Red | Green | 3.5 s |
| `PED_CLEAR` | Red | Red | Blinking green | 2 s |
| `ALL_RED_3` | Red | Red | Red | 1.5 s |

Without a button press, `ALL_RED_2` goes straight back to `MAIN_GO` and the three pedestrian states are skipped.

## Simulation

![Tinkercad circuit](Assets/TinkerCad_Last_Task.png)

## Files

- [`SRC/T-intersection.ino`](SRC/T-intersection.ino) – Arduino sketch
- [`uml.md`](uml.md) – UML diagrams (class, state machine and sequence)
