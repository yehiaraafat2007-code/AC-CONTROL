#include "Config.h" // shared functions and settings
#include <avr/io.h> // allows access to Arduino hardware registers

static void initPins(void) // set the input and output pins
{
    PORTB = 0; // start with the port B outputs low
    DDRB = 0x2E; // set D9, D10, D11 and D13 as outputs
    DDRD = 0; // initially set port D pins as inputs
    PORTD = 0x3C; // enable internal pull-ups for keypad columns D2 to D5
}

static void initCommunication(void) // setup I2C and UART
{
    PORTC = 0x30; // enable pull-ups on A4 SDA and A5 SCL
    TWSR = 0; // set the I2C prescaler to 1
    TWBR = 72; // gives an I2C speed of 100 kHz at 16 MHz

    UBRR0 = 103; // set serial communication to 9600 baud
    UCSR0A = 0; // use normal serial speed
    UCSR0B = 0x18; // enable transmitting and receiving
    UCSR0C = 6; // use 8 data bits, no parity and 1 stop bit
}

static void initSampling(void) // setup the ADC and timer
{
    ADMUX = 0x40; // select A0 for the LM35 and use the supply as reference
    ADCSRA = 0x87; // enable ADC and divide the clock by 128
    TCCR1A = 0; // use Timer1 in normal mode
    TCCR1B = 4; // divide the 16 MHz clock by 256
}

void App_Init(void) // this function runs once at startup
{
    initPins(); // setup the Arduino pins
    initSampling(); // setup temperature measurement and timing
    initCommunication(); // start I2C and serial communication

    logLine("Climate panel - native C 4x4"); // startup message

    drive(OFF); // make sure the motor starts switched off
    initLCD(); // prepare the LCD
    restore(); // get the last saved temperature from EEPROM
}

static u8 handleInput(u32 ms) // check both keypad and serial inputs
{
    char key = readKey(ms); // store the pressed keypad button
    char command = serialCommand(); // check for a command from the computer

    if (command == 'S') { // stop command has priority
        editing = 0; // exit temperature setting mode
        mode = OFF; // stop the motor
    } else if (key) { // check if a button was pressed

        keypress(key); // perform the function of that button

        char message[] = "Key:  ";
        message[5] = key; // put the pressed character inside the message
        logLine(message); // show the button on the Serial Monitor

    } else if (!editing) { // only control direction when we are not entering a temperature

        if (command == 'F') mode = FWD; // forward
        if (command == 'R') mode = REV; // reverse
    }

    return key || command; // return 1 if we received any input
}

static void sampleTemperature(u32 ms) // take temperature readings
{
    static u32 lastSample; // remember when we took the last reading
    static u8 first = 1; // allows the first reading immediately

    if (!first && ms - lastSample < 500) return; // wait 500 ms between readings

    temp = measure(); // read the LM35 temperature
    lastSample = ms; // save the current time
    first = 0; // first reading is completed
}

static void refreshScreen(u32 ms, u8 changed) // update the LCD
{
    static u32 lastDisplay; // save the last LCD update time
    static u8 first = 1;

    if (!first && !changed && ms - lastDisplay < 1000) return; // update every second unless something changes

    display(); // show the new readings
    lastDisplay = ms; // remember when we updated the LCD
    first = 0;
}

void App_Run(void) // this function keeps repeating
{
    u32 ms = now(); // get the current time in milliseconds
    u8 oldMotor = motor; // keep the previous motor state
    u8 input = handleInput(ms); // check the keypad and serial commands

    sampleTemperature(ms); // check if it is time to read the sensor

    ms = now(); // update the time again
    control(ms); // decide the motor direction

    refreshScreen(ms, input || motor != oldMotor); // update LCD if a key was pressed or motor changed
}