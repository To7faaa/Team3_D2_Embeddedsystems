/*
 * PEDESTRIAN ARDUINO = MASTER
 * ---------------------------------------------------------------
 * - Owns the whole cycle and all the timing.
 * - Reads the push button (pin 13).
 * - Drives the pedestrian LEDs (pin 5 green, pin 6 red).
 * - Sends the current case number to the car Arduino over serial
 *   (master TX pin 1  ->  slave RX pin 0, and connect GND to GND).
 *
 * CASES
 *   1 : car GREEN          | ped RED solid    | 10 s (button checked here)
 *   2 : car YELLOW         | ped RED solid    |  5 s
 *   3 : car RED            | ped GREEN solid  | 10 s
 *   4 : car YELLOW         | ped GREEN blink  |  5 s
 *   5 : car GREEN blink    | ped RED solid    |  2 s  (only after button)
 *
 * Normal flow : 1 -> 2 -> 3 -> 4 -> 1 ...
 * Button flow : 1 -> 5 -> 2 -> 3 -> 4 -> 1 ...
 */

// ---------------------- PINS ----------------------
const int PED_GREEN = 5;
const int PED_RED   = 6;
const int BUTTON    = 13;

// Button wiring: one leg to 5V, the other leg to pin 13, and a pull-down
// resistor from pin 13 to GND (pressed = HIGH).
// If your button goes between pin 13 and GND with no resistor instead,
// change BUTTON_MODE to INPUT_PULLUP and BUTTON_PRESSED_LEVEL to LOW.
const int BUTTON_MODE          = INPUT;
const int BUTTON_PRESSED_LEVEL = HIGH;

// ---------------------- TIMES (milliseconds) ----------------------
const unsigned long CAR_GREEN_TIME   = 10000;  // case 1
const unsigned long YELLOW_TIME      = 5000;   // case 2 and case 4
const unsigned long CAR_RED_TIME     = 10000;  // case 3
const unsigned long GREEN_BLINK_TIME = 2000;   // case 5
const unsigned long BLINK_HALF       = 250;    // 250 on + 250 off = 500 ms blink

// Button is ignored during the LAST part of case 1.
// Example: 2000 -> button accepted from 0 s to 8 s, ignored from 8 s to 10 s.
// (If you meant something else, just change this number.)
const unsigned long BUTTON_IGNORE_LAST = 2000;

const unsigned long DEBOUNCE_TIME = 50;    // button must be stable for 50 ms
const unsigned long RESEND_TIME   = 1000;  // repeat current case every 1 s

// ---------------------- STATES ----------------------
enum State {
  CASE_1_CAR_GREEN = 1,
  CASE_2_CAR_YELLOW_BEFORE_RED,   // = 2
  CASE_3_CAR_RED,                 // = 3
  CASE_4_CAR_YELLOW_BEFORE_GREEN, // = 4
  CASE_5_CAR_GREEN_BLINK          // = 5
};

State currentState = CASE_1_CAR_GREEN;
unsigned long stateStartTime = 0;   // when we entered the current case
unsigned long lastSendTime   = 0;   // last time we sent the case to the slave

// Button debounce variables
bool lastButtonReading = false;   // raw reading from the last loop
bool stableButtonPressed = false; // debounced state (true = held down)
bool buttonEvent = false;         // true = a NEW press happened (used by case 1)
unsigned long lastButtonChange = 0;

// ---------------------- HELPERS ----------------------

// Send the current case number as a character ('1'..'5') to the car Arduino
void sendState() {
  Serial.write('0' + (int)currentState);
  lastSendTime = millis();
}

// Pedestrian lights: red and green on/off
void setPedestrian(bool red, bool green) {
  digitalWrite(PED_RED, red);
  digitalWrite(PED_GREEN, green);
}

// Returns true when the blink is in its "ON" half-period
bool blinkOn() {
  return ((millis() / BLINK_HALF) % 2) == 0;
}

// Called every loop. Debounces the button and sets buttonEvent = true
// only at the moment of a NEW press (released -> pressed).
// A button that is simply held down does not create new events.
void updateButton() {
  bool reading = (digitalRead(BUTTON) == BUTTON_PRESSED_LEVEL);
  if (reading != lastButtonReading) {
    lastButtonReading = reading;
    lastButtonChange = millis();
  }
  if (millis() - lastButtonChange >= DEBOUNCE_TIME && reading != stableButtonPressed) {
    stableButtonPressed = reading;
    if (stableButtonPressed) {
      buttonEvent = true;   // new press detected
    }
  }
}

// Move to a new case: remember the start time and tell the car Arduino
// (takes an int instead of "State" because the Arduino build step puts the
//  function prototype at the top of the file, before the enum is defined)
void changeState(int newState) {
  currentState = (State)newState;
  stateStartTime = millis();
  buttonEvent = false;   // forget any press made before this case started
  sendState();
}

// ---------------------- SETUP ----------------------
void setup() {
  pinMode(PED_GREEN, OUTPUT);
  pinMode(PED_RED, OUTPUT);
  pinMode(BUTTON, BUTTON_MODE);

  Serial.begin(9600);   // TX only (master never receives)

  changeState(CASE_1_CAR_GREEN);   // start the cycle at case 1
}

// ---------------------- MAIN LOOP ----------------------
void loop() {
  updateButton();                                     // read the button every loop
  unsigned long elapsed = millis() - stateStartTime;  // time spent in this case

  switch (currentState) {

    // ===== CASE 1: car GREEN, pedestrian RED solid, 10 s =====
    case CASE_1_CAR_GREEN:
      setPedestrian(HIGH, LOW);   // pedestrian red ON, green OFF

      // The button is checked ONLY here, and only before the last
      // BUTTON_IGNORE_LAST milliseconds of the green time.
      if (elapsed < CAR_GREEN_TIME - BUTTON_IGNORE_LAST && buttonEvent) {
        changeState(CASE_5_CAR_GREEN_BLINK);   // button -> car green blinks 2 s
      }
      else if (elapsed >= CAR_GREEN_TIME) {
        changeState(CASE_2_CAR_YELLOW_BEFORE_RED);  // time is over
      }
      break;

    // ===== CASE 5: car GREEN blinking, pedestrian RED solid, 2 s =====
    // (only reached after a button press in case 1; the slave does the blinking)
    case CASE_5_CAR_GREEN_BLINK:
      setPedestrian(HIGH, LOW);
      if (elapsed >= GREEN_BLINK_TIME) {
        changeState(CASE_2_CAR_YELLOW_BEFORE_RED);
      }
      break;

    // ===== CASE 2: car YELLOW, pedestrian RED solid (safer), 5 s =====
    case CASE_2_CAR_YELLOW_BEFORE_RED:
      setPedestrian(HIGH, LOW);
      if (elapsed >= YELLOW_TIME) {
        changeState(CASE_3_CAR_RED);
      }
      break;

    // ===== CASE 3: car RED, pedestrian GREEN solid, 10 s =====
    case CASE_3_CAR_RED:
      setPedestrian(LOW, HIGH);   // pedestrian green ON, red OFF
      if (elapsed >= CAR_RED_TIME) {
        changeState(CASE_4_CAR_YELLOW_BEFORE_GREEN);
      }
      break;

    // ===== CASE 4: car YELLOW, pedestrian GREEN blinking, 5 s =====
    case CASE_4_CAR_YELLOW_BEFORE_GREEN:
      setPedestrian(LOW, blinkOn());   // red OFF, green blinks
      if (elapsed >= YELLOW_TIME) {
        changeState(CASE_1_CAR_GREEN);   // back to the start
      }
      break;
  }

  // Repeat the current case every second. This way the car Arduino
  // gets the right state even if it was powered on later or missed a byte.
  if (millis() - lastSendTime >= RESEND_TIME) {
    sendState();
  }
}
