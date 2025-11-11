# CastleDefend (Arduino Game)

A wave-based castle defense shooter for Arduino Nano/Uno with a 128x64 I2C SSD1306 OLED. Focused on SRAM efficiency, progressive waves, destructible bunkers, and dynamic enemy speed.

This is an original hobby project; not affiliated with any third-party brand. Recommended board: “Arduino Nano Super Mini” (ATmega328P).

## Requirements
- Arduino IDE or Arduino CLI
- Target board: Arduino Nano/Uno (ATmega328P)
- 128x64 SSD1306 OLED via I2C (default address 0x3C)
- Libraries:
  - Adafruit GFX Library
  - Adafruit SSD1306
  - Wire (bundled)
  - EEPROM (bundled on AVR)

Install libraries from Arduino IDE:
- Sketch → Include Library → Manage Libraries
- Search and install “Adafruit GFX Library” and “Adafruit SSD1306”

## Wiring (Nano/Uno)
- SSD1306 OLED (I2C):
  - SDA → A4
  - SCL → A5
  - VCC → 5V
  - GND → GND
- Buttons (internal pull-ups, active-LOW):
  - `BTN_ENTER` on D3 (shoot / select / sleep-wake)
  - `BTN_PREV` on D6 (left)
  - `BTN_NEXT` on D7 (right)

Note: For other boards, adjust I2C pins accordingly.

## Repo Layout
- `project.ino`: main game sketch
- `src/`: assets (e.g., a splash image; not directly used by the sketch)

## Build & Upload
1) Open `project.ino` in Arduino IDE.
2) Tools:
   - Board: Arduino Nano (or Uno)
   - Processor: ATmega328P (Old Bootloader if your Nano clone needs it)
   - Port: select the correct COM port
3) Ensure required libraries are installed.
4) Click Upload.

Notes:
- I2C address is `0x3C`; if your display differs, change it in `display.begin(...)`.
- High score is stored in EEPROM; reset from the in-game menu.
- Arduino IDE may prompt to rename the folder to match `project.ino`. You can accept or keep your folder and open the file directly.

## Controls
- D6 (hold): move left
- D7 (hold): move right
- D3 (press): shoot
- Long-press D3 on the start screen: open menu
- Short-press D3 on the start screen: standby/sleep; press D3 again to wake
- HUD: left shows score; right shows hearts (lives)


## License
MIT — see `LICENSE`.


