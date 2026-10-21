// Define pins for the LEDs
const int redPin = 8;
const int yellowPin = 9;
const int greenPin = 10;

// State variable (0 = Red, 1 = Red-Yellow, 2 = Green, 3 = Yellow)
int state = 0; 

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
}

void loop() {
  switch (state) {
    case 0: // RED STATE
      digitalWrite(redPin, HIGH);
      digitalWrite(yellowPin, LOW);
      digitalWrite(greenPin, LOW);
      delay(10000); // Wait 10 seconds
      state = 1; // Transition to Red-Yellow
      break;

    case 1: // RED + YELLOW STATE
      digitalWrite(redPin, LOW);
      digitalWrite(yellowPin, HIGH);
      digitalWrite(greenPin, LOW);
      delay(5000); // Wait 5 second
      state = 2; // Transition to Green
      break;

    case 2: // GREEN STATE
      digitalWrite(redPin, LOW);
      digitalWrite(yellowPin, LOW);
      digitalWrite(greenPin, HIGH);
      delay(10000); // Wait 10 seconds before going to yellow
      state = 3; // Transition to Yellow
      break;

    case 3: // YELLOW STATE
      digitalWrite(redPin, LOW);
      digitalWrite(yellowPin, HIGH);
      digitalWrite(greenPin, LOW);
      delay(5000); // Wait 5 seconds before going to others (Red)
      state = 0; // Transition back to Red
      break;
  }
}
