// Flood Victim Alert: buzzer ON if SOS pressed OR water detected
// Arduino UNO

const int BUTTON_PIN = 2;   // SOS button -> D2 and GND
const int BUZZER_PIN = 8;   // buzzer + -> D8, - -> GND
const int LED_PIN    = 13;  // LED via 220 ohm resistor
const int TRIG_PIN   = 9;   // HC-SR04 TRIG
const int ECHO_PIN   = 10;  // HC-SR04 ECHO

const int RISE_CM = 5;      // water must come this much closer than dry level
long baseline = 100;        // dry distance (set automatically at startup)
int waterCount = 0;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600);

  // Calibrate: average 10 valid dry readings
  delay(1000);
  long sum = 0;
  int n = 0;
  for (int i = 0; i < 20 && n < 10; i++) {
    long d = readDistanceCm();
    if (d > 1 && d < 400) { sum += d; n++; }
    delay(60);
  }
  if (n > 0) baseline = sum / n;

  Serial.print("Dry baseline: ");
  Serial.print(baseline);
  Serial.println(" cm");

  // Two short beeps = ready
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

void loop() {
  long distance = readDistanceCm();

  if (distance > 1 && distance < baseline - RISE_CM) waterCount++;
  else waterCount = 0;

  bool waterDetected = (waterCount >= 2);
  bool sosPressed = (digitalRead(BUTTON_PIN) == LOW);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" | Water: ");
  Serial.print(waterDetected);
  Serial.print(" | SOS: ");
  Serial.println(sosPressed);

  if (sosPressed) {
    // SOS: fast beeping
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    delay(150);
  } else if (waterDetected) {
    // Water: continuous
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }
  delay(50);
}
