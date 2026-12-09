// Colours for the side lights and the remote's lights: CRGB, CHSV and a few helpers
// These match FastLED's colour types, so code and colours written for FastLED work the same here
// Hue to RGB uses FastLED's "rainbow" colour wheel (FastLED is MIT licensed, https://fastled.io)

// Scale a value by a fraction of 256, e.g. 128 is half
static inline uint8_t ColourScale8(uint8_t value, uint8_t scale) {
  return ((uint16_t)value * (1 + (uint16_t)scale)) >> 8;
}

// Like ColourScale8, but never turns a non-zero value fully off
static inline uint8_t ColourScale8Video(uint8_t value, uint8_t scale) {
  return (((uint16_t)value * scale) >> 8) + ((value && scale) ? 1 : 0);
}


// Hue, saturation and brightness (value), each 0-255
struct CHSV {
  uint8_t hue;
  uint8_t sat;
  uint8_t val;

  CHSV() : hue(0), sat(0), val(0) {}
  CHSV(uint8_t h, uint8_t s, uint8_t v) : hue(h), sat(s), val(v) {}
};


// Red, green and blue, each 0-255
struct CRGB {
  uint8_t r;
  uint8_t g;
  uint8_t b;

  // Named colours, e.g. CRGB::Blue
  enum : uint32_t {
    Black = 0x000000,
    White = 0xFFFFFF,
    Red = 0xFF0000,
    Green = 0x008000,
    Lime = 0x00FF00,
    Blue = 0x0000FF,
    Yellow = 0xFFFF00,
    Cyan = 0x00FFFF,
    Aqua = 0x00FFFF,
    Magenta = 0xFF00FF,
    Fuchsia = 0xFF00FF,
    Orange = 0xFFA500,
    Purple = 0x800080,
    Pink = 0xFFC0CB,
    HotPink = 0xFF69B4,
    Gray = 0x808080,
    Grey = 0x808080,
  };

  CRGB() : r(0), g(0), b(0) {}
  CRGB(uint8_t red, uint8_t green, uint8_t blue) : r(red), g(green), b(blue) {}

  // From 0xRRGGBB
  CRGB(uint32_t colour) : r((colour >> 16) & 0xFF), g((colour >> 8) & 0xFF), b(colour & 0xFF) {}

  // From hue, saturation and brightness
  CRGB(const CHSV& hsv) {
    FromHSV(hsv);
  }

  // Dim the colour. 0 leaves it as it is, 255 turns it off
  CRGB& fadeToBlackBy(uint8_t amount) {
    uint8_t scale = 255 - amount;
    r = ColourScale8(r, scale);
    g = ColourScale8(g, scale);
    b = ColourScale8(b, scale);
    return *this;
  }

private:
  // FastLED's hsv2rgb_rainbow: an even rainbow with a brighter yellow
  void FromHSV(const CHSV& hsv) {
    uint8_t hue = hsv.hue;
    uint8_t sat = hsv.sat;
    uint8_t val = hsv.val;

    uint8_t offset8 = (hue & 0x1F) << 3;
    uint8_t third = ColourScale8(offset8, 85);
    uint8_t twoThirds = ColourScale8(offset8, 170);

    switch (hue >> 5) {
      case 0: r = 255 - third; g = third; b = 0; break;              // Red to orange
      case 1: r = 171; g = 85 + third; b = 0; break;                 // Orange to yellow
      case 2: r = 171 - twoThirds; g = 170 + third; b = 0; break;    // Yellow to green
      case 3: r = 0; g = 255 - third; b = third; break;              // Green to aqua
      case 4: r = 0; g = 171 - twoThirds; b = 85 + twoThirds; break; // Aqua to blue
      case 5: r = third; g = 0; b = 255 - third; break;              // Blue to purple
      case 6: r = 85 + third; g = 0; b = 171 - third; break;         // Purple to pink
      default: r = 170 + third; g = 0; b = 85 - third; break;        // Pink to red
    }

    // Saturation
    if (sat != 255) {
      if (sat == 0) {
        r = 255;
        g = 255;
        b = 255;
      } else {
        uint8_t desat = 255 - sat;
        desat = ColourScale8Video(desat, desat);
        uint8_t satScale = 255 - desat;

        if (r) r = ColourScale8(r, satScale) + 1;
        if (g) g = ColourScale8(g, satScale) + 1;
        if (b) b = ColourScale8(b, satScale) + 1;

        r += desat;
        g += desat;
        b += desat;
      }
    }

    // Brightness
    if (val != 255) {
      val = ColourScale8Video(val, val);
      if (val == 0) {
        r = 0;
        g = 0;
        b = 0;
      } else {
        if (r) r = ColourScale8(r, val) + 1;
        if (g) g = ColourScale8(g, val) + 1;
        if (b) b = ColourScale8(b, val) + 1;
      }
    }
  }
};


// Where a colour is on the colour wheel, from 0 to 1535 (6 x 256): 0 is red, 512 green, 1024 blue
// -1 for greys, white and black, which have no colour of their own
int16_t ColourHue(const CRGB& colour) {
  uint8_t highest = max(colour.r, max(colour.g, colour.b));
  uint8_t lowest = min(colour.r, min(colour.g, colour.b));
  int32_t range = highest - lowest;
  if (range < 16) return -1;

  int32_t hue;
  if (highest == colour.r) hue = ((int32_t)colour.g - colour.b) * 256 / range;
  else if (highest == colour.g) hue = 512 + ((int32_t)colour.b - colour.r) * 256 / range;
  else hue = 1024 + ((int32_t)colour.r - colour.g) * 256 / range;

  if (hue < 0) hue += 1536;
  return hue;
}

// Fade between two colours. amountOfB: 0 is all a, 255 is all b
// Shades of the same colour (e.g. dark and bright blue) mix directly
// Different colours (e.g. yellow and purple) dim the first to dark, then brighten the second,
// because mixing them directly shows odd colours in between, like white
CRGB fadeBetween(CRGB a, CRGB b, uint8_t amountOfB) {
  // How far apart the colours are on the colour wheel. 128 is 30 degrees
  int16_t hueA = ColourHue(a);
  int16_t hueB = ColourHue(b);
  int16_t hueDifference = abs(hueA - hueB);
  if (hueDifference > 768) hueDifference = 1536 - hueDifference;
  bool similarColours = hueA == -1 || hueB == -1 || hueDifference <= 128;

  if (similarColours) {
    uint8_t amountOfA = 255 - amountOfB;
    return CRGB(
      ((uint16_t)a.r * amountOfA + (uint16_t)b.r * amountOfB + 127) / 255,
      ((uint16_t)a.g * amountOfA + (uint16_t)b.g * amountOfB + 127) / 255,
      ((uint16_t)a.b * amountOfA + (uint16_t)b.b * amountOfB + 127) / 255);
  }

  if (amountOfB < 128) return a.fadeToBlackBy(amountOfB * 2);
  return b.fadeToBlackBy((255 - amountOfB) * 2);
}

// Dim several LEDs at once. 0 leaves them as they are, 255 turns them off
void fadeToBlackBy(CRGB* leds, uint16_t numLEDs, uint8_t amount) {
  for (uint16_t i = 0; i < numLEDs; i++) {
    leds[i].fadeToBlackBy(amount);
  }
}
