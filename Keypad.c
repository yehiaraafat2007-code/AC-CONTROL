#include "Config.h" // shared settings
#include <avr/io.h> // access the Arduino pins

static void selectRow(u8 row) // activate one keypad row at a time
{
    if (row == 0) DDRB |= 1 << 4; // first row connected to D12
    if (row == 1) DDRB |= 1 << 0; // second row connected to D8
    if (row == 2) DDRD |= 1 << 7; // third row connected to D7
    if (row == 3) DDRD |= 1 << 6; // fourth row connected to D6
}

static u8 readRow(u8 row) // check which column is connected to the selected row
{
    selectRow(row); // pull the selected row low

    waitUs(15); // give the electrical signals time to settle

    u8 pins = PIND; // read the column pins together

    DDRB &= ~0x11; // return D12 and D8 to inputs without changing motor pins
    DDRD &= ~0xC0; // return D7 and D6 to inputs

    return pins; // return the readings
}

static char scan(void) // scan the complete keypad
{
    static const char keys[4][5] = {"123A", "456B", "789C", "*0#D"}; // actual keypad layout

    static const u8 columns[4] = {5, 4, 3, 2}; // column pins from left to right

    char result = 0; // initially no button is pressed

    for (u8 row = 0; row < 4; row++) { // check all four rows

        u8 pins = readRow(row); // get the readings for this row

        for (u8 col = 0; col < 4; col++) { // check all four columns

            if (pins & (1 << columns[col])) continue; // skip if the column is high

            char key = keys[row][col]; // find the button using its row and column

            if (key == '0' && !editing) return '0'; // zero stops the motor unless entering a temperature

            result = result ? '!' : key; // mark multiple button presses
        }
    }

    if (result == '!') return 0; // ignore unclear readings from multiple buttons

    return result; // return the detected button
}

char readKey(u32 ms) // prevent one press from registering many times
{
    static char previous, stable; // remember the previous and accepted readings
    static u32 changed; // time when the reading last changed

    char key = scan(); // get the current keypad reading

    if (key != previous) { // check if the reading changed

        previous = key; // save the new reading
        changed = ms; // restart the debounce timer
    }

    if (key == stable || ms - changed < 30) return 0; // wait 30 ms and ignore a held button

    stable = key; // accept the new button
    return key; // send the button to the main program
}