#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "led_controller.h"
#include "pwm_led.h"


#define BLINK_GPIO GPIO_NUM_18   // on/off blink LED
#define PWM_GPIO   GPIO_NUM_19   // brightness-controlled (PWM) LED


// --- Task 1: your existing blink-mode demo, on pin 18 ---------------------
static void blink_task(void *arg)
{
  LEDController led(BLINK_GPIO);
  led.init();

  BlinkMode mode = BlinkMode::SLOW;
  int counter = 0;

  while (true) {

    switch (mode) {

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

    counter++;

    // change mode every ~10 seconds
    if (counter % 20 == 0) {
      mode = static_cast<BlinkMode>((static_cast<int>(mode) + 1) % 4);
    }
  }
}


// --- Task 2: smooth "breathing" brightness on pin 19 ---------------------
static void breathe_task(void *arg)
{
  PWMLed led(PWM_GPIO);
  led.init();

  const float step      = 1.0f;   // % per update
  const int   step_ms   = 15;     // time between updates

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


extern "C" void app_main(void)
{
  // Each LED runs in its own task so neither blocks the other.
  xTaskCreate(blink_task,   "blink",   2048, nullptr, 5, nullptr);
  xTaskCreate(breathe_task, "breathe", 2048, nullptr, 5, nullptr);
}
