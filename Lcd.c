#include "Config.h" // shared settings and LCD address

static u8 pulse(u8 data) // send four bits to the LCD
{
    return put(data | 8) && put(data | 12) && put(data | 8); // switch enable low, high then low while keeping the backlight on
}

static u8 ready; // remember if the LCD is ready

static void sendLCD(u8 value, u8 isText) // send a character or a command
{
    if (!ready) return; // do nothing if LCD communication failed

    u8 ok = start(LCD_ADDR << 1, 0) && pulse((value & 0xF0) | isText) // send the first four bits
            && pulse((value << 4) | isText); // send the remaining four bits

    ready = finish(ok); // finish communication and check if it worked

    waitUs(50); // give the LCD time to process the data
}

void initLCD(void) // initialise the LCD screen
{
    waitUs(50000); // wait for the LCD to power up

    for (u8 i = 0; i < 4; i++) { // LCD startup sequence

        ready = finish(start(LCD_ADDR << 1, 0) && pulse(i == 3 ? 0x20 : 0x30)); // switch to 4 bit communication

        if (!ready) return; // stop if the LCD does not respond

        waitUs(5000); // wait between startup commands
    }

    sendLCD(0x28, 0); // select 4 bit mode and two rows
    sendLCD(0x0C, 0); // turn on display and hide cursor
    sendLCD(0x06, 0); // move cursor right after each character
    sendLCD(0x01, 0); // clear the screen

    waitUs(2500); // clearing the screen needs extra time
}

void line(u8 row, const char *text) // display a complete line
{
    sendLCD(row ? 0xC0 : 0x80, 0); // 0x80 is the first row and 0xC0 is the second row

    for (u8 i = 0; i < 16; i++) sendLCD(text[i], 1); // send all 16 characters

    logLine(text); // display the same message on the Serial Monitor
}

void two(char *p, u8 value) // split a number into two digits
{
    p[0] = '0' + value / 10; // get the tens digit
    p[1] = '0' + value % 10; // get the units digit
}

static void showTemperatures(void) // display current and required temperatures
{
    char top[] = "T --.-C S --C   "; // T is current temperature and S is the target

    if (temp >= 0) { // check if the sensor reading is valid

        two(top + 2, temp / 10); // 265 divided by 10 gives 26

        top[5] = '0' + temp % 10; // get the decimal digit 5 to display 26.5
    }

    two(top + 10, target); // display the required temperature

    if (saveError) { top[14] = 'E'; top[15] = '!'; } // show E! if EEPROM communication failed

    line(0, top); // print everything on the first row
}

static void showEntry(void) // display the temperature being entered
{
    if (invalidEntry) { // check if the temperature is outside the allowed range

        line(1, "Retry 16-40 + # "); // ask the user to enter it again
        return;
    }

    char prompt[] = "Set 16-40  __ # "; // message for setting the temperature

    if (digits == 1) prompt[11] = '0' + entry; // display the first digit

    if (digits == 2) two(prompt + 11, entry); // display both digits

    line(1, prompt); // show the entry on the second row
}

static void showStatus(void) // display motor status and time
{
    char bottom[] = "OFF        --:--"; // default second row

    static const char names[][4] = {"OFF", "FWD", "REV"}; // possible motor states

    for (u8 i = 0; i < 3; i++) bottom[i] = names[motor][i]; // copy the motor state to the LCD text

    if (mode == AUTO) bottom[4] = 'A'; // A means automatic mode

    if (mode == AUTO && temp < 0) { // check for sensor error in automatic mode

        bottom[6] = 'E';
        bottom[7] = 'R';
        bottom[8] = 'R'; // display ERR
    }

    if (waitSeconds) { // check if the motor is waiting to reverse

        bottom[5] = 'W'; // W means waiting
        two(bottom + 6, waitSeconds); // display remaining seconds
        bottom[8] = 's';
    }

    showTime(bottom + 11); // display the RTC time at the end of the row

    line(1, bottom); // print the second row
}

void display(void) // update the complete LCD
{
    showTemperatures(); // always show the temperatures

    if (editing) showEntry(); // show temperature entry if the user pressed star
    else showStatus(); // otherwise show motor status and time
}