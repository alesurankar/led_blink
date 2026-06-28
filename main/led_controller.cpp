#include "led_controller.h"


void LEDController::init() 
{
  gpio_reset_pin(pin);
  gpio_set_direction(pin, GPIO_MODE_OUTPUT);
  gpio_set_level(pin, 0);
}

void LEDController::on() 
{
  state = true;
  gpio_set_level(pin, 1);
}

void LEDController::off() 
{
  state = false;
  gpio_set_level(pin, 0);
}

void LEDController::toggle() 
{
  state = !state;
  gpio_set_level(pin, state);
}
