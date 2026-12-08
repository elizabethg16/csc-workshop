# Simon Says Workshop

Build a Simon Says memory game with an Arduino Nano. Watch the lights, listen to the tones, and repeat the pattern as it grows.

## Pick your level

Every level makes the same game. Level 1 has the most coding and Level 3 has none. Run the [wiring test](#test-your-wiring) first.

| Level | What you do |
|---|---|
| [Level 1: Most Coding](Level_1_MostCoding/README.md) | Write the main parts of the game in five steps. |
| [Level 2: Some Coding](Level_2_SomeCoding/README.md) | Fill in nine blanks. |
| [Level 3: No Coding](Level_3_NoCoding/README.md) | Upload the finished game and change its settings. |

Stuck? Look at the same function in the next level.

## Parts

- Arduino Nano and USB cable
- Breadboard and jumper wires
- 4 LEDs (red, green, yellow, blue)
- 4 push buttons
- 4 resistors, about 220 ohm
- 1 passive piezo buzzer

## Wiring

| | Red | Green | Yellow | Blue |
|---|---|---|---|---|
| **LED** | D2 | D3 | D4 | D5 |
| **Button** | D6 | D7 | D8 | D9 |

- **Each LED:** Nano pin → resistor → long leg. Short leg → GND.
- **Each button:** one leg → Nano pin. Diagonally opposite leg → GND.
- **Piezo:** one leg (+) → D10. Other leg → GND.

Buttons need no resistors because the Nano's built-in ones are used (`INPUT_PULLUP`). That means a button reads `LOW` when pressed and `HIGH` when not.

## Test your wiring

Upload the [Wiring Test](WiringTest/WiringTest.ino). All four lights blink once in order, with a tone. After that, holding a button lights its own LED.

| Problem | Try this |
|---|---|
| LED never lights | Flip it around. Check its resistor and GND. |
| LED on without pressing | Turn that button 90 degrees. |
| Button does nothing | Check its GND wire. Use diagonal legs. |
| Wrong LED lights | Two wires are swapped. |
| No sound | Check the piezo is on D10 and GND. |

## Upload

1. Download this repo (**Code > Download ZIP**) and unzip it.
2. Open a sketch's `.ino` file in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Choose **Tools > Board > Arduino Nano**, and pick your port under **Tools > Port**.
4. Click **Upload**. If it fails, try **Tools > Processor > ATmega328P (Old Bootloader)**.

## Make it yours

Change the settings near the top of the sketch:

| Setting | What it does |
|---|---|
| `TONES` | The note for each color (red, green, yellow, blue), in hertz. Bigger = higher. |
| `LOSE_TONE` | The note when you lose |
| `START_SPEED` | Length of each flash in the first round, in milliseconds. Smaller = faster. |
| `SPEED_STEP` | How much faster each round gets (0 = never) |
| `FASTEST_SPEED` | It never gets faster than this |
| `START_LENGTH` | Colors in the first round |
| `WIN_LENGTH` | Colors needed to win (up to 100) |
| `TIME_LIMIT` | Milliseconds allowed per press |

**Notes:** C4 262, D4 294, E4 330, F4 349, G4 392, A4 440, B4 494, C5 523

| Try | `START_SPEED` | `SPEED_STEP` | `START_LENGTH` | `WIN_LENGTH` | `TIME_LIMIT` |
|---|---|---|---|---|---|
| Easy | 800 | 0 | 1 | 6 | 10000 |
| Extreme | 300 | 40 | 3 | 20 | 1500 |
