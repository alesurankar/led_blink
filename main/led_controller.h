#pragma once
#include "driver/gpio.h"

enum class BlinkMode
{
  SLOW,
  FAST,
  DOUBLE,
  HEARTBEAT
};

class LEDController
{
public:
  explicit LEDController(gpio_num_t p) : pin(p) {}
  void init();
  void on();
  void off();
  void toggle();
private:
  gpio_num_t pin;
  bool state = false;
};
