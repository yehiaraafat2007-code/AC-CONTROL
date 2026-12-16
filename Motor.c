#include "Config.h" // shared settings
#include <avr/io.h> // access Arduino registers

#define ENA (1 << 1) // D9 enables and disables the motor
#define IN1 (1 << 3) // D11 connected to IN1
#define IN2 (1 << 2) // D10 connected to IN2
#define STATUS_LED (1 << 5) // D13 built-in LED

void drive(u8 direction) // control the motor using the L298N
{
    PORTB &= ~ENA; // disable the motor before changing direction

    PORTB &= ~(IN1 | IN2 | STATUS_LED); // set both direction pins and LED to low

    if (direction == OFF) { // check if we want to stop

        logLine("Motor command: STOP"); // display stop on the Serial Monitor
        return; // leave the motor disabled
    }

    if (direction == FWD) PORTB |= IN1; // IN1 high and IN2 low gives forward rotation

    if (direction == REV) PORTB |= IN2; // IN2 high and IN1 low gives reverse rotation

    PORTB |= ENA | STATUS_LED; // enable the motor and turn on the LED

    if (direction == FWD) logLine("Motor command: FORWARD"); // show forward command
    else logLine("Motor command: REVERSE"); // show reverse command
}