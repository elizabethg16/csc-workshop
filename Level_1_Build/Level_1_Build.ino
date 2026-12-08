/*
  SIMON SAYS - LEVEL 1: BUILD
  You write the game! There are five steps. For each one:
    1. Set STEP (below) to the step you are working on.
    2. Write the code where it says "YOUR CODE".
    3. Upload, and check that the test does what it should.

    STEP 1  Lights and sound   Test: the four colors flash in order
    STEP 2  Buttons            Test: pressing a button flashes its light
    STEP 3  The pattern        Test: a pattern grows to 5 colors, then restarts
    STEP 4  The player's turn  Test: copy 3 colors. High beep = right, low = wrong
    STEP 5  The whole game     Test: play it!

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

const int STEP = 1;         // <-- change this as you go

// ---------- SETTINGS: change these! ----------
const int TONES[4] = { 262, 330, 392, 523 };   // red, green, yellow, blue
const int LOSE_TONE = 110;
int flashTime = 500;        // milliseconds per flash. Smaller = faster.

// Position in each list:     0    1      2       3
//                           RED  GREEN  YELLOW  BLUE
const int LED_PINS[4]    = {  2,   3,     4,      5 };
const int BUTTON_PINS[4] = {  6,   7,     8,      9 };
const int PIEZO_PIN = 10;

const int NO_BUTTON = -1;
const int MAX_LENGTH = 100;

int sequence[MAX_LENGTH];   // the secret pattern, as numbers 0-3
int sequenceLength = 0;     // how long the pattern is so far

// ===== STEP 1: LIGHTS AND SOUND ========================================

void setup() {
  randomSeed(analogRead(A0));   // makes the random pattern different each time

  for (int i = 0; i < 4; i++) {
    // This line repeats with i = 0, 1, 2, 3, so it sets up all four LEDs:
    pinMode(LED_PINS[i], OUTPUT);

    // YOUR CODE: set up all four buttons the same way.
    //   Use BUTTON_PINS[i], and INPUT_PULLUP instead of OUTPUT.

  }
}

// Flash one light, with its tone. color is a number from 0 to 3.
void flash(int color, int duration) {
  // YOUR CODE:
  //   1. Turn the LED on          digitalWrite(LED_PINS[color], HIGH);
  //   2. Start the tone           tone(PIEZO_PIN, TONES[color]);
  //   3. Wait                     delay(duration);
  //   4. Turn the LED off         (like 1, but LOW)
  //   5. Stop the tone            noTone(PIEZO_PIN);

}

// ===== STEP 2: BUTTONS =================================================

// Which button is down right now? Gives 0-3, or NO_BUTTON.
int checkButtons() {
  // YOUR CODE: look at each button. If one is pressed, return its number.
  //   Loop four times:            see the for loop in setup()
  //   A pressed button is LOW:    if (digitalRead(BUTTON_PINS[i]) == LOW) { }
  //   Give back the answer:       return i;

  return NO_BUTTON;         // nothing was pressed (keep this line last)
}

// Wait until a button is pressed and let go. This one is done for you.
int waitForPress() {
  int button = checkButtons();
  while (button == NO_BUTTON) {
    button = checkButtons();
  }
  flash(button, 200);
  while (checkButtons() != NO_BUTTON) { }   // wait for release
  delay(50);
  return button;
}

// ===== STEP 3: THE PATTERN =============================================

// Add one random color to the end of the pattern.
void addStep() {
  if (sequenceLength >= MAX_LENGTH) return;   // the pattern is full

  // YOUR CODE:
  //   1. Put a random color in the next empty spot, sequence[sequenceLength]
  //      random(6) gives 0 to 5. We need 0 to 3.
  //   2. Make sequenceLength bigger by 1

}

// Show the whole pattern.
void playSequence() {
  // YOUR CODE: loop from 0 up to sequenceLength. Each time:
  //   1. Flash the color          flash(sequence[i], flashTime);
  //   2. Pause before the next    delay(flashTime / 2);

}

// ===== STEP 4: THE PLAYER'S TURN =======================================

// The player copies the pattern. true = all correct, false = mistake.
bool playerTurn() {
  // YOUR CODE: loop from 0 up to sequenceLength. Each time:
  //   1. Get a press              int button = waitForPress();
  //   2. If button is not the same as sequence[i], return false
  //      ("not the same as" is written !=)

  return true;              // no mistakes! (keep this line last)
}

// ===== STEP 5: THE WHOLE GAME ==========================================

// One round. This runs over and over.
void playRound() {
  // YOUR CODE:
  //   1. Add a step to the pattern
  //   2. Play the pattern
  //   3. If playerTurn() is false:
  //        - call gameOver()
  //        - set sequenceLength back to 0
  //   4. Wait a second before the next round

  // EXTRA CHALLENGES:
  //   - Make flashTime a little smaller each round (reset it on game over!)
  //   - Play a winning tune when the pattern reaches 10 colors
  //   - Add a time limit to waitForPress(), using millis()

}

void gameOver() {
  // YOUR CODE: show that the player lost. Your choice!
  //   For a low buzz: tone(PIEZO_PIN, LOSE_TONE), delay, then noTone(PIEZO_PIN)
  //   Can you light all four LEDs too?

}

// ===== TESTS: you don't need to change anything below ==================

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
    playRound();
  }
}
