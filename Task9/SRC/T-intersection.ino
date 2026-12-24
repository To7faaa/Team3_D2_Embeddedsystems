// Main road (d1 and d2 tied together)
const int MAIN_RED    = 9;
const int MAIN_YELLOW = 2;
const int MAIN_GREEN  = 3;

// Side road (d3)
const int SIDE_RED    = 4;
const int SIDE_YELLOW = 5;
const int SIDE_GREEN  = 6;

// Pedestrian light
const int PED_RED     = 7;
const int PED_GREEN   = 8;

// Button (external pull-down to GND, button switches pin 10 to 5V)
const int BTN_PIN     = 10;

enum State {
  MAIN_GO,          // Main green, side red, ped red
  MAIN_TO_RED,      // Main yellow, side red, ped red
  ALL_RED_1,        // All red (buffer before side road)
  SIDE_GO,          // Main red, side green, ped red
  SIDE_TO_RED,      // Main red, side yellow, ped red
  ALL_RED_2,        // All red (buffer before ped or main)
  PED_GO,           // Main red, side red, ped green solid
  PED_CLEAR,        // Main red, side red, ped green blinking (clearance)
  ALL_RED_3         // All red + ped red solid (final buffer before main)
};

void applyOutputs(bool mainR, bool mainY, bool mainG,
                  bool sideR, bool sideY, bool sideG,
                  bool pedR,  bool pedG);
void enterState(State nextState);

State currentState = MAIN_GO;
unsigned long stateStartMs = 0;
unsigned long lastBlinkMs  = 0;
bool pedBlinkOn = false;

bool pedRequested = false;
bool lastBtnReading = LOW;
unsigned long lastDebounceMs = 0;

const unsigned long MAIN_GO_MS     = 5000;
const unsigned long YELLOW_MS      = 1500;
const unsigned long ALL_RED_MS     = 1500;
const unsigned long SIDE_GO_MS     = 4000;
const unsigned long PED_GO_MS      = 3500;
const unsigned long PED_CLEAR_MS   = 2000;
const unsigned long BLINK_HALF_MS  = 250;   // 2 Hz blink (250 ms on / 250 ms off)
const unsigned long DEBOUNCE_MS    = 50;

void applyOutputs(bool mainR, bool mainY, bool mainG,
                  bool sideR, bool sideY, bool sideG,
                  bool pedR,  bool pedG) {
  // Hard safety interlocks
  if (mainG || mainY) {
    sideG = false;
    sideY = false;
    sideR = true;
    pedG  = false;
    pedR  = true;
  }
  if (sideG || sideY) {
    mainG = false;
    mainY = false;
    mainR = true;
    pedG  = false;
    pedR  = true;
  }
  if (pedG) {
    mainG = false;
    mainY = false;
    mainR = true;
    sideG = false;
    sideY = false;
    sideR = true;
  }

  digitalWrite(MAIN_RED,    mainR ? HIGH : LOW);
  digitalWrite(MAIN_YELLOW, mainY ? HIGH : LOW);
  digitalWrite(MAIN_GREEN,  mainG ? HIGH : LOW);

  digitalWrite(SIDE_RED,    sideR ? HIGH : LOW);
  digitalWrite(SIDE_YELLOW, sideY ? HIGH : LOW);
  digitalWrite(SIDE_GREEN,  sideG ? HIGH : LOW);

  digitalWrite(PED_RED,     pedR  ? HIGH : LOW);
  digitalWrite(PED_GREEN,   pedG  ? HIGH : LOW);
}

void enterState(State nextState) {
  currentState = nextState;
  stateStartMs = millis();

  switch (currentState) {
    case MAIN_GO:
      applyOutputs(false, false, true,   true,  false, false,  true,  false);
      break;
    case MAIN_TO_RED:
      applyOutputs(false, true,  false,  true,  false, false,  true,  false);
      break;
    case ALL_RED_1:
      applyOutputs(true,  false, false,  true,  false, false,  true,  false);
      break;
    case SIDE_GO:
      applyOutputs(true,  false, false,  false, false, true,   true,  false);
      break;
    case SIDE_TO_RED:
      applyOutputs(true,  false, false,  false, true,  false,  true,  false);
      break;
    case ALL_RED_2:
      applyOutputs(true,  false, false,  true,  false, false,  true,  false);
      break;
    case PED_GO:
      applyOutputs(true,  false, false,  true,  false, false,  false, true);
      pedRequested = false;
      break;
    case PED_CLEAR:
      pedBlinkOn = true;
      lastBlinkMs = millis();
      applyOutputs(true,  false, false,  true,  false, false,  false, true);
      break;
    case ALL_RED_3:
      applyOutputs(true,  false, false,  true,  false, false,  true,  false);
      break;
  }
}

void readDebouncedButton(unsigned long now) {
  bool reading = (digitalRead(BTN_PIN) == HIGH);

  if (reading != lastBtnReading) {
    lastDebounceMs = now;
    lastBtnReading = reading;
  }

  if ((now - lastDebounceMs) >= DEBOUNCE_MS) {
    // Only queue a future crossing if we are NOT already serving pedestrians
    if (reading && currentState != PED_GO && currentState != PED_CLEAR) {
      pedRequested = true;
    }
  }
}

void setup() {
  pinMode(MAIN_RED, OUTPUT);
  pinMode(MAIN_YELLOW, OUTPUT);
  pinMode(MAIN_GREEN, OUTPUT);

  pinMode(SIDE_RED, OUTPUT);
  pinMode(SIDE_YELLOW, OUTPUT);
  pinMode(SIDE_GREEN, OUTPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(BTN_PIN, INPUT);

  enterState(MAIN_GO);
}

void loop() {
  unsigned long now = millis();
  readDebouncedButton(now);

  unsigned long elapsed = now - stateStartMs;

  switch (currentState) {
    case MAIN_GO:
      if (elapsed >= MAIN_GO_MS) enterState(MAIN_TO_RED);
      break;

    case MAIN_TO_RED:
      if (elapsed >= YELLOW_MS) enterState(ALL_RED_1);
      break;

    case ALL_RED_1:
      if (elapsed >= ALL_RED_MS) enterState(SIDE_GO);
      break;

    case SIDE_GO:
      if (elapsed >= SIDE_GO_MS) enterState(SIDE_TO_RED);
      break;

    case SIDE_TO_RED:
      if (elapsed >= YELLOW_MS) enterState(ALL_RED_2);
      break;

    case ALL_RED_2:
      if (elapsed >= ALL_RED_MS) {
        if (pedRequested) {
          enterState(PED_GO);
        } else {
          enterState(MAIN_GO);
        }
      }
      break;

    case PED_GO:
      if (elapsed >= PED_GO_MS) enterState(PED_CLEAR);
      break;

    case PED_CLEAR:
      if (now - lastBlinkMs >= BLINK_HALF_MS) {
        lastBlinkMs = now;
        pedBlinkOn = !pedBlinkOn;
        applyOutputs(true, false, false, true, false, false, false, pedBlinkOn);
      }
      if (elapsed >= PED_CLEAR_MS) enterState(ALL_RED_3);
      break;

    case ALL_RED_3:
      if (elapsed >= ALL_RED_MS) enterState(MAIN_GO);
      break;
  }
}
