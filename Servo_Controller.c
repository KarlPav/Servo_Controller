#include <stdio.h>
#include "pico/stdlib.h"
#include "Servo.h"

#define BASE_SERVO_PIN 1
#define ARM_SERVO_PIN 17
#define GRIP_SERVO_PIN 18

int main()
{
    stdio_init_all();
    printf("=== Multi-Servo Control Example ===\n");

    // Create and initialize servo instances
    Servo base_servo, arm_servo, grip_servo;

    // Initialize servos with different pulse ranges if needed
    servo_init(&base_servo, BASE_SERVO_PIN, 1000, 2000); // Standard servo
    servo_init(&arm_servo, ARM_SERVO_PIN, 500, 2500);   // Extended range servo
    servo_init(&grip_servo, GRIP_SERVO_PIN, 1000, 2000); // Standard servo

    sleep_ms(1000); // Wait for servos to initialize

    // Example 1: Individual control
    printf("\nMoving base servo to 45 degrees...\n");
    servo_set_angle(&base_servo, 45.0);
    sleep_ms(1000);

    printf("Current base angle: %.1f degrees\n", servo_get_current_angle(&base_servo));

    // Example 2: Sequence of movements
    printf("\nPerforming arm sequence...\n");
    servo_set_angle(&arm_servo, 0);
    sleep_ms(500);
    servo_set_angle(&arm_servo, 90);
    sleep_ms(500);
    servo_set_angle(&arm_servo, 180);
    sleep_ms(500);

    // Example 3: Sweep motion
    printf("\nSweeping grip servo...\n");
    servo_sweep(&grip_servo, 0, 180, 5, 50);
    servo_sweep(&grip_servo, 180, 0, 5, 50);

    // Example 4: Direct pulse control
    printf("\nUsing direct pulse control...\n");
    servo_set_pulse(&base_servo, 1500); // 1.5ms pulse (middle)
    sleep_ms(1000);

    // Example 5: Smooth coordinated movement
    printf("\nCoordinated movement...\n");
    for (float pos = 0; pos <= 180; pos += 2)
    {
        servo_set_angle(&base_servo, pos);
        servo_set_angle(&arm_servo, 180 - pos); // Opposite direction
        servo_set_angle(&grip_servo, pos / 2);  // Half the movement
        sleep_ms(30);
    }

    // Return to neutral positions
    printf("\nReturning to neutral positions...\n");
    servo_set_angle(&base_servo, 90);
    servo_set_angle(&arm_servo, 90);
    servo_set_angle(&grip_servo, 90);

    printf("\nDemo complete!\n");

    while (true)
    {
        // Your main loop here
        sleep_ms(1000);
    }

    return 0;
}