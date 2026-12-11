# Animación LED WS2812B con STM32duino y FreeRTOS

Práctica desarrollada de forma **100% virtual (sin placa STM32 física)** utilizando **Visual Studio Code**, **PlatformIO IDE** y **Git**.

## Configuración del entorno y dependencias
- **Placa de referencia:** `bluepill_f103c8` (`STM32F103C8`) con framework `arduino` (`STM32duino`).
- **Librerías en `platformio.ini`:** `stm32duino/STM32duino FreeRTOS` y `adafruit/Adafruit NeoPixel`.
- **Motivo del cambio a Adafruit NeoPixel:** al compilar en `bluepill_f103c8`, la librería `FastLED` arrojó error en `mutex_stm32_rtos.h` (`'osMutexDef_t' has no member named 'mutex'`), por lo que se optó por `Adafruit NeoPixel` para lograr una compilación limpia (`[SUCCESS]`).

## Arquitectura del código (`src/main.cpp`)
- **`TaskLedAnimation`:** tarea de FreeRTOS que calcula un efecto de color arcoíris en la tira configurada (`PA8`, 16 LEDs) y cede el procesador con `vTaskDelay(pdMS_TO_TICKS(30))`.
- **`TaskStatusHeartbeat`:** tarea de FreeRTOS que alterna el estado del pin `PC13` cada `500 ms` mediante `vTaskDelay(pdMS_TO_TICKS(500))`.
- **`setup()` y `loop()`:** inicializan el bus y la tira LED, crean las tareas con `xTaskCreate()`, arrancan el planificador con `vTaskStartScheduler()` y dejan `loop()` vacío.

## Control de versiones
Repositorio en GitHub: https://github.com/eddie-hub1/stm32-freertos-led