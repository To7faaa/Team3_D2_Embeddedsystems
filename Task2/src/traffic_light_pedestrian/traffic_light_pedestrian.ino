// Define Pins based on your breadboard layout
const int carRed = 2;
const int carYellow = 3;
const int carGreen = 4;
const int pedRed = 5;
const int pedGreen = 6;
const int buttonPin = 13;

void setup() {
  // Set LED pins as outputs
  pinMode(carRed, OUTPUT);
  pinMode(carYellow, OUTPUT);
  pinMode(carGreen, OUTPUT);
  pinMode(pedRed, OUTPUT);
  pinMode(pedGreen, OUTPUT);
  
  // Set button pin as input
  pinMode(buttonPin, INPUT);
}

void loop() {
  // --- STATE 1: Cars GO (Green), Pedestrians STOP (Red) ---
  digitalWrite(carGreen, HIGH);
  digitalWrite(carYellow, LOW);
  digitalWrite(carRed, LOW);
  
  digitalWrite(pedGreen, LOW);
  digitalWrite(pedRed, HIGH);

  // Monitor the button during the 10-second green window
  unsigned long startTime = millis();
  bool buttonPressed = false;
  
  while (millis() - startTime < 10000) {
    if (digitalRead(buttonPin) == HIGH) {
      buttonPressed = true;
      break; // Exit the full green duration early!
    }
  }

  // Handle transition based on whether the button was pressed
  if (buttonPressed) {
    // Quick warning blink on the green light
    for (int i = 0; i < 2; i++) {
      digitalWrite(carGreen, LOW);
      delay(500);
      digitalWrite(carGreen, HIGH);
      delay(500);
    }
    
    // Quick 2-second yellow transition because button was pressed
    digitalWrite(carGreen, LOW);
    digitalWrite(carYellow, HIGH);
    delay(2000); 
  } else {
    // Normal 5-second yellow transition if no button was pressed
    digitalWrite(carGreen, LOW);
    digitalWrite(carYellow, HIGH);
    delay(5000); 
  }

  // --- STATE 3: Cars STOP (Red), Pedestrians CROSS (Green for 10 seconds) ---
  digitalWrite(carYellow, LOW);
  digitalWrite(carRed, HIGH);
  
  digitalWrite(pedRed, LOW);
  digitalWrite(pedGreen, HIGH);
  delay(10000); // 10 seconds pedestrian crossing time

  // --- STATE 4: Pedestrian Warning (Blinking) & Car Preparation ---
  // Pedestrian green blinks to warn them time is running out
  for (int i = 0; i < 3; i++) {
    digitalWrite(pedGreen, LOW);
    delay(500);
    digitalWrite(pedGreen, HIGH);
    delay(500);
  }
  
  // Turn pedestrian light back to RED
  digitalWrite(pedGreen, LOW);
  digitalWrite(pedRed, HIGH);

  // Transition cars: Turn OFF Red first, then turn ON ONLY Yellow
  digitalWrite(carRed, LOW);     // Turn off the red car light
  digitalWrite(carYellow, HIGH); // Turn on ONLY the yellow car light
  delay(2000);                   // 2-second warning for cars to get ready
  
  // Turn off yellow before looping back to Green
  digitalWrite(carYellow, LOW);  
}
