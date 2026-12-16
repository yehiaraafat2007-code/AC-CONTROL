#include "Config.h" // shared timing functions
#include <avr/io.h> // access Timer1 registers

u32 now(void) // calculate the elapsed time in milliseconds
{
    static uint16_t previous; // remember the previous timer reading

    static u32 ms; // store the total milliseconds

    static u8 fraction; // keep the remaining fraction of a millisecond

    uint16_t ticks = TCNT1; // read the current Timer1 counter

    u32 units = (uint16_t)(ticks - previous) * 2UL + fraction; // 125 timer ticks equal 2 milliseconds

    previous = ticks; // save the current reading for the next calculation

    ms += units / 125; // add the complete milliseconds to the total

    fraction = units % 125; // keep the remaining part for the next calculation

    return ms; // return the elapsed time
}

void waitUs(uint16_t n) // create a short delay in microseconds
{
    while (n--) __builtin_avr_delay_cycles(16); // 16 clock cycles take 1 microsecond at 16 MHz
}