/*
 * Traffic light with pedestrian crossing (Task 2)
 * Embedded Systems Lab - Hochschule Hamm-Lippstadt
 * Team 3
 *
 * Extends the car traffic light of Task 1 by a pedestrian light
 * (red / green) and a pedestrian request button.
 *
 * Safety rules guaranteed by the state machine:
 *   R1  Car green        -> pedestrian light is red.
 *   R2  Pedestrian green -> car light is red.
 *   R3  Car green lasts at least 10 time units, car yellow 5 time units.
 *   R4  A button press switches the pedestrian light to green as fast
 *       as R1-R3 allow (remaining minimum green + 5 time units yellow).
 *
 * 1 time unit = 1 second.
 *
 * Implementation: switch-case pattern, non-blocking (millis(), no delay()).
 * State machine model: see Task2/diagrams/state_machine.png
 */

// ---------- Pin assignment ----------
const uint8_t CAR_RED_PIN    = 2;
const uint8_t CAR_YELLOW_PIN = 3;
const uint8_t CAR_GREEN_PIN  = 4;
const uint8_t PED_RED_PIN    = 5;
const uint8_t PED_GREEN_PIN  = 6;
const uint8_t BUTTON_PIN     = 13;  // pull-down: HIGH = pressed

// ---------- Timing in milliseconds ----------
const unsigned long CAR_GREEN_MIN_MS = 10000UL;  // minimum car green
const unsigned long CAR_YELLOW_MS    = 5000UL;   // car yellow
const unsigned long PED_GREEN_MS     = 10000UL;  // steady pedestrian green
const unsigned long PED_BLINK_MS     = 3000UL;   // pedestrian green blinking
const unsigned long BLINK_HALF_MS    = 500UL;    // half period of a blink
const unsigned long CAR_PREPARE_MS   = 2000UL;   // car red + yellow

// ---------- States ----------
enum State {
  CAR_GREEN,    // cars go, pedestrians wait
  CAR_YELLOW,   // cars prepare to stop
  PED_GREEN,    // pedestrians cross, cars stopped
  PED_BLINK,    // pedestrian green blinks (warning), cars stopped
  CAR_PREPARE   // car red + yellow, pedestrians stopped
};

const char* const STATE_NAMES[] = {
  "CAR_GREEN", "CAR_YELLOW", "PED_GREEN", "PED_BLINK", "CAR_PREPARE"
};

// ---------- Variables ----------
State state = CAR_GREEN;
unsigned long stateStart = 0;      // time at which the current state was entered
unsigned long lastBlinkToggle = 0; // used in PED_BLINK
bool pedBlinkOn = true;            // current level of the blinking green LED
bool pedRequested = false;         // pedestrian pressed the button (latched)

// Sets all five lights in one place so that no illegal combination
// can be produced by accident.
void setLights(bool carRed, bool carYellow, bool carGreen,
               bool pedRed, bool pedGreen) {
  digitalWrite(CAR_RED_PIN, carRed);
  digitalWrite(CAR_YELLOW_PIN, carYellow);
  digitalWrite(CAR_GREEN_PIN, carGreen);
  digitalWrite(PED_RED_PIN, pedRed);
  digitalWrite(PED_GREEN_PIN, pedGreen);
}

// Entry actions: executed exactly once when a state is entered.
// The parameter is a uint8_t on purpose: the Arduino/Tinkercad preprocessor
// generates function prototypes at the top of the file, before the enum State
// exists, so a parameter of type State would not compile there.
void enterState(uint8_t next) {
  state = (State)next;
  stateStart = millis();

  switch (state) {
    case CAR_GREEN:
      setLights(LOW, LOW, HIGH, HIGH, LOW);
      break;
    case CAR_YELLOW:
      setLights(LOW, HIGH, LOW, HIGH, LOW);
      break;
    case PED_GREEN:
      pedRequested = false;  // request is being served now
      setLights(HIGH, LOW, LOW, LOW, HIGH);
      break;
    case PED_BLINK:
      pedBlinkOn = true;
      lastBlinkToggle = stateStart;
      setLights(HIGH, LOW, LOW, LOW, HIGH);
      break;
    case CAR_PREPARE:
      setLights(HIGH, HIGH, LOW, HIGH, LOW);
      break;
  }

  Serial.print(F("State: "));
  Serial.println(STATE_NAMES[state]);
}

// Event: pedestrian button. A press is remembered until it is served.
// While pedestrians are already crossing, a press is not needed.
void readButton() {
  if (digitalRead(BUTTON_PIN) == HIGH && state != PED_GREEN && state != PED_BLINK) {
    if (!pedRequested) {
      Serial.println(F("Event: button pressed"));
    }
    pedRequested = true;
  }
}

void setup() {
  pinMode(CAR_RED_PIN, OUTPUT);
  pinMode(CAR_YELLOW_PIN, OUTPUT);
  pinMode(CAR_GREEN_PIN, OUTPUT);
  pinMode(PED_RED_PIN, OUTPUT);
  pinMode(PED_GREEN_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);

  Serial.begin(9600);
  enterState(CAR_GREEN);  // initial state
}

void loop() {
  readButton();
  unsigned long elapsed = millis() - stateStart;

  switch (state) {
    case CAR_GREEN:
      // stay green for at least 10 s; leave only if a pedestrian is waiting
      if (elapsed >= CAR_GREEN_MIN_MS && pedRequested) {
        enterState(CAR_YELLOW);
      }
      break;

    case CAR_YELLOW:
      if (elapsed >= CAR_YELLOW_MS) {
        enterState(PED_GREEN);
      }
      break;

    case PED_GREEN:
      if (elapsed >= PED_GREEN_MS) {
        enterState(PED_BLINK);
      }
      break;

    case PED_BLINK:
      if (millis() - lastBlinkToggle >= BLINK_HALF_MS) {
        lastBlinkToggle = millis();
        pedBlinkOn = !pedBlinkOn;
        digitalWrite(PED_GREEN_PIN, pedBlinkOn);
      }
      if (elapsed >= PED_BLINK_MS) {
        enterState(CAR_PREPARE);
      }
      break;

    case CAR_PREPARE:
      if (elapsed >= CAR_PREPARE_MS) {
        enterState(CAR_GREEN);
      }
      break;
  }
}
