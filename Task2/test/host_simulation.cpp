// Host-side test of the Task 2 Arduino sketch (no hardware needed).
//
// The sketch is compiled unchanged against a tiny fake Arduino API.
// Time is simulated in 1 ms steps; after EVERY step the safety rules
// are checked. Build and run (from the Task2 folder):
//
//   g++ -std=c++17 -Wall -o /tmp/host_sim test/host_simulation.cpp && /tmp/host_sim

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

// ---------- fake Arduino API ----------
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define F(x) x

static unsigned long g_now = 0;
static int g_pin[20] = {0};

unsigned long millis() { return g_now; }
void pinMode(uint8_t, uint8_t) {}
void digitalWrite(uint8_t pin, int v) { g_pin[pin] = v ? 1 : 0; }
int digitalRead(uint8_t pin) { return g_pin[pin]; }

struct FakeSerial {
  void begin(int) {}
  void print(const char*) {}
  void println(const char*) {}
} Serial;

// ---------- the sketch under test ----------
#include "../src/traffic_light_pedestrian/traffic_light_pedestrian.ino"

// ---------- test helpers ----------
static int failures = 0;

#define CHECK(cond, msg)                                              \
  do {                                                                \
    if (!(cond)) {                                                    \
      std::printf("  FAIL t=%lu ms: %s\n", g_now, msg);               \
      failures++;                                                     \
    }                                                                 \
  } while (0)

static bool carRed() { return g_pin[CAR_RED_PIN]; }
static bool carYellow() { return g_pin[CAR_YELLOW_PIN]; }
static bool carGreen() { return g_pin[CAR_GREEN_PIN]; }
static bool pedRed() { return g_pin[PED_RED_PIN]; }
static bool pedGreen() { return g_pin[PED_GREEN_PIN]; }

struct Change { unsigned long t; State s; };
static std::vector<Change> changes;
static State lastState;

static void resetSystem() {
  g_now = 0;
  for (int& p : g_pin) p = 0;
  pedRequested = false;
  changes.clear();
  setup();
  lastState = state;
  changes.push_back({g_now, state});
}

static void checkInvariants() {
  CHECK(!(carGreen() && pedGreen()), "car green and pedestrian green at the same time");
  if (carGreen()) CHECK(pedRed() && !pedGreen(), "R1 violated: car green but pedestrian not red");
  if (pedGreen()) CHECK(carRed() && !carGreen() && !carYellow(), "R2 violated: pedestrian green but car not red");
  CHECK(!(pedRed() && pedGreen()), "pedestrian red and green together");
  CHECK(!(carGreen() && carRed()), "car green and red together");
  CHECK(!(carGreen() && carYellow()), "car green and yellow together");
}

// Advance simulated time by ms; the button is pressed from pressFrom to pressTo (ms).
static void run(unsigned long untilMs, long pressFrom = -1, long pressTo = -1) {
  while (g_now < untilMs) {
    g_now++;
    bool pressed = pressFrom >= 0 && (long)g_now >= pressFrom && (long)g_now < pressTo;
    g_pin[BUTTON_PIN] = pressed ? 1 : 0;
    loop();
    checkInvariants();
    if (state != lastState) {
      changes.push_back({g_now, state});
      lastState = state;
    }
  }
}

static unsigned long timeOf(State s, int occurrence = 0) {
  int n = 0;
  for (auto& c : changes) {
    if (c.s == s && n++ == occurrence) return c.t;
  }
  return 0;
}
static bool entered(State s, int occurrence = 0) {
  int n = 0;
  for (auto& c : changes) if (c.s == s && n++ == occurrence) return true;
  return false;
}

static void header(const char* name) { std::printf("%s\n", name); }

int main() {
  // ---- Scenario 1: nobody presses the button ----
  header("S1  No press: cars stay green, pedestrians stay red");
  resetSystem();
  run(60000);
  CHECK(state == CAR_GREEN, "must stay in CAR_GREEN without a request");
  CHECK(changes.size() == 1, "no state change expected without a request");

  // ---- Scenario 2: press at t = 1 s (inside the minimum green) ----
  header("S2  Press at 1 s: green kept until 10 s, yellow 5 s, pedestrian green at 15 s");
  resetSystem();
  run(60000, 1000, 1200);
  CHECK(timeOf(CAR_YELLOW) == 10000, "yellow must start at exactly 10 s (R3)");
  CHECK(timeOf(PED_GREEN) - timeOf(CAR_YELLOW) == 5000, "yellow must last exactly 5 s (R3)");
  CHECK(timeOf(PED_GREEN) == 15000, "pedestrian green at 15 s (fastest legal time, R4)");
  CHECK(timeOf(PED_BLINK) - timeOf(PED_GREEN) == 10000, "steady pedestrian green 10 s");
  CHECK(timeOf(CAR_PREPARE) - timeOf(PED_BLINK) == 3000, "pedestrian blink 3 s");
  CHECK(timeOf(CAR_GREEN, 1) - timeOf(CAR_PREPARE) == 2000, "car red+yellow 2 s");
  CHECK(timeOf(CAR_GREEN, 1) == 30000, "cars green again at 30 s");
  CHECK(state == CAR_GREEN, "back in CAR_GREEN at the end, no second crossing");

  // ---- Scenario 3: press at 12 s (after the minimum green) ----
  header("S3  Press at 12 s: yellow starts immediately, pedestrian green at 17 s");
  resetSystem();
  run(40000, 12000, 12100);
  CHECK(timeOf(CAR_YELLOW) == 12001 || timeOf(CAR_YELLOW) == 12000, "yellow right after the press");
  CHECK(timeOf(PED_GREEN) - timeOf(CAR_YELLOW) == 5000, "yellow lasts 5 s");

  // ---- Scenario 4: press at t = 0 (very first millisecond) ----
  header("S4  Press at start: green still lasts the full 10 s");
  resetSystem();
  run(20000, 1, 50);
  CHECK(timeOf(CAR_YELLOW) == 10000, "green minimum of 10 s respected");

  // ---- Scenario 5: button held down the whole time ----
  header("S5  Button held permanently: rules still hold, pedestrians get a crossing");
  resetSystem();
  run(90000, 1, 90000);
  CHECK(entered(PED_GREEN, 0), "crossing happens");
  CHECK(timeOf(CAR_YELLOW, 1) - timeOf(CAR_GREEN, 1) >= 10000, "second green also lasts >= 10 s");

  // ---- Scenario 6: press while the pedestrians are crossing is ignored ----
  header("S6  Press during crossing: no extra crossing is queued");
  resetSystem();
  run(16000, 1000, 1100);          // normal request, now in PED_GREEN
  CHECK(state == PED_GREEN, "should be in PED_GREEN at 16 s");
  run(40000, 20000, 20500);        // press during the crossing
  unsigned long yellows = 0;
  for (auto& c : changes) if (c.s == CAR_YELLOW) yellows++;
  CHECK(yellows == 1, "a press during the crossing must not trigger another cycle");

  // ---- Scenario 7: press during CAR_PREPARE is remembered ----
  header("S7  Press during car red+yellow: remembered, served after the 10 s minimum green");
  resetSystem();
  run(28500, 1000, 1100);          // first crossing; CAR_PREPARE runs 28 s .. 30 s
  CHECK(state == CAR_PREPARE, "should be in CAR_PREPARE at 28.5 s");
  run(70000, 29000, 29100);        // press while preparing
  CHECK(timeOf(CAR_YELLOW, 1) - timeOf(CAR_GREEN, 1) == 10000, "second request served after exactly 10 s green");

  std::printf("\n%s (%d failure%s)\n", failures ? "TESTS FAILED" : "ALL TESTS PASSED",
              failures, failures == 1 ? "" : "s");
  return failures ? 1 : 0;
}
