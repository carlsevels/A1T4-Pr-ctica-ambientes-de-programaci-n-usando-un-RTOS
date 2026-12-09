
#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include "freeLED.h"
#include "comunicacion.h"

#define PIN_TIRA_LED PA6
#define CANTIDAD_LEDS 30

#define TIEMPO_PARPADEO 500
#define TIEMPO_DIRECCIONAL 100
#define TIEMPO_RGB 25

enum EstadoLED
{
  ESTADO_RGB,
  ESTADO_REVERSA,
  ESTADO_INTERMITENTES,
  ESTADO_IZQUIERDA,
  ESTADO_DERECHA,
  ESTADO_ALTO
};

static volatile EstadoLED estadoActual = ESTADO_RGB;

static uint8_t coloresLED[CANTIDAD_LEDS];

static void apagarTira()
{
  for (int i = 0; i < CANTIDAD_LEDS; i++)
  {
    freeLED.setPixelColor(i, 0, 0, 0);
  }
  freeLED.show();
}

static void encenderTodos(uint8_t r, uint8_t g, uint8_t b)
{
  for (int i = 0; i < CANTIDAD_LEDS; i++)
  {
    freeLED.setPixelColor(i, r, g, b);
  }
  freeLED.show();
}

static void aplicarColoresATira(const uint8_t *colores, size_t total)
{
  for (size_t i = 0; i < total; i++)
  {
    uint8_t r = colores[i];
    uint8_t g = (uint8_t)(colores[i] + 85);
    uint8_t b = (uint8_t)(colores[i] + 170);

    freeLED.setPixelColor(i, r, g, b);
  }

  freeLED.show();
}

static void animacionRGB()
{
  for (size_t i = 0; i < CANTIDAD_LEDS; i++)
  {
    coloresLED[i] = (uint8_t)(coloresLED[i] + 4);
  }

  aplicarColoresATira(coloresLED, CANTIDAD_LEDS);
}
static void animacionReversa()
{
  static bool encendido = false;

  encendido = !encendido;

  if (encendido)
  {
    encenderTodos(255, 255, 255);
  }
  else
  {
    apagarTira();
  }
}

static void animacionIntermitentes()
{
  static bool encendido = false;

  encendido = !encendido;

  if (encendido)
  {
    // Color ámbar
    encenderTodos(255, 120, 0);
  }
  else
  {
    apagarTira();
  }
}

static void animacionIzquierda()
{
  static int posicion = CANTIDAD_LEDS - 1;

  apagarTira();

  // Dos LEDs desplazándose hacia la izquierda
  freeLED.setPixelColor(posicion, 0, 0, 255);

  int segundo = posicion - 1;

  if (segundo >= 0)
  {
    freeLED.setPixelColor(segundo, 0, 0, 255);
  }

  freeLED.show();

  posicion -= 1;

  if (posicion < 0)
  {
    posicion = CANTIDAD_LEDS - 1;
  }
}

static void animacionDerecha()
{
  static int posicion = 0;

  apagarTira();

  // Dos LEDs desplazándose hacia la derecha
  freeLED.setPixelColor(posicion, 0, 0, 255);

  int segundo = posicion + 1;

  if (segundo < CANTIDAD_LEDS)
  {
    freeLED.setPixelColor(segundo, 0, 0, 255);
  }

  freeLED.show();

  posicion += 1;

  if (posicion >= CANTIDAD_LEDS)
  {
    posicion = 0;
  }
}

static void animacionAlto()
{
  // Los primeros y últimos 15 LEDs permanecen rojos
  encenderTodos(255, 0, 0);
}

static void TareaAnimacionLED(void *pvParameters)
{
  (void)pvParameters;

  for (;;)
  {
    EstadoLED estado = estadoActual;

    switch (estado)
    {

    case ESTADO_RGB:
      animacionRGB();
      vTaskDelay(pdMS_TO_TICKS(TIEMPO_RGB));
      break;

    case ESTADO_REVERSA:
      animacionReversa();
      vTaskDelay(pdMS_TO_TICKS(TIEMPO_PARPADEO));
      break;

    case ESTADO_INTERMITENTES:
      animacionIntermitentes();
      vTaskDelay(pdMS_TO_TICKS(TIEMPO_PARPADEO));
      break;

    case ESTADO_IZQUIERDA:
      animacionIzquierda();
      vTaskDelay(pdMS_TO_TICKS(TIEMPO_DIRECCIONAL));
      break;

    case ESTADO_DERECHA:
      animacionDerecha();
      vTaskDelay(pdMS_TO_TICKS(TIEMPO_DIRECCIONAL));
      break;

    case ESTADO_ALTO:
      animacionAlto();
      vTaskDelay(pdMS_TO_TICKS(100));
      break;
    }
  }
}

static void procesarComando(char comando)
{
  EstadoLED nuevoEstado;

  switch (comando)
  {

  case 'B':
    nuevoEstado = ESTADO_REVERSA;
    break;

  case 'I':
    nuevoEstado = ESTADO_INTERMITENTES;
    break;

  case 'L':
    nuevoEstado = ESTADO_IZQUIERDA;
    break;

  case 'R':
    nuevoEstado = ESTADO_DERECHA;
    break;

  case 'S':
    nuevoEstado = ESTADO_ALTO;
    break;

  default:
    return;
  }

  if (estadoActual == nuevoEstado)
  {
    estadoActual = ESTADO_RGB;
  }
  else
  {
    estadoActual = nuevoEstado;
  }
}

static void TareaComunicacion(void *pvParameters)
{
  (void)pvParameters;

  for (;;)
  {
    char comando = recibirComando();

    if (comando != '\0')
    {
      procesarComando(comando);
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void setup()
{
  freeLED.begin(PIN_TIRA_LED, CANTIDAD_LEDS);

  iniciarComunicacion();

  apagarTira();

  xTaskCreate(
      TareaAnimacionLED,
      "AnimLED",
      256,
      NULL,
      2,
      NULL);

  xTaskCreate(
      TareaComunicacion,
      "Comunicacion",
      256,
      NULL,
      1,
      NULL);

  vTaskStartScheduler();
  for (size_t i = 0; i < CANTIDAD_LEDS; i++)
  {
    coloresLED[i] = (uint8_t)((i * 255) / CANTIDAD_LEDS);
  }
}

void loop()
{
}
