# T-Rex Dino Game — ESP32-S3 / ESP32 Devkit1 Build

A customized port of [T-rex-duino](https://github.com/AlexIII/t-rex-duino) (the Chrome offline dino game), featuring a custom branded splash screen, a redesigned Game Over screen, and a capacitive touch input in place of a physical button.

Primarily built for the **ESP32-S3-N16R8**, and also portable to a standard **ESP32 Devkit1 (WROOM-32)** with a couple of pin changes — see [Porting to ESP32 Devkit1](#porting-to-esp32-devkit1) below.

This build shares its wiring layout with other projects in this series (e.g. Themochi), so the same ESP32-S3 hardware can run either sketch — just upload the code you want.

## Files

| File | Purpose |
|---|---|
| `Dino_game_code.ino` | Main sketch — pin setup, `Wire.begin()`, `setup()`/`loop()` |
| `t-rex-duino.h` | Hardware layer — buzzer, touch input, display driver, game loop |
| `TRexCore.h` | Game engine — sprites, bitmaps (splash screen, Game Over, dino, cacti, etc.) |

All three files must stay in the **same folder** and be opened together in Arduino IDE (opening the `.ino` will auto-load the `.h` files as tabs).

## Parts Used

| Part | Module |
|---|---|
| MCU | ESP32-S3-N16R8 dev board (44-pin, dual USB-C) |
| Display | 0.96" I2C OLED (SH1106, 128x64, dual-tone yellow/blue) — pins: `GND VDD SCK SDA` |
| Input | TTP223 capacitive touch sensor — pins: `GND VCC SIG` |
| Sound | 3-pin active buzzer module (optional) — pins: `− (GND)  middle (VCC)  S (Signal)` |

## Wiring (ESP32-S3-N16R8)

| Module | Module Pin | ESP32-S3 Pin |
|---|---|---|
| **OLED** | GND | GND |
| **OLED** | VDD | 3V3 |
| **OLED** | SCK | GPIO9 |
| **OLED** | SDA | GPIO8 |
| **Touch Sensor** | GND | GND |
| **Touch Sensor** | VCC | 3V3 |
| **Touch Sensor** | SIG | GPIO4 |
| **Buzzer** *(optional)* | − (GND) | GND |
| **Buzzer** *(optional)* | middle (VCC) | 3V3 |
| **Buzzer** *(optional)* | S (Signal) | GPIO12 |

```
                     ┌───────────────────────────────┐
                     │         ESP32-S3-N16R8        │
                     │                               │
   OLED ── GND ──────┤ GND                           │
   OLED ── VDD ──────┤ 3V3                           │
   OLED ── SCK ──────┤ GPIO9                         │
   OLED ── SDA ──────┤ GPIO8                         │
                     │                               │
   Touch ── GND ─────┤ GND                           │
   Touch ── VCC ─────┤ 3V3                           │
   Touch ── SIG ─────┤ GPIO4                         │
                     │                               │
   Buzzer ── − ──────┤ GND         (optional)        │
   Buzzer ── VCC ────┤ 3V3         (optional)        │
   Buzzer ── S ──────┤ GPIO12      (optional)        │
                     └───────────────────────────────┘
```

**Pins avoided (and why):**

| Pin(s) | Reason |
|---|---|
| GPIO0, 3, 45, 46 | Strapping pins — control boot mode |
| GPIO19, 20 | Native USB D−/D+ — can break the USB connection if used |
| GPIO22–25 | Don't physically exist on the ESP32-S3 chip |
| GPIO26–32 | Reserved internally for flash/PSRAM, not broken out on this board |

Power: all modules run fine off the **3V3** rail. If the buzzer sounds too quiet, it can instead be powered from the **5V** pin — signal stays on GPIO12 either way. The buzzer is optional; the game runs normally without one connected (silently).

> **Note on GPIO4:** this build uses GPIO4 for the touch sensor (instead of GPIO15) so the wiring is identical across this project and other sketches in the same series — swap sketches by re-uploading code only, no rewiring needed.

## Arduino IDE Setup

1. **Board:** Tools → Board → select **"ESP32S3 Dev Module"** (not plain "ESP32 Dev Module").
2. **USB CDC On Boot:** Tools → USB CDC On Boot → **Enabled**. Needed on boards with only a native-USB port, otherwise `Serial.println()` output won't show in the Serial Monitor.
3. **Upload:** if the IDE gets stuck on "Connecting...", hold the **BOOT** button, start the upload, release BOOT once "Connecting..." appears.

## What's Custom in This Build

### Splash screen
Shows on power-up until touched:
- **Dino Game** (large, top)
- For More Visit My Youtube Channel
- **Tech Raz Friday** (large)
- Contact me on Facebook
- www.facebook.com/mdraz1995

Baked directly into `TRexCore.h` as a full-screen bitmap (`splash_screen_bitmap`), positioned to match the display's yellow (top) / blue (rest) dual-tone zones.

### Game Over screen
- **GAME OVER** — large bold text across the top
- Retry icon — center of screen (tap to restart)
- Score — below the retry icon, centered (shown top-right during normal play)

## Key Fixes Applied for This Hardware

These were necessary changes from the original t-rex-duino code, specific to the ESP32-S3-N16R8 + TTP223 touch sensor combination:

1. **I2C pins:** `Wire.begin(21, 22)` → `Wire.begin(8, 9)` — the ESP32-S3 chip has no GPIO22 at all (it skips GPIO22–25), so the OLED wouldn't have initialized on the original pins.
2. **Touch sensor polarity:** the TTP223 module actively drives its SIG pin — **HIGH when touched, LOW when idle** (unlike a plain button wired with a pull-up, which the original code assumed). Fixed:
   - `pinMode(TOUCH_SENSOR_PIN, INPUT)` instead of `INPUT_PULLUP`
   - `buttonPressed()` now checks `== HIGH` instead of `== LOW`
3. **Touch sensor pin:** moved from GPIO15 to **GPIO4** to standardize wiring with other sketches in this series.

Both fixes are already applied in the files provided — no further changes needed, just wire it up as above and upload.

## Porting to ESP32 Devkit1

The game logic, libraries, and file structure are identical on a standard **ESP32 Devkit1 (ESP32-WROOM-32)** board — only the **wiring** and a **couple of lines in `Dino_game_code.ino`** change, since the S3 and the original ESP32 have different chip layouts.

### Wiring (ESP32 Devkit1)

| Module | Module Pin | ESP32 Devkit1 Pin |
|---|---|---|
| **OLED** | GND | GND |
| **OLED** | VDD | 3V3 |
| **OLED** | SCK | GPIO22 |
| **OLED** | SDA | GPIO21 |
| **Touch Sensor** | GND | GND |
| **Touch Sensor** | VCC | 3V3 |
| **Touch Sensor** | SIG | GPIO4 |
| **Buzzer** *(optional)* | − (GND) | GND |
| **Buzzer** *(optional)* | middle (VCC) | 3V3 |
| **Buzzer** *(optional)* | S (Signal) | GPIO27 |

```
                     ┌───────────────────────────────┐
                     │        ESP32 Devkit1          │
                     │        (WROOM-32)             │
   OLED ── GND ──────┤ GND                           │
   OLED ── VDD ──────┤ 3V3                           │
   OLED ── SCK ──────┤ GPIO22                        │
   OLED ── SDA ──────┤ GPIO21                        │
                     │                               │
   Touch ── GND ─────┤ GND                           │
   Touch ── VCC ─────┤ 3V3                           │
   Touch ── SIG ─────┤ GPIO4                         │
                     │                               │
   Buzzer ── − ──────┤ GND         (optional)        │
   Buzzer ── VCC ────┤ 3V3         (optional)        │
   Buzzer ── S ──────┤ GPIO27      (optional)        │
                     └───────────────────────────────┘
```

**Why these pins differ from the S3 wiring:**

| Pin | S3 Build | Devkit1 Build | Reason |
|---|---|---|---|
| I2C SDA/SCK | GPIO8 / GPIO9 | GPIO21 / GPIO22 | GPIO8/9 on the original ESP32 are wired to the onboard SPI flash — unusable for I/O. GPIO21/22 are that chip's standard, safe I2C default. |
| Touch SIG | GPIO4 | GPIO4 | Safe and free on both chips — no change needed. |
| Buzzer Signal | GPIO12 | GPIO27 | GPIO12 is a strapping pin (MTDI) on the original ESP32 — if it's HIGH at boot, it can force the wrong flash voltage mode and the board may fail to boot. GPIO27 is a general-purpose pin with no such restriction. |

### Code changes (`Dino_game_code.ino`)

Only two lines need to change:

```cpp
// --- User config: change pins to match your wiring ---
#define TOUCH_SENSOR_PIN 4    // unchanged
#define BUZZER_PIN 27         // was 12 on the S3 build
// ----------------------------------------------------

void setup() {
  ...
  Wire.begin(21, 22);   // was Wire.begin(8, 9) on the S3 build
  ...
}
```

No changes are needed in `t-rex-duino.h` or `TRexCore.h` — the touch polarity fix (`INPUT` + `HIGH`-on-touch) and all game/graphics code work the same on both chips.

### Arduino IDE Setup (Devkit1)

1. **Board:** Tools → Board → select **"ESP32 Dev Module"** (not "ESP32S3 Dev Module").
2. **USB CDC On Boot:** not applicable — Devkit1 uses an onboard USB-to-serial chip (CP2102/CH340), so Serial Monitor works without this setting.
3. **Upload:** if it gets stuck on "Connecting...", hold **BOOT**, start the upload, release BOOT once "Connecting..." appears — same as the S3 build.

## Credits

Base game engine: [T-rex-duino](https://github.com/AlexIII/t-rex-duino) by [AlexIII](https://github.com/AlexIII). Ported to ESP32-S3-N16R8 and adapted here with custom branding and Game Over layout.
