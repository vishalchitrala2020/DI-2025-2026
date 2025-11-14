#include <FastLED.h>

#define LED_PIN      12
#define NUM_LEDS     300
#define BRIGHTNESS   200
#define LED_TYPE     WS2812
#define COLOR_ORDER  GRB

CRGB leds[NUM_LEDS];

enum ShowPhase {
  PHASE_BUILDUP,
  PHASE_EXPLOSION,
  PHASE_CONFETTI
};

ShowPhase phase = PHASE_BUILDUP;
unsigned long phaseStartMs = 0;

// --- TIMING (tune these for your show) ---
const unsigned long BUILDUP_DURATION   = 3000;  // ms for center-out reveal
const unsigned long EXPLOSION_DURATION = 1500;  // ms for big burst
const unsigned long CONFETTI_DURATION  = 7000;  // ms for confetti before looping

// --- COLORS ---
CRGB gold   = CRGB(255, 200, 50);
CRGB warmBg = CRGB(60, 20, 5);   // very dim warm background

void startPhase(ShowPhase nextPhase) {
  phase = nextPhase;
  phaseStartMs = millis();
}

void setup() {
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  startPhase(PHASE_BUILDUP);
}

// Helper: safe index check
inline bool inRange(int i) {
  return (i >= 0 && i < NUM_LEDS);
}

void loop() {
  unsigned long now = millis();
  unsigned long elapsed = now - phaseStartMs;

  switch (phase) {

    // 1️⃣ BUILDUP: Gold band grows from center to edges
    case PHASE_BUILDUP: {
      // Clear to dim warm background
      fill_solid(leds, NUM_LEDS, warmBg);

      int center = NUM_LEDS / 2;

      // Map elapsed time to how far the reveal has expanded
      int maxRadius = NUM_LEDS / 2;
      int currentRadius = map(
        min(elapsed, BUILDUP_DURATION),
        0, BUILDUP_DURATION,
        0, maxRadius
      );

      // Light a gold band from center outward
      for (int r = 0; r <= currentRadius; r++) {
        int left  = center - r;
        int right = center + r;
        if (inRange(left))  leds[left]  = gold;
        if (inRange(right)) leds[right] = gold;
      }

      // When buildup is done, move to explosion
      if (elapsed >= BUILDUP_DURATION) {
        startPhase(PHASE_EXPLOSION);
      }
      break;
    }

    // 2️⃣ EXPLOSION: Bright gold/white pulsing burst
    case PHASE_EXPLOSION: {
      // Pulse brightness using a simple sine wave
      uint8_t pulse = sin8((now / 4) & 0xFF); // 0–255
      uint8_t scale = map(pulse, 0, 255, 180, 255);  // keep it bright but not blinding

      for (int i = 0; i < NUM_LEDS; i++) {
        // Mostly gold with a bit of white mix for extra sparkle
        CRGB base = gold;
        base.r = qadd8(base.r, 40);
        base.g = qadd8(base.g, 30);
        base.b = qadd8(base.b, 30);

        leds[i] = base;
        leds[i].nscale8(scale);
      }

      // Extra random white sparkles during explosion
      for (int s = 0; s < 20; s++) {  // number of sparkles
        int idx = random16(NUM_LEDS);
        leds[idx] = CRGB::White;
      }

      if (elapsed >= EXPLOSION_DURATION) {
        startPhase(PHASE_CONFETTI);
      }
      break;
    }

    // 3️⃣ CONFETTI: Rainbow-ish sparkles on warm gold background
    case PHASE_CONFETTI: {
      // Slight fade so sparkles trail off smoothly
      fadeToBlackBy(leds, NUM_LEDS, 20);

      // Base: very dim warm gold across the strip
      for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] += warmBg; // add background warmth
      }

      // Add random confetti pixels
      const int numSparkles = 25; // more = denser confetti
      for (int i = 0; i < numSparkles; i++) {
        int pos = random16(NUM_LEDS);
        uint8_t hue = random8(); // random color around the wheel
        leds[pos] += CHSV(hue, 255, 255);
      }

      if (elapsed >= CONFETTI_DURATION) {
        // Loop back to buildup for the next reveal
        startPhase(PHASE_BUILDUP);
      }
      break;
    }
  }

  FastLED.show();
  delay(10);  // overall animation speed (smaller = smoother/faster)
}
