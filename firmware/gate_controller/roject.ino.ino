#include <Servo.h>

Servo gateServo;

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;

unsigned long lastMeasureTime = 0;
unsigned long lastDetectTime = 0;
const unsigned long MEASURE_INTERVAL = 80; // опрос датчика каждые 80 мс
const unsigned long HOLD_DELAY = 2000;     // задержка закрытия 2 сек

bool isOpen = false;

long getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  gateServo.attach(SERVO_PIN);
  gateServo.write(0);
}

void loop() {
  unsigned long now = millis();

  if (now - lastMeasureTime >= MEASURE_INTERVAL) {
    lastMeasureTime = now;
    long dist = getDistanceCm();
    Serial.println(dist);

    if (dist < 15) {
      lastDetectTime = now;
      if (!isOpen) {
        gateServo.write(90);
        isOpen = true;
      }
    } else if (isOpen && (now - lastDetectTime >= HOLD_DELAY)) {
      gateServo.write(0);
      isOpen = false;
    }
  }
}