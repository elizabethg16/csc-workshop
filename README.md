# Simon Says Workshop

## Wiring

| | Red | Green | Yellow | Blue |
|---|---|---|---|---|
| **LED** | D2 | D3 | D4 | D5 |
| **Button** | D6 | D7 | D8 | D9 |

- **LED:** pin → 220 ohm resistor → long leg, short leg → GND
- **Button:** pin → one leg, diagonally opposite leg → GND
- **Piezo:** D10 → one leg, other leg → GND

## Upload

1. Open a sketch in the Arduino IDE. Start with [WiringTest](WiringTest/WiringTest.ino).
2. Select **Arduino Nano** and your port under **Tools**.
3. Click **Upload**.

## [Level 1: Most Coding](Level_1_MostCoding/Level_1_MostCoding.ino)

Write the code for each step. Set `STEP` to the step you're on to test it.

| Step | Function | What it does |
|---|---|---|
| 1 | `lightOn` | Turn on the LED and its tone |
| 1 | `lightOff` | Turn off the LED and tone |
| 2 | `setup` | Set each button to `INPUT_PULLUP` |
| 2 | `checkButtons` | Return the number of the pressed (`LOW`) button |
| 3 | `addStep` | Add a random color (0–3) to `sequence` and 1 to `sequenceLength` |
| 3 | `playSequence` | Flash each color in `sequence`, with a pause after each |
| 4 | `playerTurn` | Call `waitForPress` for each color, and return `false` if one is wrong |
| 5 | `speedUp` | Lower `flashTime` by `SPEED_STEP`, down to `FASTEST_SPEED` |
| 5 | `gameOver` | Play a losing sound |
| 5 | `playRound` | Add a step, play the sequence, take the player's turn, then speed up. Return `false` on a loss (`gameOver`) or at `WIN_LENGTH` (`youWin`). |

## [Level 2: Some Coding](Level_2_SomeCoding/Level_2_SomeCoding.ino)

Replace each `____` marked `BLANK`.

## [Level 3: No Coding](Level_3_NoCoding/Level_3_NoCoding.ino)

Upload and play. Can change the settings at the top.
