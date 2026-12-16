#include "Config.h" // shared settings
#include <avr/io.h> // access the ADC registers

int measure(void) // measure temperature using the LM35
{
    u32 sum = 0; // store the total of the readings

    for (u8 i = 0; i < 16; i++) { // take 16 readings to reduce fluctuations

        ADCSRA |= 64; // set bit 6 to start ADC conversion

        while (ADCSRA & 64) {} // wait until the conversion finishes

        sum += ADC; // add the current reading to the total
    }

    int value = (sum * VREF_MV + 8192) / (16UL * 1024); // average the readings and convert to mV, 8192 is for rounding

    if (value < 10 || value > 990) return -1; // reject readings outside 1 to 99 C

    return value; // LM35 gives 10 mV per degree so 260 mV means 26 C
}

static u8 decimal(u8 value) // convert the RTC reading from BCD to decimal
{
    return 10 * (value >> 4) + (value & 15); // get the tens and units separately, for example 0x25 becomes 25
}

void showTime(char *p) // read the time from the DS3231
{
    u8 clock[2]; // store minutes and hours

    if (!readBytes(RTC_ADDR, 1, clock, 2)) return; // read two bytes starting from register 1

    u8 minute = decimal(clock[0]); // convert minutes to decimal

    u8 h = clock[1]; // get the hour register

    u8 hour = decimal(h & 63); // keep the hour digits

    if (h & 64) hour = decimal(h & 31) % 12 + ((h & 32) ? 12 : 0); // convert 12 hour format to 24 hour format if needed

    if (hour > 23 || minute > 59) return; // ignore invalid time readings

    two(p, hour); // display the hours

    two(p + 3, minute); // skip the colon and display the minutes
}