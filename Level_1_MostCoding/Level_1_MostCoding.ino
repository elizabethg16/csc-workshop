// Simon Says - Level 1: Most Coding. Instructions are in README.md

const int STEP = 1;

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
    // STEP 2: YOUR CODE

  }
  pinMode(PIEZO_PIN, OUTPUT);
}

void lightOn(int color) {
  // STEP 1: YOUR CODE

}

void lightOff(int color) {
  // STEP 1: YOUR CODE

}

void flash(int color, int duration) {
  lightOn(color);
  delay(duration);
  lightOff(color);
}

int checkButtons() {
  // STEP 2: YOUR CODE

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
  // STEP 3: YOUR CODE

}

void playSequence() {
  // STEP 3: YOUR CODE

}

bool playerTurn() {
  // STEP 4: YOUR CODE

  return true;
}

void speedUp() {
  // STEP 5: YOUR CODE

}

void gameOver() {
  // STEP 5: YOUR CODE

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
  // STEP 5: YOUR CODE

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

// TESTS: no changes needed below
void loop() {
  if (STEP == 1) {
    for (int i = 0; i < 4; i++) {
      flash(i, 400);
    }
    delay(1000);
  }

  if (STEP == 2) {
    waitForPress();
  }

  if (STEP == 3) {
    if (sequenceLength >= 5) {
      sequenceLength = 0;
      delay(1500);
    }
    addStep();
    playSequence();
    delay(1000);
  }

  if (STEP == 4) {
    sequenceLength = 0;
    addStep();
    addStep();
    addStep();
    playSequence();
    if (playerTurn()) {
      tone(PIEZO_PIN, 880, 400);
    } else {
      tone(PIEZO_PIN, LOSE_TONE, 400);
    }
    delay(1500);
  }

  if (STEP == 5) {
    playGame();
  }
}
