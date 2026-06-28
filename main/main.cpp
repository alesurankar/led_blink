#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "led_controller.h"
#include "pwm_led.h"
#include "button.h"


#define BLINK_GPIO  GPIO_NUM_18   // on/off blink LED
#define PWM_GPIO    GPIO_NUM_19   // brightness-controlled (PWM) LED
#define BUTTON_GPIO GPIO_NUM_16   // external button: pin -> button -> GND

static const char *TAG = "led_blink";

// Shared state: the button task writes it, the blink task reads it.
// A single aligned int written/read this way is safe enough for a demo;
// the "proper" tools for task-to-task signalling are queues/semaphores.
static volatile int g_mode = 0;
static constexpr int NUM_MODES = 4;


// --- Task 1: blink-mode demo on pin 18, mode chosen by the button --------
static void blink_task(void *arg)
{
  LEDController led(BLINK_GPIO);
  led.init();

  while (true) {

    switch (static_cast<BlinkMode>(g_mode)) {

    case BlinkMode::SLOW:
      led.toggle();
      vTaskDelay(pdMS_TO_TICKS(800));
      break;

    case BlinkMode::FAST:
      led.toggle();
      vTaskDelay(pdMS_TO_TICKS(150));
      break;

    case BlinkMode::DOUBLE:
      led.on();
      vTaskDelay(pdMS_TO_TICKS(100));
      led.off();
      vTaskDelay(pdMS_TO_TICKS(100));
      led.on();
      vTaskDelay(pdMS_TO_TICKS(100));
      led.off();
      vTaskDelay(pdMS_TO_TICKS(600));
      break;

    case BlinkMode::HEARTBEAT:
      led.on();
      vTaskDelay(pdMS_TO_TICKS(80));
      led.off();
      vTaskDelay(pdMS_TO_TICKS(80));
      led.on();
      vTaskDelay(pdMS_TO_TICKS(80));
      led.off();
      vTaskDelay(pdMS_TO_TICKS(900));
      break;
    }
  }
}


// --- Task 2: smooth "breathing" brightness on pin 19 ---------------------
static void breathe_task(void *arg)
{
  PWMLed led(PWM_GPIO);
  led.init();

  const float step    = 1.0f;   // % per update
  const int   step_ms = 15;     // time between updates

  while (true) {
    for (float b = 0.0f; b <= 100.0f; b += step) {
      led.setBrightness(b);
      vTaskDelay(pdMS_TO_TICKS(step_ms));
    }
    for (float b = 100.0f; b >= 0.0f; b -= step) {
      led.setBrightness(b);
      vTaskDelay(pdMS_TO_TICKS(step_ms));
    }
  }
}


// --- Task 3: poll the button and advance the blink mode on each press ----
static void button_task(void *arg)
{
  Button btn(BUTTON_GPIO);   // active-low by default (BOOT button)
  btn.init();

  while (true) {
    if (btn.update()) {                 // true once per fresh press
      g_mode = (g_mode + 1) % NUM_MODES;
      ESP_LOGI(TAG, "button pressed -> mode %d", g_mode);
    }
    vTaskDelay(pdMS_TO_TICKS(10));       // poll at 100 Hz
  }
}


extern "C" void app_main(void)
{
  xTaskCreate(blink_task,   "blink",   2048, nullptr, 5, nullptr);
  xTaskCreate(breathe_task, "breathe", 2048, nullptr, 5, nullptr);
  xTaskCreate(button_task,  "button",  2048, nullptr, 5, nullptr);
}
