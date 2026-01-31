#include "servo.h"
#include <stdio.h>

// Constants
#define PWM_CLOCK_FREQ 125000000                  // 125 MHz
#define PWM_WRAP 20000                            // 20ms period for 50Hz servo frequency
#define US_TO_LEVEL(us) ((us * PWM_WRAP) / 20000) // Convert microseconds to PWM level

void servo_init(Servo *servo, uint gpio_pin, uint16_t min_pulse, uint16_t max_pulse)
{
    // Initialize servo struct
    servo->gpio_pin = gpio_pin;
    servo->min_pulse = min_pulse;
    servo->max_pulse = max_pulse;
    servo->current_angle = -1; // Indicates uninitialized

    // Configure GPIO for PWM
    gpio_set_function(gpio_pin, GPIO_FUNC_PWM);

    // Get PWM slice and channel
    servo->pwm_slice = pwm_gpio_to_slice_num(gpio_pin);
    servo->pwm_channel = pwm_gpio_to_channel(gpio_pin);

    // Configure PWM
    pwm_config config = pwm_get_default_config();
    pwm_config_set_wrap(&config, PWM_WRAP);
    pwm_config_set_clkdiv(&config, 1.0f); // No clock division
    pwm_init(servo->pwm_slice, &config, true);

    // Set initial position to middle
    servo_set_angle(servo, 90.0);

    printf("Servo initialized on GPIO %d (Slice %d, Channel %d)\n",
           gpio_pin, servo->pwm_slice, servo->pwm_channel);
}

void servo_set_angle(Servo *servo, float angle)
{
    // Clamp angle between 0 and 180 degrees
    if (angle < 0)
        angle = 0;
    if (angle > 180)
        angle = 180;

    // Calculate pulse width in microseconds
    uint16_t pulse_width = servo->min_pulse +
                           (angle / 180.0) * (servo->max_pulse - servo->min_pulse);

    // Convert to PWM level and set
    uint16_t level = US_TO_LEVEL(pulse_width);
    pwm_set_chan_level(servo->pwm_slice, servo->pwm_channel, level);

    // Store current angle
    servo->current_angle = angle;
}

void servo_set_pulse(Servo *servo, uint16_t pulse_width_us)
{
    // Directly set pulse width in microseconds
    if (pulse_width_us < servo->min_pulse)
        pulse_width_us = servo->min_pulse;
    if (pulse_width_us > servo->max_pulse)
        pulse_width_us = servo->max_pulse;

    // Convert to PWM level and set
    uint16_t level = US_TO_LEVEL(pulse_width_us);
    pwm_set_chan_level(servo->pwm_slice, servo->pwm_channel, level);

    // Calculate and store approximate angle
    servo->current_angle = ((float)(pulse_width_us - servo->min_pulse) /
                            (servo->max_pulse - servo->min_pulse)) *
                           180.0;
}

float servo_get_current_angle(Servo *servo)
{
    return servo->current_angle;
}

void servo_detach(Servo *servo)
{
    // Disable PWM output (set duty cycle to 0)
    pwm_set_chan_level(servo->pwm_slice, servo->pwm_channel, 0);
    printf("Servo on GPIO %d detached\n", servo->gpio_pin);
}

void servo_sweep(Servo *servo, float start_angle, float end_angle, float step, uint delay_ms)
{
    if (step == 0)
        return;

    if (start_angle < end_angle)
    {
        // Forward sweep
        for (float angle = start_angle; angle <= end_angle; angle += step)
        {
            servo_set_angle(servo, angle);
            sleep_ms(delay_ms);
        }
    }
    else
    {
        // Reverse sweep
        for (float angle = start_angle; angle >= end_angle; angle -= step)
        {
            servo_set_angle(servo, angle);
            sleep_ms(delay_ms);
        }
    }
}