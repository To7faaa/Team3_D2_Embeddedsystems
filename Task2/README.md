# Task 2: Traffic light with pedestrian crossing

The car traffic light of Task 1 is extended by a pedestrian light (red and green)
and a pedestrian request button. The behaviour is modelled in UML (class, state
machine and sequence diagram), implemented with the switch-case pattern on an
Arduino Uno and simulated in Tinkercad Circuits.

1 time unit = 1 second.

## Requirements and where they are solved

| Requirement from the task sheet | Solution | Where |
|---|---|---|
| Personal realization of Task 1 uploaded to git | Car light with timing | [`../Task1`](../Task1/) |
| Extend the car traffic light by a pedestrian light | Red and green pedestrian LED | circuit, `PedestrianLight` class |
| Button for the pedestrian; pressed: pedestrian light switches to green as fast as possible | Press is latched; cars leave green after the 10 s minimum, 5 s yellow, then pedestrian green | `CAR_GREEN` guard in the state machine |
| Pedestrian signal is red if the car signal is green | `CAR_GREEN` and `CAR_YELLOW` set the pedestrian light to red | state table below, test rule R1 |
| Pedestrian green means car light is red | `PED_GREEN` and `PED_BLINK` set the car light to red | state table below, test rule R2 |
| Car green at least 10 and yellow 5 time units | `CAR_GREEN_MIN_MS = 10000`, `CAR_YELLOW_MS = 5000` | sketch constants, test rule R3 |
| Model first: extend the class diagram | `TrafficLightController`, `CarLight`, `PedestrianLight`, `PushButton`, `State` | [`diagrams/class_diagram.png`](diagrams/class_diagram.png) |
| Sequence diagram of a pedestrian pressing the button including the switching of the lights | Full cycle from press to cars green again | [`diagrams/sequence_diagram.png`](diagrams/sequence_diagram.png) |
| Update the state machine model | Five states with entry actions and time events | [`diagrams/state_machine.png`](diagrams/state_machine.png) |
| Map the state machine to Arduino code with the switch-case pattern | `enum State` and `switch (state)` in `loop()` | [`src/traffic_light_pedestrian`](src/traffic_light_pedestrian/traffic_light_pedestrian.ino) |
| Extend the Tinkercad simulation by a pedestrian button | Button on pin 13 with pull-down resistor | [`assets/tinkercad_circuit.png`](assets/tinkercad_circuit.png) |
| Green and red light for the pedestrian light | LEDs on pins 5 and 6 | circuit |

## Repository contents

```
Task2/
├── README.md
├── src/traffic_light_pedestrian/traffic_light_pedestrian.ino
├── diagrams/
│   ├── class_diagram.png
│   ├── state_machine.png
│   ├── sequence_diagram.png
│   └── source/            Graphviz and Python sources of the diagrams
├── test/host_simulation.cpp
└── assets/tinkercad_circuit.png
```

## Behaviour

The cars stay green until a pedestrian has pressed the button. The press is
remembered (latched), so it is never lost, even if it happens while the lights are
changing. Then the following cycle runs:

| State | Car light | Pedestrian light | Leaves the state when |
|---|---|---|---|
| `CAR_GREEN` | green | red | at least 10 s have passed **and** a press is stored |
| `CAR_YELLOW` | yellow | red | 5 s have passed |
| `PED_GREEN` | red | green | 10 s have passed |
| `PED_BLINK` | red | green, blinking every 500 ms | 3 s have passed |
| `CAR_PREPARE` | red + yellow | red | 2 s have passed |

After `CAR_PREPARE` the system returns to `CAR_GREEN`. A press while pedestrians are
crossing (`PED_GREEN`, `PED_BLINK`) is ignored, because the request is already served.

The fastest possible pedestrian green is therefore 15 s after the cars turned green
(10 s minimum green + 5 s yellow). If the button is pressed later, the yellow phase
starts immediately and the pedestrian light is green 5 s after the press.

## Hardware

| Part | Arduino pin | Notes |
|---|---|---|
| Car red LED | D2 | series resistor |
| Car yellow LED | D3 | series resistor |
| Car green LED | D4 | series resistor |
| Pedestrian red LED | D5 | series resistor |
| Pedestrian green LED | D6 | series resistor |
| Pushbutton | D13 | one side to 5 V, other side to D13 and via a resistor to GND (pull-down, pressed = `HIGH`) |

LED order on the breadboard from left to right: pedestrian green, pedestrian red,
car green, car yellow, car red.

### Series resistor calculation

`R = (V_supply - V_f) / I_f` with V_supply = 5 V (Arduino output), V_f ≈ 2.0 V (red),
2.1 V (yellow), 2.2 V (green) and a chosen LED current I_f = 15 mA (Arduino pins
should stay below 20 mA).

| LED | Calculated R | Chosen R (E12) | Resulting current | Power in resistor |
|---|---|---|---|---|
| Red | 200 Ω | 220 Ω | 13.6 mA | 41 mW |
| Yellow | 193 Ω | 220 Ω | 13.2 mA | 38 mW |
| Green | 187 Ω | 220 Ω | 12.7 mA | 36 mW |

A 0.25 W resistor is sufficient. At most three LEDs are on at the same time
(`CAR_PREPARE`: car red, car yellow, pedestrian red), about 40 mA in total, far below the
200 mA limit of the Uno.

![Tinkercad circuit](assets/tinkercad_circuit.png)

## Model

### Class diagram

![Class diagram](diagrams/class_diagram.png)

The model is mapped to the sketch as follows:

| Model element | Implementation in the sketch |
|---|---|
| `TrafficLightController` | The sketch itself: variables `state`, `stateStart`, `lastBlinkToggle`, `pedBlinkOn`, `pedRequested` and the functions `setup()`, `loop()`, `enterState()`, `readButton()`, `setLights()` |
| `CarLight` | Pins `CAR_RED_PIN`, `CAR_YELLOW_PIN`, `CAR_GREEN_PIN`, written by `setLights()` |
| `PedestrianLight` | Pins `PED_RED_PIN`, `PED_GREEN_PIN`, written by `setLights()` |
| `PushButton` | Pin `BUTTON_PIN`, read with `digitalRead()` in `readButton()` |
| `State` | `enum State` |

### State machine

![State machine](diagrams/state_machine.png)

Each state has an entry action that sets all five lights at once. All transitions
are time events, except the first one, which also needs the stored request.

### Sequence diagram

![Sequence diagram](diagrams/sequence_diagram.png)

The controller polls the button in every `loop()` run. Once a press is stored and the
minimum green time is over, it drives the lights through the states shown above until the
cars have green again.

## Simulation in Tinkercad

1. Build the circuit from `assets/tinkercad_circuit.png`.
2. Open the code editor, switch to text mode and paste
   [`traffic_light_pedestrian.ino`](src/traffic_light_pedestrian/traffic_light_pedestrian.ino).
3. Start the simulation. Cars are green, pedestrians red.
4. Click the button. After the rest of the 10 s minimum green, then 5 s yellow, the
   pedestrian light turns green, the cars are red.
5. Open the Serial Monitor to follow the states:

```
State: CAR_GREEN
Event: button pressed
State: CAR_YELLOW
State: PED_GREEN
State: PED_BLINK
State: CAR_PREPARE
State: CAR_GREEN
```

## Tests

The sketch is tested without hardware: `test/host_simulation.cpp` compiles the unchanged
`.ino` against a small fake Arduino API, simulates time in 1 ms steps and checks the
rules after every step:

* R1: car green means pedestrian red
* R2: pedestrian green means car red
* R3: car green lasts at least 10 s, yellow 5 s
* no two conflicting lights on at the same time (for example car green and car red)

```
cd Task2
g++ -std=c++17 -Wall -o /tmp/host_sim test/host_simulation.cpp && /tmp/host_sim
```

| # | Scenario | Expected result |
|---|---|---|
| S1 | Nobody presses the button for 60 s | Cars stay green, no state change |
| S2 | Press at 1 s | Yellow at 10 s, pedestrian green at 15 s, cars green again at 30 s |
| S3 | Press at 12 s | Yellow immediately, pedestrian green 5 s later |
| S4 | Press in the first milliseconds | Green still lasts the full 10 s |
| S5 | Button held down permanently | All rules hold, second green again at least 10 s |
| S6 | Press during the crossing | No extra crossing is queued |
| S7 | Press while the cars get red + yellow | Request is kept, served after the 10 s minimum green |

All scenarios pass. Deliberately breaking the sketch (shorter minimum green, shorter yellow,
car green together with pedestrian green) makes the tests fail, so they do detect errors.

## Changes compared to Task 1

* All pin numbers were changed (cars D2 to D4, pedestrians D5 and D6, button D13) to
  make the simulation clearer.
* `delay()` was replaced by `millis()`: the button is read all the time and the code
  never blocks.
* The state is an `enum` instead of numbers.

## Notes

* `enterState()` takes a `uint8_t` instead of `State` in the code (the model shows
  `State`). Tinkercad and the Arduino IDE generate function prototypes at the top of the
  file, before `enum State` is declared, so a `State` parameter does not compile there.
* Real hardware: use a 10 kΩ pull-down resistor for the button, otherwise a large current
  flows through a low-value resistor while the button is pressed.
* A short all-red phase (both lights red for about 1 s) could be added for extra
  safety. The task sheet asks for the fastest possible switch, so it is not included.

## Regenerating the diagrams

```
cd Task2/diagrams/source
dot -Tpng -Gdpi=170 state_machine.dot -o ../state_machine.png
dot -Tpng -Gdpi=170 class_diagram.dot -o ../class_diagram.png
python3 sequence_diagram.py        # needs matplotlib
```
