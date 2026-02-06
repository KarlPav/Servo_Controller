#include "servo.h"
#include <stdio.h>
#include <math.h>

// PWM Configuration for 50Hz
#define PWM_TARGET_FREQ 50.0f       // 50Hz standard servo frequency
#define SYS_CLOCK_FREQ 125000000.0f // 125MHz system clock
// Wrap value is the period of the PWM signal in clock cycles. For 50Hz, period = 1/50s = 20ms = 20000μs
// Calculate wrap value for 50Hz: wrap = (sys_clock / (divider * target_freq)) - 1
#define PWM_WRAP_VALUE 25000        // 20ms = 25000 cycles at 1.25MHz

// Pre-calculated clock divider for 50Hz
#define CLOCK_DIVIDER 100.0f // 125MHz / 100 = 1.25MHz

static uint16_t angle_to_pulse_width(Servo *servo, float angle)
{
    // Convert angle (0-180) to pulse width in microseconds
    if (angle < 0.0f)
        angle = 0.0f;
    if (angle > 180.0f)
        angle = 180.0f;

    return servo->min_pulse_us +
           (uint16_t)((angle / 180.0f) * (servo->max_pulse_us - servo->min_pulse_us));
}

static uint16_t pulse_width_to_level(uint16_t pulse_us)
{
    // Convert microseconds to PWM duty
    // At 1.25MHz clock, 1μs = 1.25 cycles
    // So for 50Hz (20000μs period), duty = (pulse_us * 1.25)
    float duty = pulse_us * (SYS_CLOCK_FREQ / (CLOCK_DIVIDER * 1000000.0f));
    return (uint16_t)duty;
}

static void configure_pwm(Servo *servo)
{
    // Configure PWM for standard 50Hz servo frequency

    // Set GPIO function
    gpio_set_function(servo->gpio_pin, GPIO_FUNC_PWM);

    // Get PWM slice and channel
    servo->pwm_slice = pwm_gpio_to_slice_num(servo->gpio_pin);
    servo->pwm_channel = pwm_gpio_to_channel(servo->gpio_pin);

    // Get default config and modify for servos
    pwm_config config = pwm_get_default_config();

    // Set clock divider for 50Hz frequency
    // Calculation: 125MHz / (divider * (wrap + 1)) = 50Hz
    // We'll use divider=100, wrap=24999 for exact 50Hz
    pwm_config_set_clkdiv(&config, CLOCK_DIVIDER);
    pwm_config_set_wrap(&config, PWM_WRAP_VALUE - 1);

    // Initialize PWM
    pwm_init(servo->pwm_slice, &config, true);

    servo->is_attached = true;
}

void servo_init(Servo *servo, uint gpio_pin, ServoType type)
{
    // Set defaults based on servo type
    servo->type = type;
    servo->gpio_pin = gpio_pin;
    servo->current_angle = 90.0f;
    servo->is_attached = false;

    switch (type)
    {
    case SERVO_SG90:
        servo->min_pulse_us = 500;
        servo->max_pulse_us = 2500;
        servo->neutral_pulse_us = 1500;
        break;
    case SERVO_DIGITAL:
        servo->min_pulse_us = 500;
        servo->max_pulse_us = 2500;
        servo->neutral_pulse_us = 1500;
        break;
    case SERVO_EXTENDED:
        servo->min_pulse_us = 600;
        servo->max_pulse_us = 2400;
        servo->neutral_pulse_us = 1500;
        break;
    case SERVO_CUSTOM:
        // Will be set by servo_init_custom
        return;
    case SERVO_STANDARD:
    default:
        servo->min_pulse_us = 1000;
        servo->max_pulse_us = 2000;
        servo->neutral_pulse_us = 1500;
        break;
    }

    servo_attach(servo);
}

void servo_init_custom(Servo *servo, uint gpio_pin, uint16_t min_pulse_us,
                       uint16_t max_pulse_us, uint16_t neutral_pulse_us)
{
    servo->type = SERVO_CUSTOM;
    servo->gpio_pin = gpio_pin;
    servo->min_pulse_us = min_pulse_us;
    servo->max_pulse_us = max_pulse_us;
    servo->neutral_pulse_us = neutral_pulse_us;
    servo->current_angle = 90.0f;
    servo->is_attached = false;

    servo_attach(servo);
}

void servo_attach(Servo *servo)
{
    if (!servo->is_attached)
    {
        configure_pwm(servo);

        // Set to neutral position
        servo_set_pulse_width(servo, servo->neutral_pulse_us);

        printf("Servo attached to GPIO %d\n", servo->gpio_pin);
        printf("Type: %d, Pulse range: %d-%d μs, Neutral: %d μs\n",
               servo->type, servo->min_pulse_us, servo->max_pulse_us,
               servo->neutral_pulse_us);
    }
}

void servo_detach(Servo *servo)
{
    if (servo->is_attached)
    {
        pwm_set_chan_level(servo->pwm_slice, servo->pwm_channel, 0);
        servo->is_attached = false;
        printf("Servo detached from GPIO %d\n", servo->gpio_pin);
    }
}

void servo_set_angle(Servo *servo, float angle)
{
    if (!servo->is_attached)
        return;

    servo->current_angle = angle;
    uint16_t pulse_us = angle_to_pulse_width(servo, angle);
    servo_set_microseconds(servo, pulse_us);
}

void servo_set_angle_rad(Servo *servo, float angle_rad)
{
    // Convert radians to degrees (0-180 range)
    float angle_deg = angle_rad * (180.0f / M_PI);
    servo_set_angle(servo, angle_deg);
}

void servo_set_pulse_width(Servo *servo, uint16_t pulse_width_us)
{
    if (!servo->is_attached)
        return;

    // Clamp to safe range with some margin
    uint16_t safe_min = servo->min_pulse_us - 100;
    uint16_t safe_max = servo->max_pulse_us + 100;

    if (pulse_width_us < safe_min)
        pulse_width_us = safe_min;
    if (pulse_width_us > safe_max)
        pulse_width_us = safe_max;

    // Update current angle approximation
    servo->current_angle = ((float)(pulse_width_us - servo->min_pulse_us) /
                            (float)(servo->max_pulse_us - servo->min_pulse_us)) *
                           180.0f;

    servo_set_microseconds(servo, pulse_width_us);
}

void servo_set_microseconds(Servo *servo, uint16_t us)
{
    if (!servo->is_attached)
        return;

    uint16_t duty = pulse_width_to_level(us);
    pwm_set_chan_level(servo->pwm_slice, servo->pwm_channel, duty);

    // Debug output
    // printf("GPIO %d: %dμs -> duty %d\n", servo->gpio_pin, us, duty);
}

float servo_get_angle(Servo *servo)
{
    return servo->current_angle;
}

float servo_get_angle_rad(Servo *servo)
{
    return servo->current_angle * (M_PI / 180.0f);
}

bool servo_is_attached(Servo *servo)
{
    return servo->is_attached;
}

void servo_calibrate(Servo *servo, uint16_t min_us, uint16_t max_us, uint16_t neutral_us)
{
    servo->min_pulse_us = min_us;
    servo->max_pulse_us = max_us;
    servo->neutral_pulse_us = neutral_us;
    printf("Servo recalibrated: %d-%d μs (neutral: %d)\n", min_us, max_us, neutral_us);
}