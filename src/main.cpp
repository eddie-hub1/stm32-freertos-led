#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <Adafruit_NeoPixel.h>

// Configuración de la tira LED WS2812B / NeoPixel
constexpr uint8_t LED_PIN = PA8;
constexpr uint16_t NUM_LEDS = 16;
constexpr uint8_t BRIGHTNESS = 64;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Tarea 1: Avanza la animación de color en la tira LED
void TaskLedAnimation(void *pvParameters) {
    (void)pvParameters;
    uint16_t firstPixelHue = 0;

    for (;;) {
        for (uint16_t i = 0; i < NUM_LEDS; i++) {
            uint16_t pixelHue = firstPixelHue + (i * 65536UL / NUM_LEDS);
            strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
        }
        strip.show();

        firstPixelHue += 256;
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

// Tarea 2: Pulso periódico de estado del sistema
void TaskStatusHeartbeat(void *pvParameters) {
    (void)pvParameters;
    pinMode(PC13, OUTPUT);

    for (;;) {
        digitalWrite(PC13, !digitalRead(PC13));
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup() {
    Serial.begin(115200);
    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.clear();
    strip.show();

    xTaskCreate(TaskLedAnimation, "LedAnim", 256, nullptr, 2, nullptr);
    xTaskCreate(TaskStatusHeartbeat, "Heartbeat", 128, nullptr, 1, nullptr);

    vTaskStartScheduler();
}

void loop() {
    // El planificador de FreeRTOS administra las tareas
}