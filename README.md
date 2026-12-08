# Simon Says Workshop

Build a Simon Says memory game with an Arduino Nano. Watch the lights, listen to the tones, and repeat the pattern as it grows.

## Pick your level

| Sketch | What you do |
|---|---|
| [Wiring Test](Level_0_WiringTest/Level_0_WiringTest.ino) | Start here to check your wiring. |
| [Level 1: Build](Level_1_Build/Level_1_Build.ino) | Write the game yourself in five steps, with hints. |
| [Level 2: Fix](Level_2_Fix/Level_2_Fix.ino) | Repair five things in a game that almost works. |
| [Level 3: Play](Level_3_Play/Level_3_Play.ino) | Upload the finished game and customize it. |

Stuck? Look at the same function in a higher level.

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

## Upload

1. Download this repo (**Code > Download ZIP**) and unzip it.
2. Open a sketch's `.ino` file in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Choose **Tools > Board > Arduino Nano**, and pick your port under **Tools > Port**.
4. Click **Upload**. If it fails, try **Tools > Processor > ATmega328P (Old Bootloader)**.

## Make it yours

In Levels 2 and 3, change the settings near the top of the sketch:

- **Speed:** `START_SPEED`, `SPEED_STEP`, `FASTEST_SPEED`
- **Tones:** `TONES`, `LOSE_TONE`
- **Difficulty:** `START_LENGTH`, `WIN_LENGTH`, `TIME_LIMIT`

In Level 1, start with `TONES` and `flashTime`, then try the extra challenges in Step 5.
