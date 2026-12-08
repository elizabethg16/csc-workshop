# Level 1: Most Coding

You write the main parts of the game, in five steps. For each step:

1. Set `STEP` near the top of the sketch to the step you're on.
2. Write your code at each `YOUR CODE` marker for that step.
3. Upload and check the test.

| Step | You write | Test |
|---|---|---|
| 1. Lights and sound | `lightOn()`, `lightOff()` | The four colors flash in order |
| 2. Buttons | part of `setup()`, `checkButtons()` | Holding a button lights its LED |
| 3. The pattern | `addStep()`, `playSequence()` | A pattern grows to 5 colors, then restarts |
| 4. The player's turn | `playerTurn()` | Copy 3 colors. High beep = right, low = wrong |
| 5. The whole game | `speedUp()`, `gameOver()`, `playRound()` | Press any button to start, and play! |

Colors are numbers: 0 = red, 1 = green, 2 = yellow, 3 = blue.

Stuck? Look at the same function in [Level 2](../Level_2_SomeCoding/Level_2_SomeCoding.ino).

## Step 1: Lights and sound

**`lightOn()`**: Turn on one light and its tone.

1. Turn the LED on: `digitalWrite(LED_PINS[color], HIGH);`
2. Start the tone: `tone(PIEZO_PIN, TONES[color]);`

**`lightOff()`**: Turn them off again.

1. Turn the LED off (like above, but `LOW`).
2. Stop the tone: `noTone(PIEZO_PIN);`

## Step 2: Buttons

**`setup()`**: The loop repeats with `i` = 0, 1, 2, 3, so one line sets up all four LEDs. Set up the buttons the same way, using `BUTTON_PINS[i]` and `INPUT_PULLUP`.

**`checkButtons()`**: If a button is pressed, return its number.

- Loop four times, like the `for` loop in `setup()`.
- A pressed button is `LOW`: `if (digitalRead(BUTTON_PINS[i]) == LOW) { }`
- Give back the answer: `return i;`
- Keep `return NO_BUTTON;` last.

## Step 3: The pattern

**`addStep()`**: Add one random color to the pattern.

1. Put a random color in the next empty spot, `sequence[sequenceLength]`. `random(6)` gives 0 to 5, but we need 0 to 3.
2. Make `sequenceLength` bigger by 1.

**`playSequence()`**: Loop from 0 up to `sequenceLength`. Each time:

1. Flash the color: `flash(sequence[i], flashTime);`
2. Pause: `delay(flashTime / 2);`

## Step 4: The player's turn

**`playerTurn()`**: Loop from 0 up to `sequenceLength`. Each time:

1. Get a press: `int button = waitForPress();`
2. If `button` is not the same as `sequence[i]`, return `false`. "Not the same as" is written `!=`.

Keep `return true;` last. It means no mistakes.

## Step 5: The whole game

**`speedUp()`**: Make `flashTime` smaller by `SPEED_STEP`, but never below `FASTEST_SPEED`. `max(a, b)` gives the bigger of two numbers.

**`gameOver()`**: Show that the player lost, however you like. For a low buzz, use `tone(PIEZO_PIN, LOSE_TONE);`, a delay, then `noTone(PIEZO_PIN);`. Can you light all four LEDs too?

**`playRound()`**: Play one round. Return `false` when the game ends.

1. Add a step to the pattern.
2. Play the pattern.
3. If `playerTurn()` is false, call `gameOver()` and return `false`.
4. If `sequenceLength` has reached `WIN_LENGTH`, call `youWin()` and return `false`.
5. Speed up, then wait about a second.

Keep `return true;` last. It means "play another round".

Finished? Change the [settings](../README.md#make-it-yours) to make it your own.
