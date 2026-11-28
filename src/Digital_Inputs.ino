const int LDR_PIN = A0;              // Voltage divider midpoint from photoresistor + 10k resistor
const int LED_PIN = 7;               // 5V LED indicator with series resistor on Pin 7

const int DARK_ON_THRESHOLD = 300;   // Value that turns the LED ON in the dark
const int LIGHT_OFF_THRESHOLD = 600; // Higher value to turn the LED OFF in light

const unsigned long DEBOUNCE_MS = 300;

bool lampOn = false;
unsigned long lastChangeMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  int lightVal = analogRead(LDR_PIN);
  unsigned long now = millis();
  bool desiredState = lampOn;

  if (!lampOn && lightVal <= DARK_ON_THRESHOLD) {
    desiredState = true;
  } else if (lampOn && lightVal >= LIGHT_OFF_THRESHOLD) {
    desiredState = false;
  }

  if (desiredState != lampOn && (now - lastChangeMs >= DEBOUNCE_MS)) {
    lampOn = desiredState;
    lastChangeMs = now;
    digitalWrite(LED_PIN, lampOn ? HIGH : LOW);
  }

  Serial.print("A0: ");
  Serial.print(lightVal);
  Serial.print(" | LED Pin 7: ");
  Serial.print(lampOn ? "HIGH (ON)" : "LOW (OFF)");
  Serial.print(" | Lamp: ");
  Serial.println(lampOn ? "ON" : "OFF");

  delay(200);
}
