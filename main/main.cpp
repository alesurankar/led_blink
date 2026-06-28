#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_controller.h"


#define LED_GPIO GPIO_NUM_18


extern "C" void app_main(void)
{
  LEDController led(LED_GPIO);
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
