#pragma once
#include "driver/gpio.h"
#include "driver/ledc.h"


class PWMLed
{
public:
  PWMLed(gpio_num_t pin,
         ledc_channel_t channel = LEDC_CHANNEL_0,
         ledc_timer_t   timer   = LEDC_TIMER_0);
  void init();
  void setBrightness(float percent);
private:
  gpio_num_t     pin;
  ledc_channel_t channel;
  ledc_timer_t   timer;
  static constexpr ledc_mode_t MODE       = LEDC_LOW_SPEED_MODE;
  static constexpr ledc_timer_bit_t RESOLUTION = LEDC_TIMER_13_BIT;
  static constexpr uint32_t FREQ_HZ    = 5000;
  static constexpr uint32_t MAX_DUTY   = (1u << 13) - 1;
};
