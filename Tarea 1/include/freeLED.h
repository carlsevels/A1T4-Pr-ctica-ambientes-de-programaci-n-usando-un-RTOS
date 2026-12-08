#ifndef FREE_LED_H
#define FREE_LED_H

#include <Arduino.h>

class FreeLEDController {
public:
  void begin(uint8_t pin, uint16_t numLeds) {
    _pin = pin;
    _numLeds = numLeds;
    pinMode(_pin, OUTPUT);
  }

  void setPixelColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    (void)index;
    digitalWrite(_pin, (r + g + b) > 0 ? HIGH : LOW);
  }

  void show() {
    digitalWrite(_pin, LOW);
  }

private:
  uint8_t _pin = 0;
  uint16_t _numLeds = 0;
};

static FreeLEDController freeLED;

#endif
