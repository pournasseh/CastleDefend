#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define BTN_ENTER 3   // D3 (shoot)
#define BTN_NEXT  7   // right
#define BTN_PREV  6   // left
// --- Start Screen Bitmap (128x64) ---
static const uint8_t CASTLE_START_BMP[] PROGMEM = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xDF, 0xFF, 0xFF, 0xFF,
  0xFE, 0x3F, 0xF7, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0x0F, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0xFC, 0xFF,
  0xEF, 0x87, 0xFF, 0xDF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xF0, 0x7F,
  0xFF, 0xC3, 0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xE1, 0xFF,
  0xFF, 0xC3, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xE7, 0x1F,
  0xFF, 0xC3, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xE6, 0x5F,
  0xFF, 0xC3, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xE4, 0x9F,
  0xFF, 0x83, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xE3, 0x1F,
  0xFF, 0x03, 0xFF, 0x80, 0x04, 0x93, 0x00, 0x00, 0x00, 0x00, 0x88, 0x00, 0x01, 0xFF, 0xF0, 0x3F,
  0xF0, 0x07, 0xFF, 0x00, 0x0C, 0x93, 0x25, 0x6E, 0xC4, 0x46, 0xEA, 0x00, 0x00, 0xFF, 0xFC, 0xFF,
  0xF8, 0x0F, 0xFC, 0x00, 0x06, 0x92, 0x55, 0x4A, 0xC2, 0x2E, 0xA1, 0x00, 0x00, 0x3F, 0xFF, 0xFF,
  0xFF, 0x7F, 0xF8, 0x00, 0x0A, 0x52, 0x27, 0x4A, 0xEE, 0xE6, 0xA7, 0x00, 0x00, 0x1B, 0xFF, 0xFF,
  0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF,
  0xFF, 0xFF, 0xF0, 0x00, 0x01, 0xE0, 0x20, 0x1C, 0xFF, 0x30, 0xFF, 0x00, 0x00, 0x0F, 0xFF, 0xFF,
  0xFF, 0xFF, 0xE0, 0x00, 0x03, 0xF8, 0x30, 0x7E, 0xFF, 0x30, 0xFF, 0x00, 0x00, 0x07, 0xFF, 0xFF,
  0xFF, 0xFF, 0xC0, 0x00, 0x07, 0xF8, 0x70, 0x7E, 0xFF, 0x30, 0xFF, 0x00, 0x00, 0x03, 0xFF, 0xEF,
  0xFF, 0xFF, 0x80, 0x00, 0x0E, 0x00, 0xF8, 0xF8, 0x1C, 0x30, 0xF0, 0x00, 0x00, 0x01, 0xFF, 0xFF,
  0xFF, 0xF7, 0x80, 0x00, 0x0C, 0x00, 0xFC, 0x7C, 0x1C, 0x30, 0xFE, 0x00, 0x00, 0x01, 0xFF, 0xFF,
  0xFF, 0xFF, 0x00, 0x00, 0x0C, 0x01, 0xFC, 0x3E, 0x1C, 0x30, 0xFE, 0x00, 0x00, 0x00, 0xFF, 0xFF,
  0xFF, 0xFE, 0x00, 0x00, 0x0E, 0x01, 0xDE, 0x0F, 0x1C, 0x30, 0xFE, 0x00, 0x00, 0x00, 0x7F, 0xFF,
  0xFF, 0xFE, 0x00, 0x00, 0x0E, 0x11, 0xFE, 0x47, 0x1C, 0x30, 0xF0, 0x00, 0x00, 0x00, 0x7E, 0xFF,
  0xF7, 0xFC, 0x00, 0x00, 0x07, 0xF3, 0xFE, 0xFF, 0x1C, 0x3F, 0xFF, 0x00, 0x00, 0x00, 0x3F, 0xFF,
  0xFF, 0xFC, 0x00, 0x00, 0x03, 0xF7, 0x8F, 0x7C, 0x1C, 0x3F, 0xFF, 0x00, 0x00, 0x00, 0x3F, 0xFF,
  0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF,
  0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x3F, 0xBF, 0x9F, 0xB8, 0xF7, 0xF0, 0x00, 0x1F, 0xFF,
  0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xBF, 0xBF, 0x9F, 0xBC, 0xF7, 0xF8, 0x00, 0x0F, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE7, 0xB8, 0x38, 0x18, 0x3E, 0xF7, 0x3C, 0x00, 0x00, 0x00,
  0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0xE3, 0xBF, 0x38, 0x1F, 0xBE, 0xF7, 0x1C, 0x00, 0x07, 0xFF,
  0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0xE3, 0xBF, 0x3F, 0x9F, 0xBF, 0xF7, 0x1C, 0x00, 0x07, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE3, 0xBF, 0x3F, 0x9F, 0xBF, 0xF7, 0x1C, 0x00, 0x00, 0x00,
  0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xE3, 0xB8, 0x3B, 0x98, 0x3D, 0xF7, 0x1C, 0x00, 0x03, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xBF, 0xB8, 0x1F, 0xBC, 0xF7, 0xF8, 0x00, 0x00, 0x00,
  0xFF, 0xC0, 0x01, 0xFF, 0xBF, 0xE0, 0xFF, 0x3F, 0xB8, 0x1F, 0xBC, 0x77, 0xF0, 0x00, 0x03, 0xFF,
  0xFF, 0x80, 0x00, 0xFF, 0xFF, 0xF0, 0xF8, 0x3F, 0xB8, 0x1F, 0xBC, 0x37, 0xC3, 0x80, 0x01, 0xFF,
  0x00, 0x00, 0x00, 0x7F, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xF8, 0x00, 0x00,
  0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x01, 0xFF,
  0xFF, 0x80, 0x00, 0x7E, 0xBB, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0x01, 0xFF,
  0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xFE, 0xBF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xFB, 0xDF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x06, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
  0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xFE, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F,
  0x00, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0xC0, 0x00,
  0x24, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00,
  0x20, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xA0, 0x00,
  0xAD, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x88, 0x01,
  0x4B, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xF1, 0x80,
  0xB8, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x33,
  0xC8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x1F, 0xC7,
  0xE8, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0E, 0x0F, 0xC3,
  0xF0, 0xF8, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x03, 0xC4,
  0xB8, 0x7B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D, 0x80, 0xF8,
  0x39, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0x3F,
  0x37, 0xE1, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xA0, 0x0E,
  0xFF, 0xC2, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xE0, 0x1E,
  0xFF, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x3F,
  0xFF, 0x84, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x16, 0x00, 0x38, 0x2F,
  0xFF, 0x80, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x80, 0x1E, 0x0E,
  0xFF, 0xB1, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x0F, 0x86
};
// --- End Start Screen Bitmap ---

static inline uint16_t now16(){ return (uint16_t)millis(); }

enum Page : uint8_t { PAGE_START=0, PAGE_GAME=1, PAGE_MENU=2, PAGE_ABOUT=3, PAGE_GAMEOVER=4, PAGE_STORY=5};
static Page page = PAGE_START;

// Blink for START prompt
static bool blinkOn = true;
static uint16_t blinkMs16 = 0;

// HS
static const uint16_t EE_SIG = 0x51C3;
static const int EE_ADDR_SIG_LO = 0;
static const int EE_ADDR_SIG_HI = 1;
static const int EE_ADDR_HS     = 2;
static uint32_t gHighScore = 0;

// GAME STATE (for HUD)
static uint32_t gScore = 0;
static uint8_t  gLives = 3; // extra lives
static bool     gNewHS = false;

// ENTER press tracking
static bool enterPrev = false;
static uint16_t enterDownAt16 = 0;
static bool enterLongFired = false;
static const uint16_t ENTER_LONG_MS = 650;
static const uint16_t ENTER_DEBOUNCE_MS = 30;

// NEXT/PREV edges
static bool nextPrevPressedPrev = false;
static bool nextNextPressedPrev = false;

// Start page gate to ignore D6/D7 carry-over until release
static bool gStartGate = false;


// Gate for PAGE_GAME to ignore D6/D7 until release after entering game
static bool gGameGate = false;
// Menu state + items (PROGMEM)
static int8_t menuSel = 0;
const char MI0[] PROGMEM = "About";
const char MI1[] PROGMEM = "Reset Highscore";
const char MI2[] PROGMEM = "Back";
const char* const MENU_ITEMS[] PROGMEM = { MI0, MI1, MI2 };

// ---- Story Page Data (SRAM-optimized) ----
static uint8_t gStoryIdx = 0;
const char ST0[] PROGMEM = "The prince archer stands alone as castle falls and every soldier lies slain tonight.";
const char ST1[] PROGMEM = "Waves of orcs pound the gates, set on razing walls and slaughtering families within.";
const char ST2[] PROGMEM = "His bow is swift, precise; each arrow thins the tide before it reaches the walls.";
const char ST3[] PROGMEM = "After each wave, townsfolk rebuild shattered defenses, returning stronger and braver.";
const char ST4[] PROGMEM = "Yet the orcs return fiercer and smarter, and the castle’s fate rides on his aim alone.";
const char* const STORY_LINES[] PROGMEM = { ST0, ST1, ST2, ST3, ST4 };
static const uint8_t STORY_LEN = 5;

// Draw a PROGMEM string with manual word-wrap at width W (6px/char), starting at (x,y); line height 8px.
static void drawFlashWrapped(const __FlashStringHelper* fsh, int16_t x, int16_t y, int16_t maxW){
  const char* p = (const char*)fsh;
  char word[28]; uint8_t wn=0; // max word 27 chars
  int16_t cx=x, cy=y;
  for(;;){
    uint8_t b = pgm_read_byte(p++);
    bool isEnd = (b==0);
    if (b==' ' || b=='\n' || isEnd){
      if (wn){
        word[wn]=0;
        int16_t ww = (int16_t)wn * 6;
        if (cx!=x && cx + ww > x + maxW){ cx = x; cy += 8; }
        display.setCursor(cx, cy);
        display.print(word);
        cx += ww;
        wn=0;
      }
      if (b=='\n'){ cx=x; cy+=8; }
      else if (isEnd){ break; }
      else {
        if (cx + 6 > x + maxW){ cx=x; cy+=8; }
        display.setCursor(cx, cy); display.print(' '); cx += 6;
      }
      continue;
    }
    if (wn < (int)sizeof(word)-1) word[wn++] = (char)b;
  }
}


// ---------------- Player Bullet Pool ----------------
namespace PBullets {
  static const uint8_t MAX = 5;
  static const uint8_t  MOVE_INTERVAL_MS = 30;
  static const int8_t   DY = 2;
  struct B { int16_t x,y; uint16_t lastMs16; bool a; };
  static B bs[MAX];

  static inline void reset(){ for (uint8_t i=0;i<MAX;i++) bs[i].a=false; }

  static inline bool spawn(int16_t x, int16_t y){
    for (uint8_t i=0;i<MAX;i++){ if (!bs[i].a){ bs[i].a=true; bs[i].x=x; bs[i].y=y; bs[i].lastMs16=now16(); return true; } }
    return false;
  }
  static inline void handle(){
    uint16_t n = now16();
    for (uint8_t i=0;i<MAX;i++){
      if (!bs[i].a) continue;
      if ((uint16_t)(n - bs[i].lastMs16) < MOVE_INTERVAL_MS) continue;
      bs[i].lastMs16 = n;
      bs[i].y -= DY;
      if (bs[i].y < -2) bs[i].a=false;
    }
  }
  static inline void draw(){
    for (uint8_t i=0;i<MAX;i++){
      if (!bs[i].a) continue;
      int16_t x=bs[i].x, y=bs[i].y;
      if ((uint16_t)x < SCREEN_WIDTH){
        if ((uint16_t)y < SCREEN_HEIGHT) display.drawPixel(x, y, SSD1306_WHITE);
        int16_t y1=y-1, y2=y-2;
        if ((uint16_t)y1 < SCREEN_HEIGHT) display.drawPixel(x, y1, SSD1306_WHITE);
        if ((uint16_t)y2 < SCREEN_HEIGHT) display.drawPixel(x, y2, SSD1306_WHITE);
      }
    }
  }
  static inline uint8_t sweepCollisions(uint8_t (&hitMask)[MAX]);
}

// ---------------- Player Module ----------------
namespace Player {
  static const int16_t W = 9;
  static const int16_t H = 7;
  static const int16_t Y = SCREEN_HEIGHT - H;

  static const uint8_t MOVE_INTERVAL_MS   = 20;
  static const uint16_t BLINK_INTERVAL_MS = 100;
  static const uint16_t FIRE_COOLDOWN_MS  = 750;

  static int16_t xPos;
  static uint16_t lastMoveMs16;
  static uint16_t lastBlinkMs16;
  static bool blinkPhase;
  static bool movingNow;
  static int8_t lastDir;

  static bool shootPrev;
  static uint16_t lastShotMs16;

  static uint16_t invulnUntil16;
  static uint16_t invulnBlinkMs16;
  static bool     invBlinkPhase;
  static bool     dead;
  static int16_t  deathX;
  static uint16_t deathMarkerUntil16;
  static uint16_t firingPoseUntil16;

// Player :: normal
static const uint16_t ROWS[7] PROGMEM = {
  0b000100000, // -----x---
  0b011111110, // -xxxxxxx-
  0b110010011, // xx--x--xx
  0b110111011, // xx-xxx-xx
  0b011101110, // -xxx-xxx-
  0b001111010, // -x-xxxx--
  0b001000100  // --x---x--
};

// Player :: firing
static const uint16_t ROWS_FIRE[7] PROGMEM = {
  0b000000000, // ---------
  0b011111110, // -xxxxxxx-
  0b110010011, // xx--x--xx
  0b110111011, // xx-xxx-xx
  0b101101110, // -xxx-xx-x
  0b111111010, // -x-xxxxxx
  0b001000100  // --x---x--
};

  static inline void reset(){
    xPos = (SCREEN_WIDTH - W) / 2;
    lastMoveMs16 = lastBlinkMs16 = now16();
    blinkPhase = false; movingNow=false; lastDir=0;
    shootPrev=false; lastShotMs16 = (uint16_t)(now16() - FIRE_COOLDOWN_MS);
    invulnUntil16 = now16(); invulnBlinkMs16 = now16(); invBlinkPhase = true;
    dead=false; deathX=-1; deathMarkerUntil16=0; firingPoseUntil16=0;
  }
  static inline bool isInvuln(){ return (int16_t)(invulnUntil16 - now16()) > 0; }
  static inline bool isDead(){ return dead; }
  static inline int16_t x(){ return xPos; }
  static inline int16_t width(){ return W; }
  static inline uint16_t deathEndsAt(){ return deathMarkerUntil16; }

  static inline void takeDamage(){
    if (dead || isInvuln()) return;
    if (gLives > 0){
      gLives--;
      invulnUntil16 = (uint16_t)(now16() + 3000);
      invulnBlinkMs16 = now16();
      invBlinkPhase = false;
    } else {
      dead = true;
      deathX = xPos + (W/2);
      deathMarkerUntil16 = (uint16_t)(now16() + 1000);
    }
  }

  static inline void handle(bool leftNow, bool rightNow, bool shootNow){
    uint16_t n = now16();
    int8_t dir = 0;
    if (leftNow && !rightNow) dir = -1; else if (rightNow && !leftNow) dir = +1;
    if (!dead && dir && (uint16_t)(n - lastMoveMs16) >= MOVE_INTERVAL_MS){
      xPos += dir; lastMoveMs16 = n;
    }
    if (xPos < 0) xPos = 0; if (xPos > (SCREEN_WIDTH - W)) xPos = (SCREEN_WIDTH - W);
    movingNow = (!dead && dir != 0);
    if (movingNow){
      lastDir = dir;
      if ((uint16_t)(n - lastBlinkMs16) >= BLINK_INTERVAL_MS){ blinkPhase = !blinkPhase; lastBlinkMs16 = n; }
    } else { blinkPhase=false; lastBlinkMs16 = n; }

    if ((int16_t)(invulnUntil16 - n) > 3500) invulnUntil16 = n;
    if (isInvuln() && (uint16_t)(n - invulnBlinkMs16) >= 250){ invBlinkPhase = !invBlinkPhase; invulnBlinkMs16 = n; }

    if (!dead && shootNow && (uint16_t)(n - lastShotMs16) >= FIRE_COOLDOWN_MS){
      int16_t sx = xPos + (W/2), sy = Y - 1;
      if (PBullets::spawn(sx, sy)){ lastShotMs16 = n; firingPoseUntil16 = (uint16_t)(n + 200); }
    }
    shootPrev = shootNow;
  }

  static inline void drawShip(){
    const uint16_t* rp = ((uint16_t)(now16() - firingPoseUntil16) < 0x8000u) ? ROWS : ROWS_FIRE;
    for (uint8_t r = 0; r < 7; ++r){
      uint16_t mask = pgm_read_word(&rp[r]);
      for (uint8_t c = 0; c < 9; ++c){
        if (mask & (1U << c)) display.drawPixel(xPos + c, Y + r, SSD1306_WHITE);
      }
    }
    if (movingNow && blinkPhase && lastDir){
      int16_t bx = (lastDir > 0) ? (xPos + W) : (xPos - 1);
      if ((uint16_t)bx < SCREEN_WIDTH){
        display.drawPixel(bx, Y + 2, SSD1306_WHITE);
        display.drawPixel(bx, Y + 3, SSD1306_WHITE);
      }
    }
  }
  static inline void drawDeathMarker(){
    if (!dead) return;
    int16_t cx = deathX, by = Y + H - 1;
    for (int8_t i=0;i<5;i++){
      int16_t y = by - (4 - i);
      int16_t x1 = cx - (2 - i);
      int16_t x2 = cx + (2 - i);
      if ((uint16_t)y < SCREEN_HEIGHT){
        if ((uint16_t)x1 < SCREEN_WIDTH) display.drawPixel(x1, y, SSD1306_WHITE);
        if ((uint16_t)x2 < SCREEN_WIDTH) display.drawPixel(x2, y, SSD1306_WHITE);
      }
    }
  }
  static inline void draw(){
    if (!dead && (!isInvuln() || (isInvuln() && invBlinkPhase))) drawShip();
  }
} // namespace Player

// forward decl for bunker carve use below
namespace Bunkers {
  static const uint8_t NUM = 3;
  static const uint8_t W = 27;
  static const uint8_t H = 7;
  extern int16_t Y;
  bool collideBulletAndCarve(int16_t bx, int16_t by);
  bool collideEnemyBulletAndCarve(int16_t bx, int16_t by, uint8_t carve);
}

// ---------------- Bunkers Module ----------------
namespace Bunkers {
  int16_t Y;
  static const int16_t X[NUM] PROGMEM = { 10, 50, 90 };
  static uint32_t rows[NUM][H];

  static inline uint32_t initialMaskRow(uint8_t r){
    if (r < 2){
      uint32_t m = 0;
      for (uint8_t c = 0; c < W; ++c){ if ((c % 6) < 3) m |= (1UL << c); }
      return m;
    } else { return (1UL << W) - 1UL; }
  }
  static inline void reset(){
    Y = Player::Y - H - 3;
    for (uint8_t i=0;i<NUM;i++) for (uint8_t r=0;r<H;r++) rows[i][r] = initialMaskRow(r);
  }
  static inline void draw(){
    for (uint8_t i=0;i<NUM;i++){
      int16_t bx = (int16_t)pgm_read_word(&X[i]);
      for (uint8_t r=0;r<H;r++){
        uint32_t m = rows[i][r]; if (!m) continue;
        for (uint8_t c=0;c<W;c++) if (m & (1UL<<c)) display.drawPixel(bx + c, Y + r, SSD1306_WHITE);
      }
    }
  }
  static inline void carveNxN(uint8_t i, uint8_t cx, uint8_t cy, uint8_t n){
    for (uint8_t dy=0; dy<n; ++dy){
      uint8_t yy = cy + dy; if (yy >= H) break;
      for (uint8_t dx=0; dx<n; ++dx){
        uint8_t xx = cx + dx; if (xx >= W) break;
        rows[i][yy] &= ~(1UL << xx);
      }
    }
  }
  static inline bool collideEnemyBulletAndCarve(int16_t bx, int16_t by, uint8_t carve){
    for (uint8_t k=0; k<3; ++k){
      int16_t py = by + k;
      for (uint8_t i=0;i<NUM;i++){
        int16_t lx = bx - (int16_t)pgm_read_word(&X[i]);
        int16_t ly = py - Y;
        if (lx >= 0 && lx < W && ly >= 0 && ly < H){
          if (rows[i][ly] & (1UL << lx)){ carveNxN(i, (uint8_t)lx, (uint8_t)ly, carve); return true; }
        }
      }
    }
    return false;
  }
  static inline bool collideBulletAndCarve(int16_t bx, int16_t by){
    for (int8_t k=2; k>=0; --k){
      int16_t py = by - k;
      for (uint8_t i=0;i<NUM;i++){
        int16_t lx = bx - (int16_t)pgm_read_word(&X[i]);
        int16_t ly = py - Y;
        if (lx >= 0 && lx < W && ly >= 0 && ly < H){
          if (rows[i][ly] & (1UL << lx)){ carveNxN(i, (uint8_t)lx, (uint8_t)ly, 2); return true; }
        }
      }
    }
    return false;
  }

  // Progressive rebuild animation during wave pause.
  // Draws target bunker shape in BLOCK x BLOCK tiles across all bunkers simultaneously.
  static inline void drawRebuildAnim(uint16_t elapsedMs){
    const uint8_t BLOCK = 3;
    // compute blocks grid
    uint8_t bxCount = (W + BLOCK - 1) / BLOCK;
    uint8_t byCount = (H + BLOCK - 1) / BLOCK;
    uint16_t perBunkerBlocks = (uint16_t)bxCount * (uint16_t)byCount;
    uint16_t totalBlocks = (uint16_t)NUM * perBunkerBlocks;
    if (totalBlocks == 0) return;
    // how many blocks to reveal
    uint16_t reveal = (uint16_t)(((uint32_t)elapsedMs * totalBlocks) / 1500);
    if (reveal > totalBlocks) reveal = totalBlocks;

    // Clear nothing here; caller already cleared and draws HUD/banner.

    uint16_t shown = 0;
    // iterate block index order: by rows (y), then cols (x); for each block index apply to all bunkers to make them build together
    for (int16_t by = (int16_t)byCount - 1; by >= 0; --by){
      for (uint8_t bx = 0; bx < bxCount; ++bx){
        for (uint8_t bi = 0; bi < NUM; ++bi){
          if (shown >= reveal) return;
          int16_t baseX = (int16_t)pgm_read_word(&X[bi]);
          int16_t baseY = Y;
          // draw BLOCK x BLOCK sub-rect clipped to W,H and masked by initial target shape
          uint8_t x0 = (uint8_t)(bx * BLOCK);
          uint8_t y0 = (uint8_t)(by * BLOCK);
          for (uint8_t dy=0; dy<BLOCK; ++dy){
            uint8_t yy = (uint8_t)(y0 + dy);
            if (yy >= H) break;
            uint32_t rowMask = initialMaskRow(yy);
            for (uint8_t dx=0; dx<BLOCK; ++dx){
              uint8_t xx = (uint8_t)(x0 + dx);
              if (xx >= W) break;
              if (rowMask & (1UL << xx)){
                int16_t px = baseX + xx;
                int16_t py = baseY + yy;
                if ((uint16_t)px < SCREEN_WIDTH && (uint16_t)py < SCREEN_HEIGHT){
                  display.drawPixel(px, py, SSD1306_WHITE);
                }
              }
            }
          }
          shown++;
        }
      }
    }
  }
} // namespace Bunkers

// ---------------- HUD Module ----------------
namespace HUD {
  static const uint8_t HEART[5] PROGMEM = { 0b01010, 0b11111, 0b11111, 0b01110, 0b00100 };
  static const uint8_t W = 5, H = 5;

  static inline void drawHearts(uint8_t lives){
    int16_t totalW = lives * W + (lives ? (lives-1) : 0);
    int16_t x0 = SCREEN_WIDTH - totalW - 1, y0 = 0;
    for (uint8_t i=0;i<lives;i++){
      int16_t bx = x0 + i*(W+1);
      for (uint8_t r=0;r<H;r++){
        uint8_t row = pgm_read_byte(&HEART[r]);
        for (uint8_t c=0;c<W;c++) if (row & (1U << (W-1-c))) display.drawPixel(bx + c, y0 + r, SSD1306_WHITE);
      }
    }
  }
  static inline void drawScore(uint32_t s){ display.setCursor(0,0); display.print(s); }
  static inline void draw(uint32_t s, uint8_t lives){ drawScore(s); drawHearts(lives); }
} // namespace HUD

// ---------------- Barrel Module ----------------
namespace Barrel {
  static const uint8_t W = 7, H = 7;
  static const int Y = 0;
  static const uint16_t MOVE_INTERVAL_MS = 20;
  static const uint16_t ANIM_INTERVAL_MS = 250;
  static const uint16_t FIRST_DELAY_MS   = 8000;
  static const uint16_t RESPAWN_MIN_MS   = 6000;
  static const uint16_t RESPAWN_MAX_MS   = 12000;

  static int16_t x;
  static int8_t  dx;
  static bool    active;
  static uint16_t lastMoveMs16, lastAnimMs16, nextSpawnAt16;
  static bool phase;

  static const uint8_t FRAME_A[7] PROGMEM = { 62,73,73,73,73,73,62 };
  static const uint8_t FRAME_B[7] PROGMEM = { 62,85,85,85,85,85,62 };

  static inline uint16_t rndRespawnDelay(){ return (uint16_t)(RESPAWN_MIN_MS + (uint16_t)random((uint16_t)(RESPAWN_MAX_MS - RESPAWN_MIN_MS + 1))); }
  static inline void scheduleSpawn(uint16_t baseDelay){ nextSpawnAt16 = (uint16_t)(now16() + baseDelay); active = false; }
  static inline void spawn(){
    if (random(2) == 0){ x = -W; dx = +1; } else { x = SCREEN_WIDTH; dx = -1; }
    active = true; lastMoveMs16 = lastAnimMs16 = now16(); phase = false;
  }
  static inline void reset(){ phase=false; active=false; x=-W; dx=+1; lastMoveMs16=lastAnimMs16=now16(); scheduleSpawn(FIRST_DELAY_MS); }
  static inline void handle(){
    uint16_t n = now16();
    if (!active){ if ((uint16_t)(n - nextSpawnAt16) < 0x8000u) spawn(); return; }
    if ((uint16_t)(n - lastMoveMs16) >= MOVE_INTERVAL_MS){
      x += dx; lastMoveMs16 = n;
      if (dx > 0){ if (x > SCREEN_WIDTH) scheduleSpawn(rndRespawnDelay()); }
      else { if ((x + W) < 0) scheduleSpawn(rndRespawnDelay()); }
    }
    if ((uint16_t)(n - lastAnimMs16) >= ANIM_INTERVAL_MS){ phase = !phase; lastAnimMs16 = n; }
  }
  static inline void draw(){
    if (!active) return;
    const uint8_t* f = phase ? FRAME_B : FRAME_A;
    for (uint8_t r=0;r<H;r++){
      uint8_t m = pgm_read_byte(&f[r]);
      for (uint8_t c=0;c<W;c++) if (m & (1U<<c)){
        int16_t px = x + c; if ((uint16_t)px < SCREEN_WIDTH) display.drawPixel(px, Y + r, SSD1306_WHITE);
      }
    }
  }static inline bool hitTestAndConsume(int16_t bx, int16_t by);
} // namespace Barrel

// ---------------- Enemies (Orcs) ----------------
namespace Enemies {
  static const uint8_t TYPE_ORC1 = 1; // 10 pts
  static const uint8_t TYPE_ORC2 = 2; // 15 pts
  static const uint8_t TYPE_ORC3 = 3; // 25 pts

  static const uint8_t H = 6;
  static const uint16_t ORC1_ROWS[H] PROGMEM = { 68,124,238,455,511,254 }; // 9x6
  static const uint16_t ORC2_ROWS[H] PROGMEM = { 68,124,238,455,387,254 }; // 9x6
  static const uint16_t ORC3_ROWS[H] PROGMEM = { 248,136,428,1935,2047,508 }; // 11x6
  static const uint8_t  ORC1_W = 9, ORC2_W = 9, ORC3_W = 11;

  static const uint8_t ORCS_PER_ROW = 8;
  static const uint8_t GAP_X = 4;
  static const uint8_t CELL_W = ORC3_W + GAP_X;

  // Dynamic move interval (ms): faster when fewer orcs remain
  static const uint16_t MOVE_INTERVAL_MIN_MS = 40;  // fastest
  static const uint16_t MOVE_INTERVAL_MAX_MS = 110; // slowest

  static const uint16_t BLINK_INTERVAL_MS = 250;
  static const uint16_t CASCADE_GAP_MS   = 500;
  static const uint16_t SPAWN_GAP_MS     = 720;
  static const uint16_t DESC_A = 96;
  static const uint16_t DESC_B = 12;

  static const uint8_t FX_W = 5, FX_H = 5;
  static const uint8_t FX_ROWS[FX_H] PROGMEM = { 17, 10, 4, 10, 17 };

  struct FX { int16_t x, y; uint16_t expireAt16; bool active; };
  static FX fx[6];

  static int16_t stepY[4];
  static uint8_t gStepOccMask = 0; // bit per step (0..3)

  static uint8_t alivePeak = 1; // highest alive simultaneously (baseline for scaling)

  static inline uint8_t widthOf(uint8_t type){ return (type==TYPE_ORC3)?ORC3_W:((type==TYPE_ORC2)?ORC2_W:ORC1_W); }
  static inline const uint16_t* rowsOf(uint8_t type){ return (type==TYPE_ORC3)?ORC3_ROWS:((type==TYPE_ORC2)?ORC2_ROWS:ORC1_ROWS); }
  static inline uint8_t pointsOf(uint8_t type){ return (type==TYPE_ORC3)?25:((type==TYPE_ORC2)?15:10); }
  static inline uint8_t bunkerCarveOf(uint8_t type){ return (type==TYPE_ORC3)?4:((type==TYPE_ORC2)?3:2); }

  static const uint8_t ORC_SIDE_BLINK_Y0 = 3;

  enum RowFlags : uint8_t {
    RF_ACTIVE        = 1<<0,
    RF_DESCENDING    = 1<<1,
    RF_SCHEDULED     = 1<<2,
    RF_BLINKPHASE    = 1<<3,
    RF_HAS_HOLES     = 1<<4,
    RF_REGROUPING    = 1<<5,
    RF_ANCHOR_LEFT   = 1<<6,
    RF_PENDING_DESC  = 1<<7
  };

  struct Row {
    int16_t x;
    int16_t y;
    int8_t  step;
    int8_t  dx;
    uint16_t lastMs16;
    uint16_t blinkMs16;
    uint16_t schedAt16;
    uint16_t lastSlideMs16;
    uint8_t  aliveMask;
    uint8_t  slideTickAlt;
    uint8_t  type; // 1/2/3
    uint8_t  flags; // RowFlags
    uint8_t slotToJ[ORCS_PER_ROW];
    uint8_t slidePos[ORCS_PER_ROW];
  };

  static Row rows[4];

  // --- Spawn plan ---
  static const uint8_t MAX_PLAN = 24;
  static uint8_t planTypes[MAX_PLAN], planLen, planIdx;
  static uint8_t totalToSpawn, spawned;
  static uint16_t lastSpawnCheckMs16, spawnCooldownUntil16;
  static bool spawningEnabled;

  static inline void computeSteps(){
    int16_t top = 9;
    int16_t bottom = Bunkers::Y - H - 2;
    for (uint8_t i=0;i<4;i++) stepY[i] = top + (int32_t)(bottom - top) * i / 3;
  }

  static inline uint8_t countAliveInField(){
    uint8_t a = 0;
    for (uint8_t i=0;i<4;i++){
      Row& r = rows[i]; if (!(r.flags & RF_ACTIVE)) continue;
      uint8_t m = r.aliveMask;
      // popcount 8-bit
      m = m - ((m >> 1) & 0x55);
      m = (m & 0x33) + ((m >> 2) & 0x33);
      a += (uint8_t)((m + (m >> 4)) & 0x0F);
    }
    if (a == 0) a = 1;
    if (a > alivePeak) alivePeak = a;
    return a;
  }

  static inline uint16_t moveIntervalMs(){
    uint8_t a = countAliveInField();
    uint8_t peak = alivePeak; if (peak < 1) peak = 1;
    if (peak == 1) return MOVE_INTERVAL_MIN_MS;
    uint16_t range = (uint16_t)(MOVE_INTERVAL_MAX_MS - MOVE_INTERVAL_MIN_MS);
    uint16_t t = (uint16_t)(a - 1) * range / (uint16_t)(peak - 1);
    return (uint16_t)(MOVE_INTERVAL_MIN_MS + t);
  }

  static inline void fxAdd(int16_t x, int16_t y, uint16_t durMs){
    for (uint8_t i=0;i<6;i++){
      if (!fx[i].active){
        fx[i].active = true; fx[i].x = x; fx[i].y = y; fx[i].expireAt16 = (uint16_t)(now16() + durMs);
        return;
      }
    }
  }
  static inline void fxDrawAndSweep(){
    uint16_t n = now16();
    for (uint8_t i=0;i<6;i++){
      if (!fx[i].active) continue;
      if ((uint16_t)(n - fx[i].expireAt16) < 0x8000u){ fx[i].active = false; continue; }
      for (uint8_t r=0;r<FX_H;r++){
        uint8_t m = pgm_read_byte(&FX_ROWS[r]);
        for (uint8_t c=0;c<FX_W;c++){
          if (m & (1U<<c)){
            int16_t px = fx[i].x + c, py = fx[i].y + r;
            if ((uint16_t)px < SCREEN_WIDTH && (uint16_t)py < SCREEN_HEIGHT) display.drawPixel(px, py, SSD1306_WHITE);
          }
        }
      }
    }
  }

  static inline uint8_t popcount8(uint8_t m){ m = m - ((m >> 1) & 0x55); m = (m & 0x33) + ((m >> 2) & 0x33); return (uint8_t)((m + (m >> 4)) & 0x0F); }

  static inline void clearRows(){
    for (uint8_t i=0;i<4;i++){
      Row& r = rows[i];
      r.flags = 0; r.dx = 0; r.aliveMask = 0; r.type = TYPE_ORC1; r.step = 0;
    }
    gStepOccMask = 0;
  }

  static inline void initMapping(Row& r){
    for (uint8_t s=0;s<ORCS_PER_ROW;s++){ r.slotToJ[s] = s; r.slidePos[s] = (uint8_t)(s * CELL_W); }
  }

  static inline void spawnRow(uint8_t idx, uint8_t type){
    Row& r = rows[idx];
    uint8_t w = widthOf(type);
    int16_t rowPixelW = (int16_t)((ORCS_PER_ROW-1)*CELL_W + w);
    r.x = (SCREEN_WIDTH - rowPixelW) / 2; if (r.x < 0) r.x = 0;
    r.step = 0; computeSteps(); r.y = stepY[0] - 3;
    r.dx = 0; r.lastMs16 = r.blinkMs16 = r.lastSlideMs16 = now16();
    r.flags = RF_ACTIVE | RF_DESCENDING;
    r.aliveMask = 0xFF; r.slideTickAlt = 0;
    r.type = type;
    initMapping(r);
  }

  static inline bool stepFree(uint8_t s){ return (gStepOccMask & (1<<s)) == 0; }
  static inline void claimStep(uint8_t s){ gStepOccMask |= (1<<s); }
  static inline void freeStep(uint8_t s){ gStepOccMask &= ~(1<<s); }

  static inline void buildPlan(uint8_t waveNo){
    uint8_t w = waveNo;
    uint8_t c1 = (uint8_t)(3 + (w-1));
    uint8_t c2 = (uint8_t)((w-1)/2);
    uint8_t c3 = (uint8_t)((w-1)/3);
    planLen = 0;
    for (uint8_t i=0;i<c1 && planLen<MAX_PLAN;i++) planTypes[planLen++] = TYPE_ORC1;
    for (uint8_t i=0;i<c2 && planLen<MAX_PLAN;i++) planTypes[planLen++] = TYPE_ORC2;
    for (uint8_t i=0;i<c3 && planLen<MAX_PLAN;i++) planTypes[planLen++] = TYPE_ORC3;
    totalToSpawn = planLen; planIdx = 0;
  }

  static inline void reset(uint8_t waveNo){
    computeSteps(); clearRows();
    for (uint8_t i=0;i<6;i++) fx[i].active=false;
    buildPlan(waveNo);
    spawned = 0;
    lastSpawnCheckMs16 = now16();
    spawnCooldownUntil16 = now16();
    spawningEnabled = false;
    alivePeak = 1;
  }

  static inline void setSpawningEnabled(bool en){ spawningEnabled = en; }

  static inline uint8_t nextTypeForSpawn(){ return (planIdx >= planLen) ? TYPE_ORC1 : planTypes[planIdx++]; }

  static inline void trySpawnMore(){
    if (!spawningEnabled || spawned >= totalToSpawn || !stepFree(0)) return;
    uint16_t n = now16();
    if (!((uint16_t)(n - spawnCooldownUntil16) < 0x8000u)) return;
    for (uint8_t i=0;i<4;i++){
      if (!(rows[i].flags & RF_ACTIVE)){
        spawnRow(i, nextTypeForSpawn()); spawned++; claimStep(0); break;
      }
    }
  }

  static inline void forceSpawnOneRow(){
    if (!spawningEnabled || spawned >= totalToSpawn || !stepFree(0)) return;
    for (uint8_t i=0;i<4;i++){
      if (!(rows[i].flags & RF_ACTIVE)){
        spawnRow(i, nextTypeForSpawn()); spawned++; claimStep(0);
        spawnCooldownUntil16 = (uint16_t)(now16() + SPAWN_GAP_MS);
        break;
      }
    }
  }

  static inline uint8_t bottomMostStep(){
    int8_t best = -1;
    for (uint8_t i=0;i<4;i++){ if (rows[i].flags & RF_ACTIVE){ if (rows[i].step > best) best = rows[i].step; } }
    return (best < 0) ? 0 : (uint8_t)best;
  }

  static inline void scheduleCascadeFrom(uint8_t baseStep){
    uint16_t t = now16();
    uint16_t gap = CASCADE_GAP_MS;
    for (int8_t s = (int8_t)baseStep; s >= 0; --s){
      for (uint8_t i=0;i<4;i++){
        Row& r = rows[i];
        if ((r.flags & RF_ACTIVE) && r.step == s && !(r.flags & (RF_DESCENDING|RF_REGROUPING))){
          r.flags |= RF_SCHEDULED;
          r.schedAt16 = (uint16_t)(t + gap);
          gap = (uint16_t)(gap + CASCADE_GAP_MS);
          break;
        }
      }
    }
  }

  static inline uint8_t findSlotOfJ(const Row& r, uint8_t j){
    for (uint8_t s=0;s<ORCS_PER_ROW;s++) if (r.slotToJ[s] == j) return s;
    return 255;
  }

  static inline void startRegroup(Row& r, bool anchorLeft){
    r.flags |= RF_REGROUPING;
    if (anchorLeft) r.flags |= RF_ANCHOR_LEFT; else r.flags &= ~RF_ANCHOR_LEFT;
    r.lastSlideMs16 = now16();
    r.slideTickAlt = 0;
    for (uint8_t j=0;j<ORCS_PER_ROW;j++){
      if (r.aliveMask & (1U<<j)){
        uint8_t s = findSlotOfJ(r, j);
        r.slidePos[j] = (uint8_t)(s * CELL_W);
      }
    }
  }

  static inline void finishRegroup(Row& r){
    uint8_t nAlive = popcount8(r.aliveMask);
    if (nAlive == 0){ r.flags &= ~(RF_REGROUPING|RF_HAS_HOLES); return; }
    uint8_t k=0;
    for (uint8_t s=0; s<ORCS_PER_ROW; ++s){
      uint8_t j = r.slotToJ[s];
      if (j!=255 && (r.aliveMask & (1U<<j))) r.slotToJ[k++] = j;
    }
    while (k<ORCS_PER_ROW) r.slotToJ[k++] = 255;
    for (uint8_t s2=0;s2<ORCS_PER_ROW;s2++){
      uint8_t j2 = r.slotToJ[s2];
      if (j2!=255) r.slidePos[j2] = (uint8_t)(s2 * CELL_W);
    }

    uint8_t w = widthOf(r.type);
    int16_t groupW = (int16_t)((nAlive-1)*CELL_W + w);
    int16_t oldLeft = 32767, oldRight = -32768;
    for (uint8_t j=0;j<ORCS_PER_ROW;j++){
      if (!(r.aliveMask & (1U<<j))) continue;
      int16_t L = r.x + (int16_t)r.slidePos[j];
      int16_t R = L + w;
      if (L < oldLeft) oldLeft = L;
      if (R > oldRight) oldRight = R;
    }
    if (r.flags & RF_ANCHOR_LEFT) r.x = oldLeft; else r.x = (int16_t)(oldRight - groupW);
    if (r.x < 0) r.x = 0;
    int16_t maxX = SCREEN_WIDTH - groupW; if (r.x > maxX) r.x = maxX;

    r.flags &= ~(RF_REGROUPING|RF_HAS_HOLES);
    if (r.flags & RF_PENDING_DESC){
      if (r.step < 3 && stepFree(r.step + 1)){
        freeStep(r.step); r.step++; r.flags |= RF_DESCENDING; claimStep(r.step);
        spawnCooldownUntil16 = (uint16_t)(now16() + SPAWN_GAP_MS);
        if (r.step == bottomMostStep()){ if (r.step > 0) scheduleCascadeFrom(r.step - 1); }
      }
      r.flags &= ~RF_PENDING_DESC;
    }
    r.dx = (r.flags & RF_ANCHOR_LEFT) ? +1 : -1;
  }

  static inline void updateRegroup(Row& r, uint16_t n){
    if (!(r.flags & RF_REGROUPING)) return;
    uint16_t mi = moveIntervalMs();
    if ((uint16_t)(n - r.lastSlideMs16) < mi) return;
    r.lastSlideMs16 = n;

    uint8_t stepPx = (r.slideTickAlt ^= 1) ? 3 : 2;

    bool allDone = true;
    uint8_t nAlive = popcount8(r.aliveMask);
    if (nAlive == 0){ r.flags &= ~(RF_REGROUPING|RF_HAS_HOLES); return; }

    uint8_t rank[ORCS_PER_ROW]; uint8_t rk=0;
    for (uint8_t s=0;s<ORCS_PER_ROW;s++){
      uint8_t j = r.slotToJ[s];
      if (j!=255 && (r.aliveMask & (1U<<j))){ rank[j] = rk++; }
    }

    for (uint8_t j=0;j<ORCS_PER_ROW;j++){
      if (!(r.aliveMask & (1U<<j))) continue;
      int16_t target = (int16_t)rank[j] * CELL_W;
      int16_t cur = r.slidePos[j];
      if (cur < target){
        int16_t d = target - cur; uint8_t mv = (uint8_t)((d < stepPx) ? d : stepPx);
        r.slidePos[j] = (uint8_t)(cur + mv); if (mv) allDone = false;
      } else if (cur > target){
        int16_t d = cur - target; uint8_t mv = (uint8_t)((d < stepPx) ? d : stepPx);
        r.slidePos[j] = (uint8_t)(cur - mv); if (mv) allDone = false;
      }
    }

    int16_t w = 0;
    for (uint8_t j=0;j<ORCS_PER_ROW;j++){
      if (!(r.aliveMask & (1U<<j))) continue;
      int16_t right = (int16_t)r.slidePos[j] + widthOf(r.type);
      if (right > w) w = right;
    }
    if (r.x + w > SCREEN_WIDTH) r.x = SCREEN_WIDTH - w;
    if (r.x < 0) r.x = 0;

    if (allDone) finishRegroup(r);
  }

  static inline void handleRow(uint8_t i){
    Row& r = rows[i]; if (!(r.flags & RF_ACTIVE)) return;
    uint16_t n = now16();

    if ((r.flags & RF_SCHEDULED) && !(r.flags & (RF_DESCENDING|RF_REGROUPING))){
      if ((uint16_t)(n - r.schedAt16) < 0x8000u){
        if (r.step < 3 && stepFree(r.step + 1)){
          freeStep(r.step); r.step++; r.flags |= RF_DESCENDING; claimStep(r.step);
          spawnCooldownUntil16 = (uint16_t)(now16() + SPAWN_GAP_MS);
        }
        r.flags &= ~RF_SCHEDULED;
      }
    }

    updateRegroup(r, n);

    uint16_t mi = moveIntervalMs();
    if ((uint16_t)(n - r.lastMs16) < mi) return;
    r.lastMs16 = n;

    if (r.flags & RF_DESCENDING){
      computeSteps();
      if (r.y < stepY[r.step]) r.y += 1;
      r.flags ^= RF_BLINKPHASE;
      if (r.y >= stepY[r.step]){
        r.y = stepY[r.step];
        if (r.dx == 0) r.dx = (random(2) == 0) ? -1 : +1;
        r.flags &= ~RF_DESCENDING;
        claimStep(r.step);
      }
      return;
    }

    r.x += r.dx;
    r.flags ^= RF_BLINKPHASE;

    bool bounced = false, hitLeft = false, hitRight = false;
    int16_t rw = 0;
    for (uint8_t s=0;s<ORCS_PER_ROW;s++){
      uint8_t j = r.slotToJ[s]; if (j==255 || !(r.aliveMask & (1U<<j))) continue;
      int16_t right = (int16_t)(s * CELL_W) + widthOf(r.type);
      if (right > rw) rw = right;
    }
    if (r.flags & RF_REGROUPING){
      rw = 0;
      for (uint8_t j=0;j<ORCS_PER_ROW;j++){
        if (!(r.aliveMask & (1U<<j))) continue;
        int16_t right = (int16_t)r.slidePos[j] + widthOf(r.type);
        if (right > rw) rw = right;
      }
    }

    if (r.x <= 0){ r.x = 0; hitLeft = true; bounced = true; }
    else if ((r.x + rw) >= SCREEN_WIDTH){ r.x = SCREEN_WIDTH - rw; hitRight = true; bounced = true; }

    if (bounced){
      if ((r.flags & RF_HAS_HOLES) && !(r.flags & RF_REGROUPING)){
        if (r.step < 3 && stepFree(r.step + 1)) r.flags |= RF_PENDING_DESC;
        if (hitLeft){ r.dx = +1; startRegroup(r, true); } else { startRegroup(r, false); }
      } else {
        r.dx = hitLeft ? +1 : -1;
        if (r.step < 3 && stepFree(r.step + 1)){
          freeStep(r.step); r.step++; r.flags |= RF_DESCENDING; claimStep(r.step);
          spawnCooldownUntil16 = (uint16_t)(now16() + SPAWN_GAP_MS);
          if (r.step == bottomMostStep()){ if (r.step > 0) scheduleCascadeFrom(r.step - 1); }
        }
      }
    }
  }

  static inline void handle(){
    if ((uint16_t)(now16() - lastSpawnCheckMs16) >= 50){ trySpawnMore(); lastSpawnCheckMs16 = now16(); }
    for (uint8_t i=0;i<4;i++) handleRow(i);
  }

  static inline void drawOrcAt(int16_t ox, int16_t oy, uint8_t type){
    const uint16_t* rowsP = rowsOf(type);
    uint8_t w = widthOf(type);
    for (uint8_t r=0;r<H;r++){
      uint16_t m = pgm_read_word(&rowsP[r]);
      for (uint8_t c=0;c<w;c++){
        if (m & (1U<<c)){
          int16_t px = ox + c, py = oy + r;
          if ((uint16_t)px < SCREEN_WIDTH && (uint16_t)py < SCREEN_HEIGHT) display.drawPixel(px, py, SSD1306_WHITE);
        }
      }
    }
  }

  static inline void draw(){
    for (uint8_t i=0;i<4;i++){
      Row& r = rows[i]; if (!(r.flags & RF_ACTIVE)) continue;
      bool showSideBlink = (!(r.flags & RF_DESCENDING) && r.dx != 0 && (r.flags & RF_BLINKPHASE));
      for (uint8_t s=0;s<ORCS_PER_ROW;s++){
        uint8_t j = r.slotToJ[s];
        if (j==255 || !(r.aliveMask & (1U<<j))) continue;
        int16_t leftOff = (r.flags & RF_REGROUPING) ? r.slidePos[j] : (int16_t)(s * CELL_W);
        int16_t baseX = r.x + leftOff;
        drawOrcAt(baseX, r.y, r.type);
        if (showSideBlink){
          int16_t bx = (r.dx > 0) ? (baseX + (int16_t)widthOf(r.type)) : (baseX - 1);
          if ((uint16_t)bx < SCREEN_WIDTH){
            if (r.type == TYPE_ORC3){ display.drawPixel(bx, r.y + ORC_SIDE_BLINK_Y0 + 1, SSD1306_WHITE); }
            else { display.drawPixel(bx, r.y + ORC_SIDE_BLINK_Y0, SSD1306_WHITE); display.drawPixel(bx, r.y + ORC_SIDE_BLINK_Y0 + 1, SSD1306_WHITE); }
          }
        }
      }
      if (r.flags & RF_DESCENDING){
        uint16_t mask = (r.flags & RF_BLINKPHASE) ? DESC_B : DESC_A;
        int16_t yb = r.y + H;
        if ((uint16_t)yb < SCREEN_HEIGHT){
          for (uint8_t s=0;s<ORCS_PER_ROW;s++){
            uint8_t j = r.slotToJ[s]; if (j==255 || !(r.aliveMask & (1U<<j))) continue;
            int16_t base = (r.flags & RF_REGROUPING) ? r.slidePos[j] : (int16_t)(s * CELL_W);
            for (uint8_t c=0;c<widthOf(r.type);c++){
              if (mask & (1U<<c)){
                int16_t px = r.x + base + c; if ((uint16_t)px < SCREEN_WIDTH) display.drawPixel(px, yb, SSD1306_WHITE);
              }
            }
          }
        }
      }
    }
    fxDrawAndSweep();
  }

  static inline uint8_t hitTestAndKill(int16_t bx, int16_t by){
    for (uint8_t i=0;i<4;i++){
      Row& r = rows[i]; if (!(r.flags & RF_ACTIVE)) continue;
      const uint16_t* rowsP = rowsOf(r.type); uint8_t w = widthOf(r.type);
      for (int8_t k=0;k<3;k++){
        int16_t py = by - k;
        int16_t ly = py - r.y; if (ly < 0 || ly >= H) continue;
        int16_t lx = bx - r.x; if (lx < 0) continue;
        for (uint8_t s=0;s<ORCS_PER_ROW;s++){
          uint8_t j = r.slotToJ[s]; if (j==255 || !(r.aliveMask & (1U<<j))) continue;
          int16_t left = (r.flags & RF_REGROUPING) ? r.slidePos[j] : (int16_t)(s * CELL_W);
          int16_t right = left + w - 1;
          if (lx >= left && lx <= right){
            uint16_t rowMask = pgm_read_word(&rowsP[ly]);
            uint8_t col = (uint8_t)(lx - left);
            if (rowMask & (1U<<col)){
              r.aliveMask &= ~(1U<<j);
              r.flags |= RF_HAS_HOLES;
              fxAdd(r.x + left + w/2 - 2, r.y + H/2 - 2, 250);
              if (r.aliveMask == 0){ freeStep(r.step); r.flags &= ~RF_ACTIVE; }
              return pointsOf(r.type);
            }
          }
        }
      }
    }
    return 0;
  }

  static inline bool allCleared(){
    if (spawned < totalToSpawn) return false;
    for (uint8_t i=0;i<4;i++) if (rows[i].flags & RF_ACTIVE) return false;
    return true;
  }

  static inline bool chooseRandomFiringOrc(int16_t &sx, int16_t &sy, uint8_t &typeOut){
    uint16_t seen = 0; int16_t pick_x=0, pick_y=0; uint8_t pick_type = TYPE_ORC1;
    for (uint8_t ri=0; ri<4; ++ri){
      Row &r = rows[ri]; if (!(r.flags & RF_ACTIVE) || (r.flags & RF_DESCENDING)) continue;
      uint8_t w = widthOf(r.type);
      for (uint8_t s=0; s<ORCS_PER_ROW; ++s){
        uint8_t j = r.slotToJ[s]; if (j==255 || !(r.aliveMask & (1U<<j))) continue;
        int16_t leftOff = (r.flags & RF_REGROUPING) ? r.slidePos[j] : (int16_t)(s*CELL_W);
        int16_t ox = r.x + leftOff, oy = r.y;
        bool blocked = false; int16_t l = ox, rgt = ox + w - 1;
        for (uint8_t r2=0; r2<4 && !blocked; ++r2){
          if (r2==ri) continue;
          Row &rr = rows[r2]; if (!(rr.flags & RF_ACTIVE)) continue; if (rr.y <= oy) continue;
          uint8_t w2 = widthOf(rr.type);
          for (uint8_t s2=0; s2<ORCS_PER_ROW; ++s2){
            uint8_t j2 = rr.slotToJ[s2]; if (j2==255 || !(rr.aliveMask & (1U<<j2))) continue;
            int16_t loff = (rr.flags & RF_REGROUPING) ? rr.slidePos[j2] : (int16_t)(s2*CELL_W);
            int16_t lx = rr.x + loff, rx = lx + w2 - 1;
            if (!(rx < l || lx > rgt)){ blocked = true; break; }
          }
        }
        if (!blocked){
          ++seen;
          if (seen == 1 || (uint16_t)random(seen) == 0){ pick_x = ox; pick_y = oy; pick_type = r.type; }
        }
      }
    }
    if (seen == 0) return false;
    sx = pick_x + widthOf(pick_type)/2; sy = pick_y + H; typeOut = pick_type; return true;
  }
} // namespace Enemies

// Implement PBullets sweep now that Enemies/Bunkers/Barrel exist
namespace PBullets {
  static inline uint8_t sweepCollisions(uint8_t (&hitMask)[MAX]){
    uint8_t gained = 0;
    for (uint8_t i=0;i<MAX;i++){
      hitMask[i]=0; if (!bs[i].a) continue;
      int16_t bx=bs[i].x, by=bs[i].y;
      if (Bunkers::collideBulletAndCarve(bx, by)){ hitMask[i]=1; continue; }
      if (Barrel::hitTestAndConsume(bx, by)){ gained += 50; hitMask[i]=1; continue; }
      uint8_t pts = Enemies::hitTestAndKill(bx, by);
      if (pts){ gained += pts; hitMask[i]=1; continue; }
    }
    for (uint8_t i=0;i<MAX;i++) if (hitMask[i]) bs[i].a=false;
    return gained;
  }
}

// Finish Barrel::hitTestAndConsume using shared Enemies FX pool (duration=1000ms)
namespace Barrel {
  static inline bool hitTestAndConsume(int16_t bx, int16_t by){
    if (!active) return false;
    const uint8_t* f = phase ? FRAME_B : FRAME_A;
    for (int8_t k=0;k<3;k++){
      int16_t py = by - k;
      int16_t lx = bx - x;
      int16_t ly = py - Y;
      if (lx >= 0 && lx < W && ly >= 0 && ly < H){
        uint8_t row = pgm_read_byte(&f[ly]);
        if (row & (1U<<lx)){
          scheduleSpawn(rndRespawnDelay());
          int16_t cx = x + W/2 - 2, cy = Y + H/2 - 2;
          Enemies::fxAdd(cx, cy, 1000); // 1s "X" using shared pool
          return true;
        }
      }
    }
    return false;
  }
} // namespace Barrel

// ---------------- Enemy Bullets ----------------
namespace EnemyBullets {
  static const uint8_t MAX_BULLETS = 3;
  static const uint16_t MOVE_INTERVAL_MS = 30;
  static const int8_t   DY = 2;
  static const uint16_t FIRE_MIN_MS = 800;
  static const uint16_t FIRE_MAX_MS = 1600;

  struct Bullet { int16_t x, y; uint16_t lastMs16; uint8_t carve; bool a; };
  static Bullet b[MAX_BULLETS];
  static uint16_t nextFireAt16;

  static inline uint16_t rndFireDelay(){ return (uint16_t)(FIRE_MIN_MS + (uint16_t)random((uint16_t)(FIRE_MAX_MS - FIRE_MIN_MS + 1))); }

  static inline void reset(){ for (uint8_t i=0;i<MAX_BULLETS;i++) b[i].a=false; nextFireAt16 = (uint16_t)(now16() + rndFireDelay()); }

  static inline void spawnAt(int16_t sx, int16_t sy, uint8_t carve){
    for (uint8_t i=0;i<MAX_BULLETS;i++){ if (!b[i].a){ b[i].a=true; b[i].x=sx; b[i].y=sy; b[i].carve=carve; b[i].lastMs16=now16(); return; } }
  }
  static inline uint8_t activeCount(){ uint8_t c=0; for(uint8_t i=0;i<MAX_BULLETS;i++) if (b[i].a) ++c; return c; }

  static inline void tryAutoFire(){
    uint16_t n = now16();
    if ((uint16_t)(n - nextFireAt16) >= 0x8000u) return;
    nextFireAt16 = (uint16_t)(n + rndFireDelay());
    if (activeCount() >= MAX_BULLETS) return;
    int16_t sx, sy; uint8_t typeF;
    if (Enemies::chooseRandomFiringOrc(sx, sy, typeF)){
      uint8_t carve = Enemies::bunkerCarveOf(typeF);
      spawnAt(sx, sy, carve);
    }
  }

  static inline bool hitPlayerAndApply(int16_t bx, int16_t by){
    if (Player::isDead()) return false;
    int16_t px = Player::x(), pw = Player::width();
    const int16_t P_Y = SCREEN_HEIGHT - 7, P_H = 7;
    int16_t py0 = P_Y, py1 = P_Y + P_H - 1;
    if (bx < px || bx > px + pw - 1) return false;
    if ( (by     >= py0 && by     <= py1) ||
         (by + 1 >= py0 && by + 1 <= py1) ||
         (by + 2 >= py0 && by + 2 <= py1) ){
      if (!Player::isInvuln()) Player::takeDamage();
      return true;
    }
    return false;
  }

  static inline void handle(){
    tryAutoFire();
    uint16_t n = now16();
    for (uint8_t i=0;i<MAX_BULLETS;i++){
      if (!b[i].a) continue;
      if ((uint16_t)(n - b[i].lastMs16) < MOVE_INTERVAL_MS) continue;
      b[i].lastMs16 = n;
      b[i].y += DY;
      if (Bunkers::collideEnemyBulletAndCarve(b[i].x, b[i].y, b[i].carve)){ b[i].a = false; continue; }
      if (hitPlayerAndApply(b[i].x, b[i].y)){ b[i].a = false; continue; }
      if (b[i].y > (SCREEN_HEIGHT - 1)) b[i].a = false;
    }
  }

  static inline void draw(){
    for (uint8_t i=0;i<MAX_BULLETS;i++){
      if (!b[i].a) continue;
      int16_t x = b[i].x, y = b[i].y;
      if ((uint16_t)x < SCREEN_WIDTH){
        if ((uint16_t)y < SCREEN_HEIGHT) display.drawPixel(x, y, SSD1306_WHITE);
        int16_t y1 = y+1, y2 = y+2;
        if ((uint16_t)y1 < SCREEN_HEIGHT) display.drawPixel(x, y1, SSD1306_WHITE);
        if ((uint16_t)y2 < SCREEN_HEIGHT) display.drawPixel(x, y2, SSD1306_WHITE);
      }
    }
  }
} // namespace EnemyBullets

// ---- Utils ----
static inline void drawCenteredText(const __FlashStringHelper* s, int16_t y){
  PGM_P p = reinterpret_cast<PGM_P>(s);
  size_t len = strlen_P(p);
  int16_t x = (SCREEN_WIDTH - (int)len * 6) / 2; if (x < 0) x = 0;
  display.setCursor(x, y); display.print(s);
}
static inline void drawCenteredTextSize(const __FlashStringHelper* s, int16_t y, uint8_t sz){
  PGM_P p = reinterpret_cast<PGM_P>(s);
  size_t len = strlen_P(p);
  int w = (int)len * 6 * (int)sz;
  int16_t x = (SCREEN_WIDTH - w) / 2; if (x < 0) x = 0;
  display.setTextSize(sz); display.setCursor(x, y); display.print(s); display.setTextSize(1);
}static inline void drawCenteredScoreLabel(uint32_t v, int16_t y){
  char num[12]; uint8_t n=0; uint32_t t=v;
  if (t==0){ num[n++]='0'; } else { char tmp[12]; uint8_t tt=0; while(t>0 && tt<11){ tmp[tt++]='0'+(t%10); t/=10; } while(tt>0){ num[n++]=tmp[--tt]; } }
  num[n]=0;
  display.setCursor((SCREEN_WIDTH - (7+ n)*6)/2, y);
  display.print(F("Score: "));
  display.print(num);
}

// EEPROM
static inline void saveSignature(){ EEPROM.update(EE_ADDR_SIG_LO, (uint8_t)(EE_SIG & 0xFF)); EEPROM.update(EE_ADDR_SIG_HI, (uint8_t)(EE_SIG >> 8)); }
static inline bool signatureOk(){ uint16_t s = (uint16_t)EEPROM.read(EE_ADDR_SIG_LO) | ((uint16_t)EEPROM.read(EE_ADDR_SIG_HI) << 8); return s == EE_SIG; }
static inline uint32_t eeReadU32(int a){ return (uint32_t)EEPROM.read(a+0) | ((uint32_t)EEPROM.read(a+1)<<8) | ((uint32_t)EEPROM.read(a+2)<<16) | ((uint32_t)EEPROM.read(a+3)<<24); }
static inline void eeWriteU32(int a, uint32_t v){ EEPROM.update(a+0, (uint8_t)(v>>0)); EEPROM.update(a+1, (uint8_t)(v>>8)); EEPROM.update(a+2, (uint8_t)(v>>16)); EEPROM.update(a+3, (uint8_t)(v>>24)); }
static inline void loadHighScore(){ if (!signatureOk()){ gHighScore = 0; saveSignature(); eeWriteU32(EE_ADDR_HS, gHighScore); } else { gHighScore = eeReadU32(EE_ADDR_HS); } }
static inline void resetHighScore(){ gHighScore = 0; saveSignature(); eeWriteU32(EE_ADDR_HS, gHighScore); }

// Standby
void wakeISR(){}
static void enterStandby(){
  display.clearDisplay(); drawCenteredTextSize(F("Bye"), 28, 2); display.display(); delay(1000);
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  attachInterrupt(digitalPinToInterrupt(BTN_ENTER), wakeISR, LOW);
  ADCSRA &= ~(1 << ADEN); set_sleep_mode(SLEEP_MODE_PWR_DOWN); sleep_enable();
  noInterrupts(); EIFR = bit(INTF1); interrupts(); sleep_cpu();
  sleep_disable(); detachInterrupt(digitalPinToInterrupt(BTN_ENTER)); ADCSRA |= (1 << ADEN);
  while (digitalRead(BTN_ENTER) == LOW) { delay(5); }
  display.ssd1306_command(SSD1306_DISPLAYON); delay(10);
  display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setTextWrap(false); display.display();
  page = PAGE_START;
}

namespace Director {
  enum State : uint8_t { BANNER=0, DELAY=1, ACTIVE=2, PAUSE=3 };
  static State state;
  static uint8_t waveNo;
  static uint16_t stateUntil16;

  
  static const uint16_t PAUSE_MS = 1500;
static inline bool timeRemaining(uint16_t until){ return (uint16_t)(until - now16()) < 0x8000u; }
  static inline bool inPause(){ return state == PAUSE; }
  static inline uint16_t pauseElapsedMs(){
    if (state != PAUSE) return 0;
    uint16_t n = now16();
    uint16_t endAt = stateUntil16;
    uint16_t remaining = (uint16_t)(endAt - n);
    if (remaining >= 0x8000u) remaining = 0;
    uint16_t elapsed = (remaining >= PAUSE_MS) ? 0 : (uint16_t)(PAUSE_MS - remaining);
    return elapsed;
  }


  static inline void startFresh(){
    waveNo = 1; state = BANNER; stateUntil16 = (uint16_t)(now16() + 1000);
    Bunkers::reset(); Enemies::reset(waveNo); Enemies::setSpawningEnabled(false); PBullets::reset(); Barrel::reset();
  }
  static inline void nextWave(){
    waveNo++; state = BANNER; stateUntil16 = (uint16_t)(now16() + 1000);
    Bunkers::reset(); Enemies::reset(waveNo); Enemies::setSpawningEnabled(false); PBullets::reset(); Barrel::reset();
  }
  static inline void update(){
    if (state == BANNER){
      if (!timeRemaining(stateUntil16)){ state = DELAY; stateUntil16 = (uint16_t)(now16() + 1000); }
    } else if (state == DELAY){
      if (!timeRemaining(stateUntil16)){ state = ACTIVE; Enemies::setSpawningEnabled(true); Enemies::forceSpawnOneRow(); }
    } else if (state == ACTIVE){
      if (Enemies::allCleared()){ state = PAUSE; stateUntil16 = (uint16_t)(now16() + PAUSE_MS); }
    } else if (state == PAUSE){
      if (!timeRemaining(stateUntil16)){ nextWave(); }
    }
  }
  static inline void drawBanner(){
    if (state == BANNER || state == DELAY){
      // Build "Wave N" (no heap)
      char buf[12]; buf[0]='W';buf[1]='a';buf[2]='v';buf[3]='e';buf[4]=' ';
      uint8_t n = waveNo;
      if (n >= 100){ buf[5]='0'+(n/100)%10; buf[6]='0'+(n/10)%10; buf[7]='0'+(n%10); buf[8]=0; }
      else if (n >= 10){ buf[5]='0'+(n/10); buf[6]='0'+(n%10); buf[7]=0; }
      else { buf[5]='0'+n; buf[6]=0; }

      // Center metrics for size=2
      uint8_t len=0; while(buf[len]) len++;
      int w = len * 6 * 2;   // 6 px/char * size(2)
      int h = 8 * 2;
      int16_t x = (SCREEN_WIDTH - w)/2; if (x<0) x=0;
      int16_t y = (SCREEN_HEIGHT - h)/2; if (y<0) y=0;

      // Draw with drawChar size=2 (no print, no wrap), then scrub edges
      int16_t cx = x;
      for(uint8_t i=0;i<len;i++){
        display.drawChar(cx, y, buf[i], SSD1306_WHITE, SSD1306_BLACK, 2);
        cx += 6 * 2;
      }

      display.fillRect(SCREEN_WIDTH-8, SCREEN_HEIGHT-12, 8, 12, SSD1306_BLACK);
    }
  }
} 

// ---- Pages ----
static inline void drawHS(){
  // build number without String
  char num[12]; uint8_t n=0; uint32_t t=gHighScore;
  if (t==0){ num[n++]='0'; }
  else { char tmp[12]; uint8_t k=0; while(t && k<11){ tmp[k++]='0'+(t%10); t/=10; }
         while(k){ num[n++]=tmp[--k]; } }
  num[n]=0;

  // center horizontally: width = (len("HS: ")+digits)*6
  int16_t w = (4 + n) * 6;
  int16_t x = (SCREEN_WIDTH - w) / 2; if (x < 0) x = 0;

  display.setCursor(x, 57);
  display.print(F("HS: "));
  display.print(num);
}



static void pageStart(bool nextPressed, bool prevPressed, bool enterShort, bool enterLong){
  if (enterLong){ page = PAGE_MENU; display.clearDisplay(); display.display(); return; }
if (enterShort){ enterStandby(); return; }
if (gStartGate){ if (!nextPressed && !prevPressed) gStartGate = false; }
else { if (nextPressed){ page = PAGE_GAME; gGameGate = true; display.clearDisplay(); return; } else if (prevPressed){ page = PAGE_STORY; gStoryIdx = 0; display.clearDisplay(); return; } }
display.clearDisplay();
  // Background image
  display.drawBitmap(0, 0, CASTLE_START_BMP, 128, 64, SSD1306_WHITE);

  // Overlay HS
  // display.setCursor(0, 0); display.print(F("HS: ")); display.print(gHighScore);
  drawHS();

  if ((uint16_t)(now16() - blinkMs16) >= 500){ blinkMs16 = now16(); blinkOn = !blinkOn; }
  if (blinkOn){
    display.fillTriangle(29,47,  29,51,  24,49, SSD1306_WHITE);
    display.fillTriangle(97,47,  97,51,  102,49, SSD1306_WHITE);
    const char* msg = "STORY GAME";
    int len=0; while(msg[len]) len++;
    int16_t x = (SCREEN_WIDTH - len*6)/2; if (x<0) x=0;
    display.setCursor(x, 46); display.print(msg);
  }
  display.display();
}

// ====== PAGE_GAME ======
static void pageGame(){
  static bool inited = false;
  if (!inited){
    Player::reset(); Barrel::reset(); EnemyBullets::reset(); PBullets::reset();
    gScore = 0; gLives = 3; Director::startFresh(); inited = true;
  }
  bool rightNow = (digitalRead(BTN_NEXT) == LOW);
  bool leftNow  = (digitalRead(BTN_PREV) == LOW);
  bool shootNow = (digitalRead(BTN_ENTER) == LOW);

    // Entry gate: ignore D6/D7 carry-over until release
  if (gGameGate){
    if (!leftNow && !rightNow) gGameGate = false;
    else { leftNow = false; rightNow = false; }
  }
Player::handle(leftNow, rightNow, shootNow);
  PBullets::handle();
  Barrel::handle();
  Director::update();
  Enemies::handle();
  EnemyBullets::handle();

  if (Player::isDead()){
    if ((uint16_t)(Player::deathEndsAt() - now16()) >= 0x8000u){
      bool newHS = (gScore > gHighScore);
      if (newHS){ gHighScore = gScore; eeWriteU32(EE_ADDR_HS, gHighScore); }
      gNewHS = newHS; gLives = 3; Player::reset(); inited = false; page = PAGE_GAMEOVER;
    }
  }

  uint8_t hitMask[PBullets::MAX];
  gScore += PBullets::sweepCollisions(hitMask);

  display.clearDisplay();
  HUD::draw(gScore, gLives);
  Director::drawBanner();
  Barrel::draw();
    if (Director::inPause()) { Bunkers::draw(); Bunkers::drawRebuildAnim(Director::pauseElapsedMs()); } else { Enemies::draw(); Bunkers::draw(); }
  EnemyBullets::draw();
  PBullets::draw();
  Player::draw();
  Player::drawDeathMarker();
  display.display();
}

static void pageMenu(bool nextEdge, bool prevEdge, bool selectEdge){
  if (nextEdge) menuSel = (menuSel + 1) % 3;
  if (prevEdge) menuSel = (menuSel + 3 - 1) % 3;
  if (selectEdge){
    if (menuSel == 0){ page = PAGE_ABOUT; }
    else if (menuSel == 1){ resetHighScore(); page = PAGE_START; gStartGate = true; }
    else { page = PAGE_START; gStartGate = true; }
    return;
  }
  display.clearDisplay();
  int16_t y0 = 20;
  for (uint8_t i=0;i<3;i++){
    display.setCursor(16, y0 + i*12);
    const char* p = (const char*)pgm_read_ptr(&MENU_ITEMS[i]);
    display.print((const __FlashStringHelper*)p);
  }
  display.setCursor(4, y0 + menuSel*12); display.print('>');
  display.display();
}

// ====== PAGE_STORY ======
static void pageStory(bool nextEdge, bool prevEdge, bool enterEdge){
  if (enterEdge){ page = PAGE_START; gStartGate = true; return; }
  if (nextEdge && gStoryIdx + 1 < STORY_LEN) gStoryIdx++;
  else if (prevEdge && gStoryIdx > 0) gStoryIdx--;

  display.clearDisplay();
  // Body
  const char* p = (const char*)pgm_read_ptr(&STORY_LINES[gStoryIdx]);
  drawFlashWrapped((const __FlashStringHelper*)p, 2, 7, 124);

  // Bottom navigation HUD
  if (gStoryIdx > 0){ display.setCursor(2, 56); display.print('<'); }
  if (gStoryIdx + 1 < STORY_LEN){ display.setCursor(122, 56); display.print('>'); }

  // Center index (e.g., 1/5)
  char idxb[8];
  idxb[0] = (char)('0' + (gStoryIdx+1));
  idxb[1] = '/'; idxb[2] = '5'; idxb[3]=0;
  int16_t cx = (128 - (int16_t)(3*6))/2; if (cx<0) cx=0;
  display.setCursor(cx, 56); display.print(idxb);

  display.display();
}


static void pageAbout(bool anyEdge){
  display.clearDisplay();
  drawCenteredText(F("Created By"), 26);
  drawCenteredText(F("Ali Pournasseh"), 40);
  display.display();
  if (anyEdge){ page = PAGE_MENU; }
}

static void pageGameOver(bool nextEdge, bool prevEdge){
  display.clearDisplay();
  if (gNewHS) drawCenteredText(F("HIGHSCORE"), 6);
  drawCenteredTextSize(F("GAME OVER"), 24, 2);
  drawCenteredScoreLabel(gScore, 48);
  display.display();
  if (nextEdge || prevEdge){ gStartGate = true; page = PAGE_START; }
}

// ---- Setup/Loop ----
void setup(){
  randomSeed(1);
  pinMode(BTN_ENTER, INPUT_PULLUP); pinMode(BTN_NEXT,  INPUT_PULLUP); pinMode(BTN_PREV,  INPUT_PULLUP);
  Wire.begin(); if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) for(;;);
  display.clearDisplay(); display.setTextSize(1); display.setTextColor(SSD1306_WHITE); display.setTextWrap(false); display.display();
  loadHighScore();
}

void loop(){
  uint16_t n16 = now16();
  bool enterNow = (digitalRead(BTN_ENTER) == LOW);
  bool nextNow  = (digitalRead(BTN_NEXT)  == LOW);
  bool prevNow  = (digitalRead(BTN_PREV)  == LOW);

  bool enterShort = false, enterLong = false;
  if (!enterPrev && enterNow){ enterDownAt16 = n16; enterLongFired = false; }
  else if (enterPrev && enterNow){ if (!enterLongFired && (uint16_t)(n16 - enterDownAt16) >= ENTER_LONG_MS){ enterLong = true; enterLongFired = true; } }
  else if (enterPrev && !enterNow){
    uint16_t dur = (uint16_t)(n16 - enterDownAt16);
    if (!enterLongFired && dur >= ENTER_DEBOUNCE_MS && dur < ENTER_LONG_MS) enterShort = true;
  }
  enterPrev = enterNow;

  bool nextEdge = (!nextNextPressedPrev && nextNow);
  bool prevEdge = (!nextPrevPressedPrev && prevNow);
  nextNextPressedPrev = nextNow; nextPrevPressedPrev = prevNow;

  switch (page){
    case PAGE_START:    pageStart(nextNow, prevNow, enterShort, enterLong); break;
    case PAGE_GAME:     pageGame(); break;
    case PAGE_MENU:     pageMenu(nextEdge, prevEdge, (enterShort||enterLong)); break;
    case PAGE_ABOUT:    pageAbout(enterShort||enterLong||nextEdge||prevEdge); break;
    case PAGE_STORY:    pageStory(nextEdge, prevEdge, (enterShort||enterLong)); break;

    case PAGE_GAMEOVER: pageGameOver(nextEdge, prevEdge); break;
  }
}
