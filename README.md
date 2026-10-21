# Team3_D2_Embeddedsystems

Embedded Systems Lab, Hochschule Hamm-Lippstadt. A traffic light system modelled
in UML, simulated in Tinkercad Circuits with an Arduino Uno and implemented in C++.

## Team members

* Ahmed Eltohfa
* Abdelrahman Elsabbagh
* Chiheb Draredja

## Tasks

| Task | Topic | Folder |
|------|-------|--------|
| 1 | Car traffic light (red, yellow, green) with timing | [`Task1/`](Task1/) |
| 2 | Pedestrian light and request button, switch-case state machine | [`Task2/`](Task2/) |

## Repository layout

```
.
├── README.md
├── Task1/
│   ├── README.md
│   ├── src/traffic_light_task1/traffic_light_task1.ino
│   └── assets/                  circuit screenshot and diagrams
└── Task2/
    ├── README.md                requirements, design, tests
    ├── src/traffic_light_pedestrian/traffic_light_pedestrian.ino
    ├── diagrams/                class, state machine and sequence diagram (+ source/)
    ├── test/host_simulation.cpp scenario tests that run without hardware
    └── assets/tinkercad_circuit.png
```

## How to run a sketch

1. Open [Tinkercad Circuits](https://www.tinkercad.com/circuits) and build the circuit
   shown in the task's README (or open the Arduino IDE with a real Uno).
2. Paste the `.ino` file of the task into the code editor and start the simulation.
