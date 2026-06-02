#include <FastLED.h>

#define LED_PIN     6
#define WIDTH       6
#define HEIGHT      6
#define NUM_LEDS    (WIDTH * HEIGHT)

CRGB leds[NUM_LEDS];
bool isMatrixMode = false; // Режим: эффект матрицы или рисование
bool zigzag = true;        // Поменяй на false, если спаяно ровными рядами

void setup() {
  Serial.begin(9600); // Скорость для HC-06 (обычно 9600)
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  FastLED.clear();
  FastLED.show();
}

uint16_t getPixel(uint8_t x, uint8_t y) {
  if (zigzag && (y % 2 != 0)) return (y * WIDTH) + (WIDTH - 1 - x);
  else return (y * WIDTH) + x;
}

void matrixEffect() {
  for (int i = 0; i < NUM_LEDS; i++) leds[i].fadeToBlackBy(80);
  for (int x = 0; x < WIDTH; x++) {
    if (random8() < 40) leds[getPixel(x, 0)] = CRGB(0, 255, 0);
  }
  for (int x = 0; x < WIDTH; x++) {
    for (int y = HEIGHT - 1; y > 0; y--) {
      leds[getPixel(x, y)] = leds[getPixel(x, y - 1)];
    }
  }
  FastLED.show();
  delay(100);
}

void loop() {
  if (isMatrixMode) matrixEffect();

  if (Serial.available() > 0) {
    char cmd = Serial.read();
    
    if (cmd == 'P') { // Команда рисования пикселя: P,x,y,r,g,b;
      isMatrixMode = false;
      int x = Serial.parseInt();
      int y = Serial.parseInt();
      int r = Serial.parseInt();
      int g = Serial.parseInt();
      int b = Serial.parseInt();
      leds[getPixel(x, y)] = CRGB(r, g, b);
      FastLED.show();
    } 
    else if (cmd == 'M') { // Команда режима матрицы: M;
      isMatrixMode = true;
    }
    else if (cmd == 'C') { // Очистка: C;
      isMatrixMode = false;
      FastLED.clear();
      FastLED.show();
    }
  }
}