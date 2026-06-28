#pragma once
#include "driver/gpio.h"
#include <cstdint>

// A debounced push button read by polling.
// Call update() frequently (e.g. every 10 ms in a task); it returns true
// exactly once per physical press.
class Button
{
public:
  // active_low = true: pin reads 0 when pressed (button wired to GND +
  // internal pull-up). This is the most common wiring
  explicit Button(gpio_num_t pin, bool active_low = true);
  void init();
  bool isPressed() const;  // current debounced state (held down?)
  bool update();           // true once on each fresh press (edge)
private:
  bool readRaw() const;
  gpio_num_t pin;
  bool       active_low;
  bool     stable           = false;  // debounced pressed state
  bool     last_raw         = false;  // last raw reading
  uint32_t last_change_tick = 0;      // when the raw reading last changed
  static constexpr uint32_t DEBOUNCE_MS = 25;
};
