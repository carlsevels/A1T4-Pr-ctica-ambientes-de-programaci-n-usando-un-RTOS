
# Documentación UML del Proyecto

Firmware para **STM32F103C8 (Blue Pill)** desarrollado en **PlatformIO**, utilizando **STM32duino FreeRTOS** para controlar una tira de **30 LEDs WS2812B / WS2818B** mediante la librería `freeLED`, conectada al pin **PA6**.

El sistema permite controlar diferentes animaciones mediante comandos recibidos por comunicación serial UART.

## 1. Diagrama de componentes

Muestra cómo interactúan el código principal, el controlador de LEDs, las tareas de FreeRTOS, el módulo de comunicación y el hardware.

```mermaid
flowchart LR
    subgraph Firmware["Proyecto PlatformIO - STM32 Blue Pill"]
        MAIN["src/main.cpp"]
        HDR["include/freeLED.h"]
        COMH["include/comunicacion.h"]
        COMC["src/comunicacion.cpp"]
        RTOS["STM32duino FreeRTOS"]
        ANIM["TareaAnimacionLED"]
        RECEP["TareaComunicacion"]
    end

    subgraph HW["Hardware"]
        MCU["STM32F103C8"]
        LED["Tira LED - 30 LEDs"]
        ESP["ESP32 - Puente Wi-Fi"]
    end

    MOBILE["Celular"]
    CLOUD["Plataforma en la nube"]

    MOBILE <-->|"Internet"| CLOUD
    CLOUD <-->|"Wi-Fi"| ESP
    ESP <-->|"UART - PA9 / PA10"| MCU

    MCU --> MAIN
    MAIN --> COMH
    COMH --> COMC
    COMC --> RECEP
    RECEP --> MAIN

    MAIN --> RTOS
    RTOS --> ANIM
    RTOS --> RECEP

    ANIM --> HDR
    HDR --> MCU
    MCU -->|"PA6"| LED
```

## 2. Descripción de los comandos

| Comando | Función | Comportamiento |
|---|---|---|
| B | Reversa | Parpadean los primeros y últimos 15 LEDs en blanco. |
| I | Intermitentes | Parpadean los primeros y últimos 15 LEDs en ámbar. |
| L | Izquierda | Animación direccional hacia la izquierda utilizando dos LEDs. |
| R | Derecha | Animación direccional hacia la derecha utilizando dos LEDs. |
| S | Alto | Enciende los primeros y últimos 15 LEDs en rojo. |

El estado predeterminado es la animación RGB. Para desactivar un estado se debe enviar nuevamente el mismo comando.

## 3. Diagrama de estados

```mermaid
stateDiagram-v2
    [*] --> RGB

    RGB --> Reversa: B
    RGB --> Intermitentes: I
    RGB --> Izquierda: L
    RGB --> Derecha: R
    RGB --> Alto: S

    Reversa --> RGB: B
    Intermitentes --> RGB: I
    Izquierda --> RGB: L
    Derecha --> RGB: R
    Alto --> RGB: S

    Reversa --> Intermitentes: I
    Reversa --> Izquierda: L
    Reversa --> Derecha: R
    Reversa --> Alto: S

    Intermitentes --> Reversa: B
    Intermitentes --> Izquierda: L
    Intermitentes --> Derecha: R
    Intermitentes --> Alto: S

    Izquierda --> Reversa: B
    Izquierda --> Intermitentes: I
    Izquierda --> Derecha: R
    Izquierda --> Alto: S

    Derecha --> Reversa: B
    Derecha --> Intermitentes: I
    Derecha --> Izquierda: L
    Derecha --> Alto: S

    Alto --> Reversa: B
    Alto --> Intermitentes: I
    Alto --> Izquierda: L
    Alto --> Derecha: R
```

## 4. Diagrama de tareas FreeRTOS

```mermaid
flowchart TD
    A["Inicialización del sistema"]
    B["Inicializar freeLED"]
    C["Inicializar comunicación UART"]
    D["Crear tareas FreeRTOS"]
    E["Iniciar planificador"]

    F["TareaAnimacionLED"]
    G["TareaComunicacion"]

    H["Consultar estado actual"]
    I["Ejecutar animación"]
    J["Esperar intervalo"]

    K["Consultar UART"]
    L["Recibir comando"]
    M["Procesar comando"]
    N["Actualizar estado"]

    A --> B --> C --> D --> E
    E --> F
    E --> G

    F --> H --> I --> J --> H
    G --> K --> L --> M --> N --> K
```

## 5. Diagrama de secuencia

```mermaid
sequenceDiagram
    actor Usuario
    participant Celular
    participant Nube
    participant ESP32
    participant STM32
    participant FreeRTOS
    participant LEDs

    Usuario->>Celular: Selecciona comando
    Celular->>Nube: Envía instrucción
    Nube->>ESP32: Transmite comando
    ESP32->>STM32: Envía comando UART
    STM32->>FreeRTOS: Actualiza estado
    FreeRTOS->>LEDs: Ejecuta animación
    LEDs-->>Usuario: Muestra resultado
```

## 6. Descripción de las animaciones

- **RGB:** Animación de colores RGB como estado predeterminado.
- **Reversa (B):** Parpadeo simultáneo de los 30 LEDs en color blanco.
- **Intermitentes (I):** Parpadeo simultáneo de los 30 LEDs en color ámbar.
- **Izquierda (L):** Dos LEDs realizan un desplazamiento hacia la izquierda.
- **Derecha (R):** Dos LEDs realizan un desplazamiento hacia la derecha.
- **Alto (S):** Los 30 LEDs permanecen encendidos en color rojo.

## 7. Comunicación del sistema

La comunicación entre el STM32 y el módulo ESP32 se realiza mediante UART.

| Elemento | Pin |
|---|---|
| Datos de LEDs | PA6 |
| Recepción UART1 | PA10 |
| Transmisión UART1 | PA9 |
| Tierra común | GND |

El ESP32 funciona como intermediario entre la plataforma en la nube y la tarjeta STM32F103C8.

## 8. Hardware utilizado

- STM32F103C8 (Blue Pill).
- Tira LED WS2812B / WS2818B de 30 LEDs.
- Librería `freeLED`.
- Módulo ESP32 para comunicación Wi-Fi.
- Fuente de alimentación externa de 5V.
- Conexión de datos PA6.
- Comunicación UART.
- GND común.

## 9. Pruebas de funcionamiento

| Prueba | Acción | Resultado esperado |
|---|---|---|
| 1 | Encender el sistema | Animación RGB. |
| 2 | Enviar B | Parpadeo blanco. |
| 3 | Repetir B | Regresa a RGB. |
| 4 | Enviar I | Parpadeo ámbar. |
| 5 | Enviar L | Direccional izquierda. |
| 6 | Enviar R | Direccional derecha. |
| 7 | Enviar S | Iluminación roja. |
| 8 | Repetir S | Regresa a RGB. |
| 9 | Cambiar comandos | Cambia al nuevo estado. |
| 10 | Enviar desde el celular | Ejecuta el comando recibido mediante Internet. |

## 10. Resultado esperado

Se busca implementar un sistema de control remoto de iluminación LED mediante un dispositivo móvil y una plataforma en la nube.

La integración de STM32F103C8, ESP32, FreeRTOS y `freeLED` permitirá controlar diferentes animaciones utilizando comandos transmitidos por Internet y comunicación UART.

---

**Carlos Eduardo Vélez Salazar - 19181384**
