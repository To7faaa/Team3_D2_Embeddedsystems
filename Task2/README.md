# Task 2: Traffic light with a pedestrian crossing

In Task 1 we built a traffic light for cars. For Task 2 we added a pedestrian light
(one red and one green LED) and a push button for the pedestrian. We built the circuit in
Tinkercad Circuits with an Arduino Uno, wrote the sketch, and then described the finished
program with three UML diagrams: a class diagram, a state machine and a sequence diagram.

## How the program works

Normally the cars have green and the pedestrians have red. While the car light is green, the
sketch reads the button on pin 13 over and over for up to 10 seconds. Then the crossing
sequence runs:

| Step | What happens | Car light | Pedestrian light | Time |
|------|--------------|-----------|------------------|------|
| 1 | Cars go, the button is watched | green | red | until the button is pressed, at most 10 s |
| 2a | Button was pressed: the green light blinks twice | green blinking | red | 2 s |
| 2b | Short warning | yellow | red | 2 s |
| 2 | No press for 10 s: normal warning (instead of 2a and 2b) | yellow | red | 5 s |
| 3 | Pedestrians cross | red | green | 10 s |
| 4 | Pedestrians are warned | red | green, blinking 3 times | 3 s |
| 5 | Cars get ready | yellow | red | 2 s |

After step 5 the sketch starts again with step 1. A full round takes 30 seconds when nobody
presses the button. If the button is pressed, the green phase ends early, so the round is
shorter (for example 22 seconds when the button is pressed after 3 seconds).

Some things that are good to know about the code:

* The pedestrian phase (steps 3 to 5) runs in every round, also when nobody pressed the
  button. Pressing the button only shortens the time the pedestrians have to wait.
* The button is only read during step 1. A press during the other steps is not noticed,
  because the sketch waits with `delay()` there.
* Car red and pedestrian green are on together in steps 3 and 4. Car green and pedestrian
  green are never on at the same time.

## Circuit

![Tinkercad simulation](assets/tinkercad_simulation.png)

| Part | Arduino pin |
|------|-------------|
| Car red LED | 2 |
| Car yellow LED | 3 |
| Car green LED | 4 |
| Pedestrian red LED | 5 |
| Pedestrian green LED | 6 |
| Push button | 13 |

Every LED has its own series resistor (1 kΩ in our circuit). The button is connected to 5 V and
pin 13 has a resistor to ground, so the pin reads `LOW` normally and `HIGH` while the button
is pressed. On the breadboard the LEDs are, from left to right: pedestrian green, pedestrian
red, car green, car yellow, car red.

We changed all pin numbers compared to Task 1 to make the simulation easier to read.

## Diagrams

All diagrams describe the sketch in
[`src/traffic_light_pedestrian`](src/traffic_light_pedestrian/traffic_light_pedestrian.ino)
as it is. We checked the timings in the state machine against a simulated run of the code.

### Class diagram

![Class diagram](diagrams/class_diagram.png)

The sketch has no classes of its own, so `TrafficLightSystem` stands for the sketch with its six
pin constants and the two functions `setup()` and `loop()`. The car light, the pedestrian light
and the push button are the parts of the circuit that the sketch controls.

### State machine

![State machine](diagrams/state_machine.png)

Every state is one block of `loop()`. The two yellow states are separate because they last
different times: 2 seconds after a button press and 5 seconds otherwise.

### Sequence diagram

![Sequence diagram](diagrams/sequence_diagram.png)

This shows one complete round when a pedestrian presses the button: the button is read in a
loop, the press ends the green phase, the car and pedestrian lights are switched step by step
and the sketch finally returns to the start. The coloured boxes on the middle lifeline are the
states of the state machine.

## Try it yourself

1. Open [Tinkercad Circuits](https://www.tinkercad.com/circuits) and build the circuit from the
   screenshot above, or open the Arduino IDE with an Uno.
2. Copy the contents of
   [`traffic_light_pedestrian.ino`](src/traffic_light_pedestrian/traffic_light_pedestrian.ino)
   into the code editor.
3. Start the simulation. The car light is green and the pedestrian light is red.
4. Click the push button and watch the lights change.

## What is in this folder

```
Task2/
├── README.md
├── src/traffic_light_pedestrian/traffic_light_pedestrian.ino   the sketch
├── assets/tinkercad_simulation.png                             screenshot of the circuit
└── diagrams/
    ├── class_diagram.png
    ├── state_machine.png
    ├── sequence_diagram.png
    └── source/                                                 files the diagrams are made from
```

The diagram sources are a Graphviz file for each of the two first diagrams and a small Python
script for the sequence diagram. To draw them again:

```
cd diagrams/source
dot -Tpng -Gdpi=170 state_machine.dot -o ../state_machine.png
dot -Tpng -Gdpi=170 class_diagram.dot -o ../class_diagram.png
python3 sequence_diagram.py
```
