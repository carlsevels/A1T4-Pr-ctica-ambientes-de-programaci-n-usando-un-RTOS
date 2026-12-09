
# Control de Tira LED mediante IoT y FreeRTOS

## Descripción del proyecto

Proyecto desarrollado con una tarjeta **STM32F103C8 (Blue Pill)** utilizando **PlatformIO**, **STM32duino FreeRTOS** y la librería `freeLED`, para controlar una tira LED de 30 LEDs WS2812B / WS2818B.

El proyecto contempla el control de diferentes animaciones mediante comandos enviados desde un dispositivo móvil a través de una plataforma en la nube.

La comunicación entre el módulo de conectividad y la tarjeta STM32 se realiza mediante UART.

## Tecnologías utilizadas

- STM32F103C8 Blue Pill.
- PlatformIO.
- Arduino Framework.
- STM32duino FreeRTOS.
- C++.
- freeLED.
- ESP32 para conectividad Wi-Fi.
- Comunicación UART.
- Tira LED WS2812B / WS2818B.

## Estructura del proyecto

```text
Tarea 1/
│
├── .pio/
├── .vscode/
│
├── docs/
│   └── diagramas_uml.md
│
├── include/
│   ├── freeLED.h
│   └── comunicacion.h
│
├── lib/
│
├── src/
│   ├── main.cpp
│   └── comunicacion.cpp
│
├── test/
│
├── platformio.ini
└── README.md
```

## Comandos disponibles

| Comando | Función |
|---|---|
| B | Reversa: parpadeo blanco. |
| I | Intermitentes: parpadeo ámbar. |
| L | Direccional izquierda. |
| R | Direccional derecha. |
| S | Alto: iluminación roja. |

La animación RGB funciona como estado predeterminado.

Para desactivar cualquier estado, se debe enviar nuevamente el mismo comando.

## Conexiones

| Componente | STM32 |
|---|---|
| Datos de la tira LED | PA6 |
| RX UART1 | PA10 |
| TX UART1 | PA9 |
| Tierra | GND |

## Arquitectura

El STM32 administra las animaciones mediante tareas de FreeRTOS.

El ESP32 se contempla como módulo intermediario para recibir las instrucciones de la plataforma en la nube y transmitirlas mediante UART al STM32.

## Documentación UML

Consulta los diagramas de componentes, estados, tareas y secuencia en:

[docs/diagramas_uml.md](docs/diagramas_uml.md)

## Autor

Carlos Eduardo Vélez Salazar

## Estado del proyecto

Desarrollo de control de animaciones LED y comunicación IoT.
