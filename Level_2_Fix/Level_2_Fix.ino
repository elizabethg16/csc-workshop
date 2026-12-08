/*
  SIMON SAYS - LEVEL 2: FIX
  This game runs, but five things are broken. Search for "FIX" and repair them
  in order. Upload after each one to see (or hear) the difference.

    FIX 1  The lights make no sound
    FIX 2  The pattern is always red
    FIX 3  Only the first color of the pattern is shown
    FIX 4  You can't lose by pressing the wrong button
    FIX 5  The game never speeds up

  Then change the SETTINGS to make it your own.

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
*/

// ---------- SETTINGS: change these! ----------------------------------

// TONES: the note for each color, in hertz. Bigger = higher.
//   C4 262   D4 294   E4 330   F4 349   G4 392   A4 440   B4 494   C5 523
const int TONES[4] = { 262, 330, 392, 523 };   // red, green, yellow, blue
const int LOSE_TONE = 110;

// SPEED: how long each flash lasts, in milliseconds. Smaller = faster.
const int START_SPEED = 500;    // speed of the first round
const int SPEED_STEP = 25;      // how much faster each round gets (0 = never)
const int FASTEST_SPEED = 120;  // it never gets faster than this

// DIFFICULTY
const int START_LENGTH = 1;     // colors in the first round
const int WIN_LENGTH = 10;      // reach this many colors to win (up to 100)
const unsigned long TIME_LIMIT = 5000;   // milliseconds allowed per press

// Easy:    START_SPEED 800, SPEED_STEP 0,  WIN_LENGTH 6,  TIME_LIMIT 10000
// Extreme: START_SPEED 300, SPEED_STEP 40, START_LENGTH 3, WIN_LENGTH 20,
//          TIME_LIMIT 1500
// ---------------------------------------------------------------------

// Position in each list:     0    1      2       3
//                           RED  GREEN  YELLOW  BLUE
const int LED_PINS[4]    = {  2,   3,     4,      5 };
const int BUTTON_PINS[4] = {  6,   7,     8,      9 };
const int PIEZO_PIN = 10;

const int NO_BUTTON = -1;
const int MAX_LENGTH = 100;

int sequence[MAX_LENGTH];   // the secret pattern, as numbers 0-3
int sequenceLength = 0;     // how long the pattern is so far
int flashTime = START_SPEED;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }
  pinMode(PIEZO_PIN, OUTPUT);
}

// Turn one light and its tone on.
void lightOn(int color) {
  digitalWrite(LED_PINS[color], HIGH);
  // FIX 1: play this color's tone.
  //   To play a sound:         tone(pin, note);
  //   The pin is               PIEZO_PIN
  //   This color's note is     TONES[color]

}

// Turn one light and the sound off.
void lightOff(int color) {
  digitalWrite(LED_PINS[color], LOW);
  noTone(PIEZO_PIN);
}

// Flash one light for a number of milliseconds.
void flash(int color, int duration) {
  lightOn(color);
  delay(duration);
  lightOff(color);
}

// Which button is down right now? Gives 0-3, or NO_BUTTON.
int checkButtons() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(BUTTON_PINS[i]) == LOW) {
      return i;
    }
  }
  return NO_BUTTON;
}

// Wait for a press and release. Gives 0-3, or NO_BUTTON if time runs out.
int waitForPress() {
  unsigned long startTime = millis();
  while (millis() - startTime < TIME_LIMIT) {
    int button = checkButtons();
    if (button != NO_BUTTON) {
      lightOn(button);
      delay(50);                                       // ignore button "bounce"
      while (digitalRead(BUTTON_PINS[button]) == LOW) { }  // wait for release
      lightOff(button);
      delay(50);
      return button;
    }
  }
  return NO_BUTTON;
}

// Add one color to the end of the pattern.
void addStep() {
  if (sequenceLength >= MAX_LENGTH) return;
  // FIX 2: pick a random color instead of always 0 (red).
  //   random(6) gives a number from 0 to 5. We need 0 to 3.
  sequence[sequenceLength] = 0;

  sequenceLength = sequenceLength + 1;
}

// Show the whole pattern.
void playSequence() {
  // FIX 3: this shows only the first color. Put these two lines in a loop.
  //   for (int i = 0; i < HOW_MANY; i++) { ... }
  //   What should HOW_MANY be? What should the 0 in sequence[0] become?
  flash(sequence[0], flashTime);
  delay(flashTime / 2);
}

// The player copies the pattern. true = all correct, false = mistake.
bool playerTurn() {
  for (int i = 0; i < sequenceLength; i++) {
    int button = waitForPress();
    if (button == NO_BUTTON) {
      return false;         // too slow!
    }
    // FIX 4: if the button is not the same as sequence[i], return false.
    //   "Not the same as" is written !=
    //   Use the "too slow" check above as an example.

  }
  return true;
}

// Make the next round faster.
void speedUp() {
  // FIX 5: make flashTime smaller by SPEED_STEP...
  //   Example: score = score - 1;

  // ...but never faster than the limit (this part is done for you).
  if (flashTime < FASTEST_SPEED) {
    flashTime = FASTEST_SPEED;
  }
}

// Chase the lights until someone presses a button.
void waitForStart() {
  while (checkButtons() == NO_BUTTON) {
    int lit = (millis() / 150) % 4;
    for (int i = 0; i < 4; i++) {
      digitalWrite(LED_PINS[i], i == lit ? HIGH : LOW);
    }
  }
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
  randomSeed(micros());     // the moment you press makes each game different
  delay(50);
  while (checkButtons() != NO_BUTTON) { }   // wait for release
  delay(800);
}

void gameOver() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], HIGH);
  tone(PIEZO_PIN, LOSE_TONE);
  delay(1000);
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
  noTone(PIEZO_PIN);
  delay(500);
}

void youWin() {
  for (int i = 0; i < 12; i++) {
    flash(i % 4, 90);
  }
  delay(500);
}

void loop() {
  waitForStart();

  // Set up a new game.
  sequenceLength = 0;
  flashTime = START_SPEED;
  while (sequenceLength < START_LENGTH - 1) {
    addStep();
  }

  // Play rounds until someone loses or wins.
  while (true) {
    addStep();
    playSequence();

    if (!playerTurn()) {
      gameOver();
      return;               // back to the top of loop()
    }
    if (sequenceLength >= WIN_LENGTH) {
      youWin();
      return;
    }

    speedUp();
    delay(800);
  }
}
