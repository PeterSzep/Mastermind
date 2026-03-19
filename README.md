# Mastermind on Arduino

A hardware implementation of the classic Mastermind code-breaking game, built on Arduino in C/C++. The player uses physical push buttons to input guesses and receives feedback via an I2C LCD display and LED indicators.

## Demo

```
Welcome to MasterMind!
──────────────────────
Guess: 0000        ← current input on LCD
[BTN1-4] to cycle digits, [ENTER] to confirm
Red LEDs  = correct digit, correct position (Peg A)
Blue LEDs = correct digit, wrong position   (Peg B)
```

## Hardware

| Component | Details |
|---|---|
| Microcontroller | Arduino (tested on Uno/Nano) |
| Display | 16x2 I2C LCD (address `0x27`) |
| Input | 5x push buttons (INPUT_PULLUP) |
| Feedback | 4x red LEDs + 4x blue LEDs |

### Pin Layout

| Pin | Role |
|---|---|
| `BTN_1` – `BTN_4` | Cycle digit 1–4 |
| `BTN_ENTER` | Confirm guess |
| `LED_RED_1` – `LED_RED_4` | Peg A (correct position) |
| `LED_BLUE_1` – `LED_BLUE_4` | Peg B (correct digit, wrong position) |

> Pin constants are defined in `mastermind.h`.

## How to Play

1. Power on — Arduino generates a random 4-digit secret code (no repeated digits by default)
2. Use **BTN1–BTN4** to cycle each digit (0–9)
3. Press **ENTER** to submit your guess
4. Read the LED feedback:
   - 🔴 Red LED = right digit, right position
   - 🔵 Blue LED = right digit, wrong position
5. You have **10 attempts** to crack the code
6. Win → celebration LED sequence plays; Lose → secret code is revealed on LCD

## Project Structure

```
mastermind/
├── mastermind.ino       # setup() and loop()
├── mastermind.h         # pin definitions, function declarations
├── mastermind.cpp       # core game logic
└── lcd_wrapper.h/cpp    # LCD abstraction layer
```

## Key Implementation Details

**Code generation** — supports both repeat and non-repeat digit modes. Non-repeat mode uses an in-place shuffle of available digits to ensure uniqueness without extra memory overhead.

**Scoring algorithm** — two-pass approach: first pass finds exact matches (Peg A), second pass finds misplaced digits (Peg B) using boolean tracking arrays to avoid double-counting.

**Hardware input** — buttons wired with `INPUT_PULLUP`, debounced with blocking wait loops and 150ms delays to prevent ghost presses.

**Randomness** — seeded via `analogRead(A3)` on an unconnected pin for hardware noise-based entropy.

## Build & Flash

Requires the [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C) library.

1. Install the library via Arduino Library Manager
2. Set pin constants in `mastermind.h` to match your wiring
3. Upload via Arduino IDE or PlatformIO

## Configuration

In `mastermind.h` or at the top of `mastermind.cpp`:

```c
const int CODE_LENGTH  = 4;   // length of the secret code
const int MAX_ATTEMPTS = 10;  // number of allowed guesses
bool repeat = false;          // allow repeated digits in code
```
