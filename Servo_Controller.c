#include <stdio.h>
#include "pico/stdlib.h"
#include "servo.h"

int main()
{
    stdio_init_all();
    sleep_ms(2000); // Wait for serial

    printf("=== Universal Servo Test ===\n\n");

    // Test with different servo types
    Servo servo1, servo2, servo3;

    printf("1. Testing with SERVO_STANDARD (1000-2000μs)\n");
    servo_init(&servo1, 16, SERVO_STANDARD);
    servo_set_angle(&servo1, 0);
    sleep_ms(1000);
    servo_set_angle(&servo1, 180);
    sleep_ms(1000);
    servo_set_angle(&servo1, 90);
    sleep_ms(1000);

    printf("\n2. Testing with SERVO_SG90 (500-2500μs)\n");
    servo_init(&servo2, 17, SERVO_SG90);
    for (int i = 0; i <= 180; i += 45)
    {
        printf("  Setting angle: %d°\n", i);
        servo_set_angle(&servo2, i);
        sleep_ms(500);
    }

    printf("\n3. Testing with custom range (for your TD-8120MG)\n");
    servo_init_custom(&servo3, 18, 600, 2400, 1500);

    // Test pulse width directly
    printf("  Testing pulse widths:\n");
    int test_pulses[] = {600, 900, 1200, 1500, 1800, 2100, 2400, 1500};
    for (int i = 0; i < 8; i++)
    {
        printf("    Pulse: %dμs\n", test_pulses[i]);
        servo_set_pulse_width(&servo3, test_pulses[i]);
        sleep_ms(500);
    }

    printf("\n4. Finding your servo's range:\n");
    printf("   This will help you calibrate any servo\n");

    Servo test_servo;
    servo_init_custom(&test_servo, 19, 400, 2600, 1500); // Wide safe range

    // Find minimum pulse (0 degrees)
    printf("   Finding 0° position...\n");
    for (int pulse = 400; pulse <= 1200; pulse += 50)
    {
        printf("    Trying %dμs\n", pulse);
        servo_set_pulse_width(&test_servo, pulse);
        sleep_ms(500);
    }

    printf("   What pulse width gives you 0°? ");
    // Note this value for your servo

    // Find maximum pulse (180 degrees)
    printf("   Finding 180° position...\n");
    for (int pulse = 1800; pulse <= 2600; pulse += 50)
    {
        printf("    Trying %dμs\n", pulse);
        servo_set_pulse_width(&test_servo, pulse);
        sleep_ms(500);
    }
    printf("   What pulse width gives you 180°? ");
    // Note this value

    printf("\n=== Calibration Complete ===\n");
    printf("Use servo_init_custom() with your found values:\n");
    printf("servo_init_custom(&my_servo, pin, YOUR_MIN, YOUR_MAX, (YOUR_MIN+YOUR_MAX)/2);\n");

    while (true)
    {
        // Demo mode
        static float angle = 0;
        angle += 0.5f;
        if (angle > 180)
            angle = 0;

        servo_set_angle(&servo1, angle);
        servo_set_angle(&servo2, 180 - angle);
        servo_set_angle(&servo3, angle * 0.5f);

        sleep_ms(20);
    }

    return 0;
}