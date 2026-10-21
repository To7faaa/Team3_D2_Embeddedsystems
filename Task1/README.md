# Task 1: Traffic light system

One car traffic light (red, yellow, green) controlled by an Arduino Uno with timed
state changes.

## Behaviour

| Step | Lights on | Duration |
|------|-----------|----------|
| 1 | red | 10 s |
| 2 | yellow | 5 s |
| 3 | green | 10 s |
| 4 | yellow | 5 s |

After step 4 the cycle starts again at step 1.

## Pins

| LED | Arduino pin |
|-----|-------------|
| Red | D8 |
| Yellow | D9 |
| Green | D10 |

## Files

| File | Content |
|------|---------|
| [`src/traffic_light_task1/traffic_light_task1.ino`](src/traffic_light_task1/traffic_light_task1.ino) | Arduino sketch (switch-case on a `state` variable) |
| [`assets/Tinkercad.png`](assets/Tinkercad.png) | Tinkercad circuit |
| [`assets/Uml.jpg`](assets/Uml.jpg) | State diagram |
| [`assets/traffic_light_class_diagram.png`](assets/traffic_light_class_diagram.png) | Class diagram |

## Diagrams and circuit

**Tinkercad circuit**

![Tinkercad circuit](assets/Tinkercad.png)

**State diagram**

<img src="assets/Uml.jpg" alt="State diagram" width="40%" />

**Class diagram**

![Class diagram](assets/traffic_light_class_diagram.png)

Task 2 extends this system with a pedestrian light and a request button, see
[`../Task2`](../Task2/).
