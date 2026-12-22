// Automatic night light for the classic Arduino Nano.
// D9 drives the white LED through 220 ohms. A1 reads the module's AO.
// D3 is HIGH when open and LOW when the switch connects it to GND.
const int ledPin = 9;
const int lightSensorPin = A1;
const int switchPin = 3;

// Larger readings mean darker surroundings on my module.
// Tune both limits with Calibrate.ino and the cover fitted.
const int DARK_THRESHOLD = 560;   // Turn on above 560
const int LIGHT_THRESHOLD = 400;  // Turn off below 400

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(switchPin, INPUT_PULLUP);
  digitalWrite(ledPin, LOW);
  Serial.begin(9600);
}

void loop() {
  // Grounding D3 forces the LED on without changing the automatic state.
  if (digitalRead(switchPin) == LOW) {
    digitalWrite(ledPin, HIGH);
    delay(200);
    return;
  }

  int lightValue = analogRead(lightSensorPin);

  // Retain the last automatic state between samples.
  // Static keeps the last automatic decision between calls to loop().
  static bool ledState = false;

  if (lightValue > DARK_THRESHOLD) {
    // Dark
    ledState = true;
    digitalWrite(ledPin, HIGH);
    Serial.print(lightValue);
    Serial.println(" -> ON");
  }
  else if (lightValue < LIGHT_THRESHOLD) {
    // Bright
    ledState = false;
    digitalWrite(ledPin, LOW);
    Serial.print(lightValue);
    Serial.println(" -> OFF");
  }
  else {
    // From 400 through 560, including both endpoints, keep the last state.
    digitalWrite(ledPin, ledState ? HIGH : LOW);
    Serial.print(lightValue);
    Serial.println(ledState ? " -> hold ON" : " -> hold OFF");
  }

  delay(200);
}
