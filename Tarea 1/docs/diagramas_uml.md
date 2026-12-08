# Documentación UML del Proyecto

Firmware para **STM32F103C8 (Blue Pill)** en **PlatformIO** con **STM32duino FreeRTOS**, controlando **30 LEDs** a través de `freeLED` en el pin **PA6**.

## 1. Diagrama de componentes

Muestra cómo interactúan el código principal, el encabezado `freeLED.h`, el planificador de FreeRTOS y el hardware conectado al pin `PA6`.

```mermaid
flowchart LR
    subgraph Firmware["Proyecto PlatformIO (STM32 Blue Pill)"]
        MAIN["src/main.cpp\n(setup, loop, TareaAnimacionLED)"]
        HDR["include/freeLED.h\n(FreeLEDController / freeLED)"]
        RTOS["STM32duino FreeRTOS\n(xTaskCreate, vTaskStartScheduler, vTaskDelay)"]
    end

    subgraph HW["Hardware"]
        MCU["STM32F103C8\nPin PA6"]
        LED["Tira LED (30 LEDs)\nWS2812B / WS2818B"]
    end

    MAIN -->|"begin, setPixelColor, show"| HDR
    MAIN -->|"crea tarea y cede CPU"| RTOS
    RTOS -->|"planifica ejecución"| MAIN
    HDR -->|"señal en pin PA6"| MCU
    MCU -->|"línea de datos (GND común + 5V externa)"| LED