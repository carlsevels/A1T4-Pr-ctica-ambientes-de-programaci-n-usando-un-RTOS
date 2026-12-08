// Trae las funciones básicas para manejar pines y tiempos en placas tipo Arduino/STM32
#include <Arduino.h>
// Permite usar FreeRTOS para dividir el programa en tareas que corren por turnos
#include <STM32FreeRTOS.h>
// Trae el controlador que envía las órdenes de color hacia la tira de LEDs
#include "freeLED.h"

// Pin de la placa PA6 donde se conecta el cable de datos de la tira LED
#define PIN_TIRA_LED   PA6
// Total de focos o LEDs que tiene la tira
#define CANTIDAD_LEDS  30

// Guarda el nivel de color base de cada LED de la tira
static uint8_t coloresLED[CANTIDAD_LEDS];

/*
  Qué hace: Toma los valores guardados de cada LED, calcula un tono distinto de rojo,
  verde y azul para cada uno, los manda a la tira y actualiza lo que se ve encendido
*/
static void aplicarColoresATira(const uint8_t *colores, size_t total) {
  for (size_t i = 0; i < total; i++) {
    uint8_t r = colores[i];
    uint8_t g = (uint8_t)(colores[i] + 85);
    uint8_t b = (uint8_t)(colores[i] + 170);
    freeLED.setPixelColor((uint16_t)i, r, g, b);
  }
  freeLED.show();
}

/*
  Es la tarea de FreeRTOS que crea el efecto de movimiento en los LEDs
  Primero reparte colores iniciales en toda la tira y luego, en un ciclo infinito,
  va desplazando los colores y espera 25 milisegundos entre cada paso
 */
static void TareaAnimacionLED(void *pvParameters) {
  (void)pvParameters;

  for (size_t i = 0; i < CANTIDAD_LEDS; i++) {
    coloresLED[i] = (uint8_t)((i * 255) / CANTIDAD_LEDS);
  }

  for (;;) {
    for (size_t i = 0; i < CANTIDAD_LEDS; i++) {
      coloresLED[i] = (uint8_t)(coloresLED[i] + 4);
    }

    aplicarColoresATira(coloresLED, CANTIDAD_LEDS);
    vTaskDelay(pdMS_TO_TICKS(25));
  }
}

/*
  Aqui se ejecuta una sola vez al encender la placa. Prepara el pin de los LEDs,
  crea la tarea de animación y arranca el sistema FreeRTOS para que empiece a trabajar
 */
void setup() {
  freeLED.begin(PIN_TIRA_LED, CANTIDAD_LEDS);

  xTaskCreate(
    TareaAnimacionLED,
    "AnimLED",
    256,
    NULL,
    1,
    NULL
  );

  vTaskStartScheduler();
}

/*
  Qué hace: Queda vacía porque FreeRTOS se encarga de administrar la ejecución
  de las tareas una vez que arranca el planificador
 */
void loop() {
}