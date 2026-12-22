// Calibration only. Send 0 or 1 in Serial Monitor at 9600 baud.
// Hold the room lighting steady while comparing LED OFF and ON.
const int ledPin = 9;
const int sensorPin = A1;
bool lampOn = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  Serial.begin(9600);
  Serial.println("0 = LED OFF, 1 = LED ON. The D3 switch is ignored.");
}

void loop() {
  while (Serial.available() > 0) {
    char command = Serial.read();
    if (command == '0' || command == '1') {
      lampOn = (command == '1');
      digitalWrite(ledPin, lampOn ? HIGH : LOW);
      delay(300);  // Allow time for the sensor to respond.
    }
  }
  Serial.print(lampOn ? "LED ON  | A1 = " : "LED OFF | A1 = ");
  Serial.println(analogRead(sensorPin));
  delay(200);
}
