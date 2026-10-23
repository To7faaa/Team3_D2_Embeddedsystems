# Task 1: Traffic light for cars

Our first traffic light: three LEDs (red, yellow, green) on an Arduino Uno that switch on a
fixed timer. We built it in Tinkercad Circuits.

## How it works

The sketch keeps a `state` variable and goes through four states in a circle:

| State | Light | Time |
|-------|-------|------|
| 0 | red | 10 s |
| 1 | yellow | 5 s |
| 2 | green | 10 s |
| 3 | yellow | 5 s |

After state 3 it goes back to state 0.

| LED | Arduino pin |
|-----|-------------|
| Red | 8 |
| Yellow | 9 |
| Green | 10 |

## Circuit

![Tinkercad simulation](assets/tinkercad_simulation.png)

## Diagrams

**State diagram**

<img src="assets/state_diagram.jpg" alt="State diagram" width="40%" />

**Class diagram**

![Class diagram](assets/traffic_light_class_diagram.png)

## Files

```
Task1/
├── README.md
├── src/traffic_light_task1/traffic_light_task1.ino
└── assets/
    ├── tinkercad_simulation.png
    ├── state_diagram.jpg
    └── traffic_light_class_diagram.png
```

Task 2 builds on this one and adds a pedestrian light and a button, see [`../Task2`](../Task2/).
