/*
 * CAR ARDUINO = SLAVE
 * ---------------------------------------------------------------
 * - Has no timing and no input of its own.
 * - Receives the case number ('1'..'5') from the pedestrian Arduino
 *   (slave RX pin 0  <-  master TX pin 1, and connect GND to GND).
 * - Shows the matching car light:
 *     pin 2 = RED, pin 3 = YELLOW, pin 4 = GREEN
 *
 * CASES (decided by the master)
 *   '1' : car GREEN solid
 *   '2' : car YELLOW solid
 *   '3' : car RED solid
 *   '4' : car YELLOW solid
 *   '5' : car GREEN blinking (button was pressed)
 */

// ---------------------- PINS ----------------------
const int CAR_RED    = 2;
const int CAR_YELLOW = 3;
const int CAR_GREEN  = 4;

const unsigned long BLINK_HALF = 250;   // 250 on + 250 off = 500 ms blink

// Last case received from the master. Start at '3' (car RED) so the cars
// are stopped until the master tells us what to do (safe start-up).
char currentCase = '3';

// ---------------------- HELPERS ----------------------

// Set the three car LEDs at once
void setCar(bool red, bool yellow, bool green) {
  digitalWrite(CAR_RED, red);
  digitalWrite(CAR_YELLOW, yellow);
  digitalWrite(CAR_GREEN, green);
}

// Returns true when the blink is in its "ON" half-period
bool blinkOn() {
  return ((millis() / BLINK_HALF) % 2) == 0;
}

// ---------------------- SETUP ----------------------
void setup() {
  pinMode(CAR_RED, OUTPUT);
  pinMode(CAR_YELLOW, OUTPUT);
  pinMode(CAR_GREEN, OUTPUT);

  Serial.begin(9600);   // RX only (slave never sends)

  setCar(HIGH, LOW, LOW);   // start with car RED
}

// ---------------------- MAIN LOOP ----------------------
void loop() {

  // 1) Read everything that arrived; keep the newest valid case number
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c >= '1' && c <= '5') {
      currentCase = c;
    }
  }

  // 2) Show the light that belongs to the current case
  switch (currentCase) {

    case '1':                       // CASE 1: car GREEN solid
      setCar(LOW, LOW, HIGH);
      break;

    case '2':                       // CASE 2: car YELLOW solid
      setCar(LOW, HIGH, LOW);
      break;

    case '3':                       // CASE 3: car RED solid
      setCar(HIGH, LOW, LOW);
      break;

    case '4':                       // CASE 4: car YELLOW solid
      setCar(LOW, HIGH, LOW);
      break;

    case '5':                       // CASE 5: car GREEN blinking
      setCar(LOW, LOW, blinkOn());
      break;
  }
}
