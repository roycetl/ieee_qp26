#include <Servo.h>

// ── Pin definitions ──────────────────────────────────────────────
const int TRIG_PIN  = 9;
const int ECHO_PIN  = 10;
const int SERVO_PIN = 8;

// ── Tunable constants ────────────────────────────────────────────
const float TRIGGER_DISTANCE_CM = 5.0;   // Hand must be within this distance
const int   REQUIRED_DETECTIONS = 3;     // Number of times hand must appear
const unsigned long DETECTION_WINDOW_MS = 3000; // All 3 detections must happen within this window
const unsigned long DEBOUNCE_MS         = 400;  // Min gap between detections (avoids re-counting same hand)
const unsigned long RESET_DELAY_MS      = 2000; // How long servo stays at 180° before resetting

Servo myServo;

// ── State ────────────────────────────────────────────────────────
int  detectionCount    = 0;
bool handPresent       = false;          // Tracks whether hand is currently "in"
bool servoTriggered    = false;
unsigned long firstDetectionTime = 0;
unsigned long lastDetectionTime  = 0;

// ── Helpers ──────────────────────────────────────────────────────

/** Fires the ultrasonic pulse and returns distance in cm. */
float getDistanceCM() {
  // Ensure trig is low before pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // 10 µs HIGH pulse triggers measurement
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // pulseIn returns travel time in µs (timeout after 30 ms → ~500 cm max)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return 999.0;        // No echo → treat as "far away"

  // Speed of sound ≈ 343 m/s → 0.0343 cm/µs; divide by 2 for one-way
  return (duration * 0.0343) / 2.0;
}

// ── Setup ────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(0);   // Start at 0°

  Serial.println("=============================");
  Serial.println("  HAND TRIGGER SERVO READY  ");
  Serial.println("  Pass hand 3x within 5 cm  ");
  Serial.println("=============================");
}

// ── Loop ─────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();
  float distance    = getDistanceCM();

  // ── If servo was already triggered, wait then reset ────────────
  if (servoTriggered) {
    if (now - lastDetectionTime >= RESET_DELAY_MS) {
      myServo.write(0);
      servoTriggered    = false;
      detectionCount    = 0;
      handPresent       = false;
      Serial.println("-----------------------------");
      Serial.println("  Servo reset to 0 deg.");
      Serial.println("  Ready for next sequence.");
      Serial.println("-----------------------------");
    }
    delay(50);
    return;
  }

  // ── Detection window expired → reset count ────────────────────
  if (detectionCount > 0 && (now - firstDetectionTime > DETECTION_WINDOW_MS)) {
    Serial.println("!! Window expired — count reset. Start over.");
    detectionCount = 0;
    handPresent    = false;
  }

  // ── Hand entered range ────────────────────────────────────────
  if (distance <= TRIGGER_DISTANCE_CM) {
    if (!handPresent) {                          // Leading edge — new detection
      if (now - lastDetectionTime >= DEBOUNCE_MS) {
        handPresent = true;
        detectionCount++;
        lastDetectionTime = now;

        if (detectionCount == 1) firstDetectionTime = now;  // Start window

        Serial.print(">>> PASS ");
        Serial.print(detectionCount);
        Serial.print(" of ");
        Serial.print(REQUIRED_DETECTIONS);
        Serial.print("  (");
        Serial.print(distance);
        Serial.println(" cm)");

        // ── All 3 detections received ─────────────────────────
        if (detectionCount >= REQUIRED_DETECTIONS) {
          Serial.println("=============================");
          Serial.println("  ALL PASSES COMPLETE!");
          Serial.println("  Servo rotating to 180 deg");
          Serial.println("=============================");
          myServo.write(180);
          servoTriggered    = true;
          lastDetectionTime = now;   // Reuse for reset timer
        }
      }
    }
    // else: hand still present, do nothing (wait for it to leave)
  } else {
    // Hand left range → allow next detection to register
    handPresent = false;
  }

  delay(50);   // ~20 readings/sec; adjust as needed
}
