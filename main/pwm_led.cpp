#include "pwm_led.h"

PWMLed::PWMLed(gpio_num_t pin, ledc_channel_t channel, ledc_timer_t timer)
  : 
  pin(pin), 
  channel(channel), 
  timer(timer) 
{}

void PWMLed::init()
{
  // 1. Configure the timer: defines the PWM frequency and resolution.
  ledc_timer_config_t timer_cfg = {};
  timer_cfg.speed_mode      = MODE;
  timer_cfg.duty_resolution = RESOLUTION;
  timer_cfg.timer_num       = timer;
  timer_cfg.freq_hz         = FREQ_HZ;
  timer_cfg.clk_cfg         = LEDC_AUTO_CLK;
  ledc_timer_config(&timer_cfg);

  // 2. Bind a channel to that timer and to our GPIO pin.
  ledc_channel_config_t ch_cfg = {};
  ch_cfg.gpio_num   = pin;
  ch_cfg.speed_mode = MODE;
  ch_cfg.channel    = channel;
  ch_cfg.timer_sel  = timer;
  ch_cfg.duty       = 0;   // start off
  ch_cfg.hpoint     = 0;
  ledc_channel_config(&ch_cfg);
}

void PWMLed::setBrightness(float percent)
{
  if (percent < 0.0f)   percent = 0.0f;
  if (percent > 100.0f) percent = 100.0f;

  uint32_t duty = static_cast<uint32_t>((percent / 100.0f) * MAX_DUTY);

  ledc_set_duty(MODE, channel, duty);
  ledc_update_duty(MODE, channel); // changes only take effect after this
}
