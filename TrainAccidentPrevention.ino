/*
 * Train Accident Prevention (model scale)
 * An ultrasonic sensor at the front of a model train watches the track.
 * Far obstacle: run. Near: slow down. Very near or sensor fault: stop.
 */

// Pins
const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int ENA_PIN    = 5;   // motor speed (PWM) on L298N
const int IN1_PIN    = 7;
const int IN2_PIN    = 8;
const int RED_LED    = 2;
const int YELLOW_LED = 3;
const int GREEN_LED  = 4;
const int BUZZER_PIN = 6;   // active buzzer

// Settings (tune these for your model)
const int STOP_CM    = 15;
const int SLOW_CM    = 35;
const int MARGIN_CM  = 5;   // extra gap needed before speeding up again
const int FULL_SPEED = 200; // 0-255
const int SLOW_SPEED = 120;
const int SAFE_COUNT = 5;   // safe readings needed before speeding up

enum State { CLEAR, CAUTION, STOPPED };
State state = STOPPED;      // start stopped until the track is confirmed safe
int safeReadings = 0;

// One distance reading in cm. Returns -1 if the sensor gives no echo.
long readDistanceOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 50000UL);
  if (duration == 0) return -1;
  return duration / 58;     // microseconds to cm
}

// Median of three readings, to ignore single noisy values
long readDistance() {
  long r[3];
  for (int i = 0; i < 3; i++) {
    r[i] = readDistanceOnce();
    delay(60);
  }
  long low  = min(r[0], min(r[1], r[2]));
  long high = max(r[0], max(r[1], r[2]));
  return r[0] + r[1] + r[2] - low - high;
}

// Which state this distance calls for
State classify(long cm) {
  if (cm < 0) return STOPPED;   // fail-safe
  int stopLimit = STOP_CM + (state == STOPPED ? MARGIN_CM : 0);
  int slowLimit = SLOW_CM + (state != CLEAR ? MARGIN_CM : 0);
  if (cm <= stopLimit) return STOPPED;
  if (cm <= slowLimit) return CAUTION;
  return CLEAR;
}

void applyState() {
  int speed = 0;
  if (state == CLEAR)   speed = FULL_SPEED;
  if (state == CAUTION) speed = SLOW_SPEED;

  digitalWrite(IN1_PIN, speed > 0 ? HIGH : LOW);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(ENA_PIN, speed);

  digitalWrite(GREEN_LED,  state == CLEAR   ? HIGH : LOW);
  digitalWrite(YELLOW_LED, state == CAUTION ? HIGH : LOW);
  digitalWrite(RED_LED,    state == STOPPED ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, state == STOPPED ? HIGH : LOW);
}

void setup() {
  const int outputs[] = {TRIG_PIN, ENA_PIN, IN1_PIN, IN2_PIN,
                         RED_LED, YELLOW_LED, GREEN_LED, BUZZER_PIN};
  for (int pin : outputs) pinMode(pin, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);
  applyState();
}

void loop() {
  long cm = readDistance();
  State target = classify(cm);

  if (target > state) {          // more dangerous: react immediately
    state = target;
    safeReadings = 0;
  } else if (target < state) {   // safer: wait for repeated confirmation
    if (++safeReadings >= SAFE_COUNT) {
      state = target;
      safeReadings = 0;
    }
  } else {
    safeReadings = 0;
  }

  applyState();

  Serial.print("Distance: ");
  if (cm < 0) Serial.print("SENSOR FAULT");
  else { Serial.print(cm); Serial.print(" cm"); }
  Serial.print(" | State: ");
  Serial.println(state == CLEAR ? "CLEAR" : state == CAUTION ? "CAUTION" : "STOPPED");
}
