// Simon Says - Wiring Test: instructions are in ../README.md

const int LED_PINS[4]    = {  2,   3,     4,      5 };   // red, green, yellow, blue
const int BUTTON_PINS[4] = {  6,   7,     8,      9 };
const int PIEZO_PIN = 10;
const int TONES[4] = { 262, 330, 392, 523 };

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }
  for (int i = 0; i < 4; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    tone(PIEZO_PIN, TONES[i]);
    delay(400);
    digitalWrite(LED_PINS[i], LOW);
    noTone(PIEZO_PIN);
  }
}

void loop() {
  bool anyPressed = false;
  for (int i = 0; i < 4; i++) {
    bool pressed = digitalRead(BUTTON_PINS[i]) == LOW;
    digitalWrite(LED_PINS[i], pressed ? HIGH : LOW);
    if (pressed) {
      tone(PIEZO_PIN, TONES[i]);
      anyPressed = true;
    }
  }
  if (!anyPressed) noTone(PIEZO_PIN);
  delay(10);
}
