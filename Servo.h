#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"

// Servo configuration structure
typedef struct
{
    uint gpio_pin;
    uint pwm_slice;
    uint pwm_channel;
    uint16_t min_pulse;  // microseconds for 0 degrees
    uint16_t max_pulse;  // microseconds for 180 degrees
    float current_angle; // Last set angle
} Servo;

// Function prototypes
void servo_init(Servo *servo, uint gpio_pin, uint16_t min_pulse, uint16_t max_pulse);
void servo_set_angle(Servo *servo, float angle);
void servo_set_pulse(Servo *servo, uint16_t pulse_width_us);
float servo_get_current_angle(Servo *servo);
void servo_detach(Servo *servo);

// Helper functions
void servo_sweep(Servo *servo, float start_angle, float end_angle, float step, uint delay_ms);

#endif // SERVO_H