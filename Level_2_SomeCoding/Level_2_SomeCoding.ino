// Simon Says - Level 2: Some Coding. Instructions are in README.md

const int ____ = 0;   // leave this line alone

// SETTINGS
const int TONES[4] = { 262, 330, 392, 523 };   // red, green, yellow, blue
const int LOSE_TONE = 110;

const int START_SPEED = 500;
const int SPEED_STEP = 25;
const int FASTEST_SPEED = 120;

const int START_LENGTH = 1;
const int WIN_LENGTH = 10;
const unsigned long TIME_LIMIT = 5000;

// PINS
const int LED_PINS[4]    = { 2, 3, 4, 5 };   // red, green, yellow, blue
const int BUTTON_PINS[4] = { 6, 7, 8, 9 };
const int PIEZO_PIN = 10;

const int NO_BUTTON = -1;
const int MAX_LENGTH = 100;

int sequence[MAX_LENGTH];
int sequenceLength = 0;
int flashTime = START_SPEED;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }
  pinMode(PIEZO_PIN, OUTPUT);
}

void lightOn(int color) {
  digitalWrite(LED_PINS[color], ____);   // BLANK 1
  tone(PIEZO_PIN, TONES[____]);   // BLANK 2
}

void lightOff(int color) {
  digitalWrite(LED_PINS[color], LOW);
  noTone(PIEZO_PIN);
}

void flash(int color, int duration) {
  lightOn(color);
  delay(duration);
  lightOff(color);
}

int checkButtons() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(BUTTON_PINS[____]) == LOW) {   // BLANK 3
      return i;
    }
  }
  return NO_BUTTON;
}

int waitForPress() {
  unsigned long startTime = millis();
  while (millis() - startTime < TIME_LIMIT) {
    int button = checkButtons();
    if (button != NO_BUTTON) {
      lightOn(button);
      delay(50);
      while (digitalRead(BUTTON_PINS[button]) == LOW) { }
      lightOff(button);
      delay(50);
      return button;
    }
  }
  return NO_BUTTON;
}

void addStep() {
  if (sequenceLength >= MAX_LENGTH) return;
  sequence[sequenceLength] = random(____);   // BLANK 4
  sequenceLength = sequenceLength + 1;
}

void playSequence() {
  for (int i = 0; i < ____; i++) {   // BLANK 5
    flash(sequence[i], flashTime);
    delay(flashTime / 2);
  }
}

bool playerTurn() {
  for (int i = 0; i < sequenceLength; i++) {
    int button = waitForPress();
    if (button != ____) {   // BLANK 6
      return false;
    }
  }
  return true;
}

void speedUp() {
  flashTime = max(flashTime - ____, FASTEST_SPEED);   // BLANK 7
}

void gameOver() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], HIGH);
  tone(PIEZO_PIN, LOSE_TONE);
  delay(____);   // BLANK 8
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

void waitForStart() {
  while (checkButtons() == NO_BUTTON) {
    int lit = (millis() / 150) % 4;
    for (int i = 0; i < 4; i++) {
      digitalWrite(LED_PINS[i], i == lit ? HIGH : LOW);
    }
  }
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
  randomSeed(micros());
  delay(50);
  while (checkButtons() != NO_BUTTON) { }
  delay(800);
}

bool playRound() {
  addStep();
  playSequence();
  if (!playerTurn()) {
    gameOver();
    return false;
  }
  if (sequenceLength >= ____) {   // BLANK 9
    youWin();
    return false;
  }
  speedUp();
  delay(800);
  return true;
}

void playGame() {
  waitForStart();
  sequenceLength = 0;
  flashTime = START_SPEED;
  while (sequenceLength < START_LENGTH - 1) {
    addStep();
  }
  while (playRound()) { }
}

void loop() {
  playGame();
}
