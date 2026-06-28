#include "button.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

Button::Button(gpio_num_t pin, bool active_low)
  : 
  pin(pin), 
  active_low(active_low) 
{}

void Button::init()
{
  gpio_config_t cfg = {};
  cfg.pin_bit_mask = 1ULL << pin;
  cfg.mode         = GPIO_MODE_INPUT;
  cfg.pull_up_en   = active_low ? GPIO_PULLUP_ENABLE   : GPIO_PULLUP_DISABLE;
  cfg.pull_down_en = active_low ? GPIO_PULLDOWN_DISABLE : GPIO_PULLDOWN_ENABLE;
  cfg.intr_type    = GPIO_INTR_DISABLE;
  gpio_config(&cfg);

  last_raw         = readRaw();
  stable           = last_raw;
  last_change_tick = xTaskGetTickCount();
}

bool Button::readRaw() const
{
  int level = gpio_get_level(pin);
  return active_low ? (level == 0) : (level == 1);
}

bool Button::isPressed() const
{
  return stable;
}

// Debounce: only accept the new reading once it has held steady for
// DEBOUNCE_MS. Mechanical buttons "bounce" (rapidly flicker) for a few ms
// when pressed; without this you'd register one press as many.
bool Button::update()
{
  bool     raw = readRaw();
  uint32_t now = xTaskGetTickCount();

  if (raw != last_raw) {
    last_raw         = raw;
    last_change_tick = now;
  }

  bool fresh_press = false;

  if ((now - last_change_tick) >= pdMS_TO_TICKS(DEBOUNCE_MS)) {
    if (raw != stable) {
      stable = raw;
      if (stable) {
        fresh_press = true;  // transitioned released -> pressed
      }
    }
  }

  return fresh_press;
}
