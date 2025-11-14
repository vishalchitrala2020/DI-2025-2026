#include <FastLED.h>

#define LED_PIN     12
#define NUM_LEDS    300
#define BRIGHTNESS  200
#define LED_TYPE    WS2812
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];

// Wave settings
int wavePos = 0;             // current center of the wave
const int WAVE_WIDTH = 10;   // thickness of the wave band (in LEDs)
const uint8_t DIM_FACTOR = 6;  // higher = dimmer background

// 5 base colors (you can change these)
const int NUM_COLORS = 5;
CRGB baseColors[NUM_COLORS] = {
  CRGB(0, 255, 255),   // cyan
  CRGB(255, 0, 255),   // magenta
  CRGB(0, 255, 0),     // green
  CRGB(255, 255, 0),   // yellow
  CRGB(255, 0, 0)      // red
};

CRGB dimColors[NUM_COLORS];  // pre-computed dim versions for background

void setup() {
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);

  // Precompute dim background colors so everything is always on
  for (int i = 0; i < NUM_COLORS; i++) {
    dimColors[i].r = baseColors[i].r / DIM_FACTOR;
    dimColors[i].g = baseColors[i].g / DIM_FACTOR;
    dimColors[i].b = baseColors[i].b / DIM_FACTOR;
  }
}

void loop() {
  // Fill strip with dim background pattern (all LEDs ON)
  for (int i = 0; i < NUM_LEDS; i++) {
    int colorIndex = i % NUM_COLORS;
    CRGB c = dimColors[colorIndex];

    // Compute distance from current wave position
    int distance = abs(i - wavePos);

    // If LED is inside the wave band, make it full bright (Mexican wave)
    if (distance <= WAVE_WIDTH / 2) {
      c = baseColors[colorIndex];  // full color for wave band
    }

    leds[i] = c;
  }

  FastLED.show();

  // Move wave forward
  wavePos++;

  // Wrap around when it goes past the strip
  if (wavePos >= NUM_LEDS + WAVE_WIDTH) {
    wavePos = -WAVE_WIDTH;
  }

  delay(5);   // wave speed: smaller = faster, larger = slower
}
