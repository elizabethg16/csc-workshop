/*
  SIMON SAYS - WIRING TEST
  Upload this first. All four lights blink once in order, with a tone.
  After that, holding a button should light its own LED.

  WIRING (Arduino Nano)
             RED    GREEN   YELLOW   BLUE
    LED      D2     D3      D4       D5
    Button   D6     D7      D8       D9
    Piezo    D10

    Each LED:    Nano pin -> 220 ohm resistor -> long leg;  short leg -> GND
    Each button: one leg -> Nano pin;  DIAGONALLY opposite leg -> GND
    Piezo:       one leg (+) -> D10;  other leg -> GND
    Buttons need no resistors: the Nano's built-in ones are used (INPUT_PULLUP).
    That means a button reads LOW when pressed and HIGH when not pressed.

  PROBLEM                          TRY THIS
  LED never lights                 Flip it around. Check its resistor and GND.
  LED on without pressing          Turn that button 90 degrees.
  Button does nothing              Check its GND wire, use diagonal legs.
  Wrong LED lights                 Two wires are swapped.
  No sound                         Check the piezo is on D10 and GND.
*/

// Position in each list:     0    1      2       3
//                           RED  GREEN  YELLOW  BLUE
const int LED_PINS[4]    = {  2,   3,     4,      5 };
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
