// Classic Nano | USB power | Serial Monitor at 9600 baud
// The three tests are independent. Send L, S or A to select one.
const byte LED_PIN = 9;
const byte SWITCH_PIN = 3;
const byte SENSOR_PIN = A1;
char mode = 'L';
bool ledOn = false;
unsigned long lastBlink = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("L = blink D9, S = switch D3, A = sensor A1");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'L' || c == 'S' || c == 'A') {
      mode = c;
      ledOn = false;
      digitalWrite(LED_PIN, LOW);
      lastBlink = millis();
    }
  }

  if (mode == 'L') {
    // Blink regardless of ambient light or switch position.
    if (millis() - lastBlink >= 1000UL) {
      lastBlink = millis();
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.println(ledOn ? "D9 HIGH" : "D9 LOW");
    }
  } else if (mode == 'S') {
    // Test the switch even if the external LED is wired incorrectly.
    Serial.println(digitalRead(SWITCH_PIN) == LOW
      ? "D3 LOW - grounded" : "D3 HIGH - open");
  } else {
    // Keep the lamp off and show the raw reading in either direction.
    Serial.print("A1 = ");
    Serial.println(analogRead(SENSOR_PIN));
  }
  delay(200);
}
