// Ultrasonic sensor pins (4-pin HC-SR04)
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// Traffic speed indicator LEDs
const int GREEN_LED_PIN   = 2;  // Safe speed (< 20 cm/s)
const int YELLOW_LED_PIN  = 3;  // Close to limit (20 - 30 cm/s)
const int RED_LED_PIN     = 4;  // Too fast (> 30 cm/s)

// Pedestrian signal LEDs
const int PED_RED_PIN     = 5;  // Pedestrian red light (when speed > 30 cm/s)
const int PED_GREEN_PIN   = 6;  // Pedestrian green light

// Sampling interval and moving average settings (last 5 readings)
const unsigned long SAMPLE_INTERVAL_MS = 100;
const int WINDOW_SIZE = 5;

float distSamples[WINDOW_SIZE];
int sampleIndex = 0;
int sampleCount = 0;

bool hasPrevMeasurement = false;
float prevFilteredDistCm = 0.0;
unsigned long prevTimeMs = 0;
unsigned long lastSampleTimeMs = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout of 30000 us (~500 cm max) to prevent blocking
  long durationUs = pulseIn(ECHO_PIN, HIGH, 30000);
  if (durationUs == 0) {
    return -1.0;
  }

  // Speed of sound ~ 0.0343 cm/us, divided by 2 for round trip
  return (durationUs * 0.0343f) / 2.0f;
}

float addAndGetAverage(float newVal) {
  distSamples[sampleIndex] = newVal;
  sampleIndex = (sampleIndex + 1) % WINDOW_SIZE;
  if (sampleCount < WINDOW_SIZE) {
    sampleCount++;
  }

  float sum = 0.0;
  for (int i = 0; i < sampleCount; i++) {
    sum += distSamples[i];
  }
  return sum / sampleCount;
}

void updateLights(float speedCmPerSec) {
  // Turn all LEDs off first
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(PED_RED_PIN, LOW);
  digitalWrite(PED_GREEN_PIN, LOW);

  if (speedCmPerSec < 20.0f) {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(PED_GREEN_PIN, HIGH);
  } else if (speedCmPerSec <= 30.0f) {
    digitalWrite(YELLOW_LED_PIN, HIGH);
    digitalWrite(PED_GREEN_PIN, HIGH);
  } else {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(PED_RED_PIN, HIGH);  // Red LED on -> pedestrian light stays red
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(PED_RED_PIN, OUTPUT);
  pinMode(PED_GREEN_PIN, OUTPUT);
}

void loop() {
  unsigned long nowMs = millis();

  if (nowMs - lastSampleTimeMs >= SAMPLE_INTERVAL_MS) {
    lastSampleTimeMs = nowMs;

    float rawDistCm = readDistanceCm();
    if (rawDistCm < 0) {
      Serial.println("Out of range / No echo");
      return;
    }

    float avgDistCm = addAndGetAverage(rawDistCm);
    float speedCmPerSec = 0.0;

    if (hasPrevMeasurement && nowMs > prevTimeMs) {
      // Formula: speed = (d1 - d2) / (t2 - t1)
      float d1 = prevFilteredDistCm;
      float d2 = avgDistCm;
      float dtSec = (nowMs - prevTimeMs) / 1000.0f;

      speedCmPerSec = abs((d1 - d2) / dtSec);
    }

    prevFilteredDistCm = avgDistCm;
    prevTimeMs = nowMs;
    hasPrevMeasurement = true;

    updateLights(speedCmPerSec);

    Serial.print("Distance (avg cm): ");
    Serial.print(avgDistCm, 2);
    Serial.print(" | Speed (cm/s): ");
    Serial.print(speedCmPerSec, 2);
    Serial.print(" | Pedestrian Light: ");
    Serial.println(speedCmPerSec > 30.0f ? "RED" : "GREEN");
  }
}
