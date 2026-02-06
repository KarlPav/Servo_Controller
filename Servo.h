#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"

// Common servo types pulse ranges (in microseconds)
typedef enum
{
    SERVO_STANDARD = 0, // 1000-2000μs (most analog servos)
    SERVO_SG90,         // 500-2500μs (TowerPro SG90/other micro servos)
    SERVO_DIGITAL,      // 500-2500μs (digital servos like TD-8120MG)
    SERVO_EXTENDED,     // 600-2400μs (some servos)
    SERVO_CUSTOM        // User-defined range
} ServoType;

// Servo structure
typedef struct
{
    uint gpio_pin;
    uint pwm_slice;
    uint pwm_channel;
    uint16_t min_pulse_us;
    uint16_t max_pulse_us;
    uint16_t neutral_pulse_us;
    float current_angle;
    bool is_attached;
    ServoType type;
} Servo;

// Function prototypes
void servo_init(Servo *servo, uint gpio_pin, ServoType type);
void servo_init_custom(Servo *servo, uint gpio_pin, uint16_t min_pulse_us, uint16_t max_pulse_us, uint16_t neutral_pulse_us);
void servo_attach(Servo *servo);
void servo_detach(Servo *servo);
void servo_set_angle(Servo *servo, float angle);
void servo_set_angle_rad(Servo *servo, float angle_rad);
void servo_set_pulse_width(Servo *servo, uint16_t pulse_width_us);
void servo_set_microseconds(Servo *servo, uint16_t us);
float servo_get_angle(Servo *servo);
float servo_get_angle_rad(Servo *servo);
bool servo_is_attached(Servo *servo);
void servo_calibrate(Servo *servo, uint16_t min_us, uint16_t max_us, uint16_t neutral_us);

#endif // SERVO_H