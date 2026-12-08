#ifndef FREE_LED_H
#define FREE_LED_H

#include <Arduino.h>

// Controlador que expone las funciones usadas por main.cpp para manejar la tira LED
class FreeLEDController {
public:
  // Configura el pin de salida y guarda la cantidad total de LEDs
  void begin(uint8_t pin, uint16_t numLeds) {
    _pin = pin;
    _numLeds = numLeds;
    pinMode(_pin, OUTPUT);
  }

  // Define el estado del pin según los valores RGB recibidos para un LED
  void setPixelColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    (void)index;
    digitalWrite(_pin, (r + g + b) > 0 ? HIGH : LOW);
  }

  // Finaliza el envío de la señal dejando el pin en bajo
  void show() {
    digitalWrite(_pin, LOW);
  }

private:
  uint8_t _pin = 0;
  uint16_t _numLeds = 0;
};

// Objeto global accesible desde src/main.cpp
static FreeLEDController freeLED;

#endif