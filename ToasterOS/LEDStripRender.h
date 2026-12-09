// A strip of NeoPixel (WS2812B) LEDs, like the side lights or the remote's lights
// Uses the Adafruit NeoPixel library, which supports the Nano Every, ATmega4808/4809, ESP32 and more
//
// Usage:
//   LEDStripRender* strip = new LEDStripRender(pin, numLEDs);
//   strip->Initialise();                 // In setup()
//   strip->SetAllLEDs(CRGB::Blue);       // Any time
//   LEDStripRender::RenderAll();         // Once per loop, sends the colours to every strip

#define LEDSTRIP_NO_MIRROR_PIN -1

class LEDStripRender {
private:
  Adafruit_NeoPixel Strip;

  // Optional second strip that always shows the same as the first, e.g. the right side lights
  Adafruit_NeoPixel* MirrorStrip = NULL;

  // All strips that have been initialised, so RenderAll() can render them
  LEDStripRender* NextStrip = NULL;
  static LEDStripRender*& FirstStrip() {
    static LEDStripRender* first = NULL;
    return first;
  }

  CRGB AdjustForBrightness(CRGB colour) {
    if (MatchFaceBrightness) colour.fadeToBlackBy(240 - (ProtoConfig.Brightness * 240));
    return colour;
  }

public:
  // Dim the colours to match the face's brightness. Turn off to set the brightness yourself
  bool MatchFaceBrightness = true;

  LEDStripRender(uint8_t pin, uint16_t numLEDs, int16_t mirrorPin = LEDSTRIP_NO_MIRROR_PIN)
    : Strip(numLEDs, pin, NEO_GRB + NEO_KHZ800) {
    if (mirrorPin != LEDSTRIP_NO_MIRROR_PIN) {
      MirrorStrip = new Adafruit_NeoPixel(numLEDs, mirrorPin, NEO_GRB + NEO_KHZ800);
    }
  }

  // Call once in setup()
  void Initialise() {
    Strip.begin();
    if (MirrorStrip != NULL) MirrorStrip->begin();

    NextStrip = FirstStrip();
    FirstStrip() = this;
  }

  uint16_t NumLEDs() {
    return Strip.numPixels();
  }

  // Set one LED, counting from 0
  void SetLED(uint16_t index, CRGB colour) {
    colour = AdjustForBrightness(colour);
    Strip.setPixelColor(index, colour.r, colour.g, colour.b);
    if (MirrorStrip != NULL) MirrorStrip->setPixelColor(index, colour.r, colour.g, colour.b);
  }

  void SetAllLEDs(CRGB colour) {
    for (uint16_t i = 0; i < NumLEDs(); i++) {
      SetLED(i, colour);
    }
  }

  // Send this strip's colours to the LEDs
  void Render() {
    Strip.show();
    if (MirrorStrip != NULL) MirrorStrip->show();
  }

  // Send the colours to every strip that has been initialised
  static void RenderAll() {
    for (LEDStripRender* strip = FirstStrip(); strip != NULL; strip = strip->NextStrip) {
      strip->Render();
    }
  }
};
