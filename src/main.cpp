#include <FastLED.h>

/* ================= CONFIG ================= */
#define LED_PIN 14
#define CHIPSET WS2812B
#define COLOR_ORDER GRB

#define W 19
#define H 19
#define NUM_LEDS (W * H)

#define IS_SIMULATOR 1

CRGB leds[NUM_LEDS];

/* ================= MATRIX MAP ================= */
uint16_t XY(uint8_t x, uint8_t y) {
  if (x >= W || y >= H) return NUM_LEDS;
  if (IS_SIMULATOR) return y * W + x;
  return (y % 2 == 0) ? (y * W + x) : (y * W + (W - 1 - x));
}

/* ================= PIXAR TEXT (P X A R + i) ================= */
/* Bit 0 = leftmost pixel */

const uint32_t pixar_text[H] = {
  0,0,0,0,0,0,0,0,0,0,0,0,
  0b0000000000000000000,
  0b1100111010100100110,
  0b1010010010101010101,
  0b1100010001001110110,
  0b1000010010101010101,
  0b1000111010101010101,
  0b0000000000000000000 
};

/* ================= LAMP SPRITES ================= */

const uint32_t lamp_stand[H] = {
  0,0,0,
  0b0000000000000000100,
  0b0000000000000001000,
  0b0000000000001011000,
  0b0000000000001101000,
  0b0000000000000110100,
  0b0000000000000000100,
  0b0000000000000001000,
  0b0000000000000001000,
  0b0000000000000011100,
  0,0,0,0,0,0,0
};

const uint32_t lamp_jump[H] = {
  0,0,0,0,
  0b0000000000000001000,
  0b0000000000001011000,
  0b0000000000001100100,
  0b0000000000000110010,
  0b0000000000000000100,
  0b0000000000000001000,
  0b0000000000000001000,
  0b0000000000000011100,
  0,0,0,0,0,0,0
};

const uint32_t lamp_drop[H] = {
  0,0,0,0,0,0,0,0,
  0b0000011000000000000,
  0b0000111100000000000,
  0b0000111100000000000,
  0b0000011000000000000,
  0b0000000100000000000,
  0b0000001000000000000,
  0b0000010000000000000,
  0b0000010000000000000,
  0b0000111000000000000,
  0b0000000000000000000,
};

/* ================= DRAW BITMAP ================= */

void drawBitmap(const uint32_t *bmp, CRGB color, int8_t xOff, int8_t yOff = 0) {
  for (uint8_t y = 0; y < H; y++) {
    int sy = y - yOff;
    if (sy < 0 || sy >= H) continue;

    for (uint8_t x = 0; x < W; x++) {
      int sx = x - xOff;
      if (sx < 0 || sx >= W) continue;

      if (bmp[sy] & (1UL << (W - 1 - sx)))
{
        leds[XY(x, y)] = color;
      }
    }
  }
}

/* ================= SCENES ================= */

void showPixarText() {
  FastLED.clear();
  drawBitmap(pixar_text, CRGB::Blue, 0);
  FastLED.show();
}

void lampHopIn() {
  int jumping = 0;
  int max_y = -1;
  int y = 0;
  for (int x = 10; x >= -10; x--) {
    FastLED.clear();
    drawBitmap(pixar_text, CRGB::Blue, 0);
    if(x == 0 || x == -3 || x == -6){
      drawBitmap(lamp_jump, CRGB::Yellow, x);
      jumping = 1;
    }
    else{
      if(jumping) y -= 1;
      else if (y < 0) y += 1;

      if(y <= max_y) jumping = 0;

      drawBitmap(lamp_stand, CRGB::Yellow, x, y);
    }
    FastLED.show();
    delay(120);
  }
}

void lampJumpSmashI() {
  // Jump up
  for(int j = 0; j < 3; j++){
    for (int y = 0; y < 4; y++) {
      FastLED.clear();
      drawBitmap(pixar_text, CRGB::Blue, 0);
      drawBitmap(lamp_jump, CRGB::Yellow, -10, y);
      FastLED.show();
      delay(90);
    }
    delay(90);
  }

  // Smash: remove i
  FastLED.clear();
  drawBitmap(pixar_text, CRGB::Blue, 0);
  drawBitmap(lamp_stand, CRGB::Yellow, -10, 6);
  FastLED.show();
  delay(200);
}

void finalPose() {
  FastLED.clear();
  drawBitmap(pixar_text, CRGB::Blue, 0);
  drawBitmap(lamp_stand, CRGB::Yellow, -10, 6);
  FastLED.show();
  delay(1000);

  for (int i = 0; i < 3; i++) {
    FastLED.clear();
    drawBitmap(pixar_text, CRGB::Blue, 0);
    drawBitmap(lamp_drop, CRGB::Yellow, 0, 1);

    FastLED.show();
    delay(150);
  }
  delay(1000);

  FastLED.clear();
  drawBitmap(lamp_drop, CRGB::Yellow, 0, 1);
  FastLED.show();
}

/* ================= SETUP ================= */

void setup() {
  delay(1000);
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(80);
}

/* ================= LOOP ================= */

void loop() {
  showPixarText();
  delay(800);

  lampHopIn();
  lampJumpSmashI();
  finalPose();
  // drawBitmap(lamp_stand, CRGB::Yellow, 0, 0);
  // FastLED.show();

  delay(3000);
}