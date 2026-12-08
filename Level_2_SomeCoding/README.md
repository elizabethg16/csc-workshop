# Level 2: Some Coding

Most of the game is written, but nine pieces are missing. Replace each `____` in order.

You can upload at any time. Until you fill a blank it counts as 0, so the game runs but acts strangely. Leave the `const int ____ = 0;` line at the top alone.

| Blank | Until you fill it | Hint |
|---|---|---|
| 1 | Lights stay off when they should flash | `LOW` is off. What is on? |
| 2 | Every color plays the same note | Which color was `lightOn()` asked for? |
| 3 | Only the red button works | The loop counts 0, 1, 2, 3. What is its counter called? |
| 4 | The pattern is always red | `random(6)` gives 0 to 5. We need 0 to 3. |
| 5 | The pattern isn't shown | Which variable says how long the pattern is? |
| 6 | Red is always the right answer | What is color number `i` of the pattern? `playSequence()` uses it too. |
| 7 | The game never speeds up | Which setting says how much faster each round gets? |
| 8 | Losing makes almost no sound | How long should the buzz last? 1000 is one second. |
| 9 | You win after one round | Which setting says how many colors you need to win? |

Colors are numbers: 0 = red, 1 = green, 2 = yellow, 3 = blue.

Stuck? Look at the same function in [Level 3](../Level_3_NoCoding/Level_3_NoCoding.ino).

Finished? Change the [settings](../README.md#make-it-yours) to make it your own.
