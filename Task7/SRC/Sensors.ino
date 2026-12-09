const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int IR_PIN   = 7;

const int RED_LED_PIN   = 5;
const int GREEN_LED_PIN = 4;

// Ultrasonic detection threshold in centimeters
const long DETECT_DISTANCE_CM = 30;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);

  Serial.println("=== Sensors + Red/Green LEDs Ready ===");
}

long readUltrasonicCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return duration * 0.0343 / 2;
}

void loop() {
  long distanceCm = readUltrasonicCm();
  int irState = digitalRead(IR_PIN);

  bool ultrasonicDetected = (distanceCm > 0 && distanceCm <= DETECT_DISTANCE_CM);
  bool irDetected = (irState == LOW);
  bool anythingDetected = ultrasonicDetected || irDetected;

  if (anythingDetected) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
  } else {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
  }

  Serial.print("Ultrasonic: ");
  if (distanceCm < 0) {
    Serial.print("NO ECHO");
  } else {
    Serial.print(distanceCm);
    Serial.print(" cm");
  }

  Serial.print(" | IR: ");
  Serial.print(irDetected ? "DETECTED" : "CLEAR");

  Serial.print(" | Status: ");
  Serial.println(anythingDetected ? "RED (DETECTED)" : "GREEN (CLEAR)");

  delay(200);
}
