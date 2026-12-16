#pragma once // prevents including this file more than once
#include <stdint.h> // allows us to use fixed size variables

#if F_CPU != 16000000UL // check that the Arduino runs at 16 MHz
#error Select the classic 16 MHz Arduino Uno
#endif

#ifdef __cplusplus // check if we are compiling using C++
extern "C" { // allows the Arduino sketch to call our C functions
#endif

typedef uint8_t u8; // shorter name for an 8 bit unsigned variable
typedef uint32_t u32; // used for larger numbers like time

enum {OFF = 0, FWD = 1, REV = 2, AUTO = 3}; // each number represents a motor mode

#define DEAD_MS      3000UL // 3 seconds before changing motor direction
#define VREF_MV      5000UL // Arduino reference voltage is 5V or 5000mV
#define MIN_TEMP     16 // minimum temperature the user can enter
#define MAX_TEMP     40 // maximum temperature the user can enter

#define LCD_ADDR     0x27 // I2C address of the LCD
#define EE_ADDR      0x50 // I2C address of the EEPROM
#define EE_OFFSET    0x70 // location where we store the temperature
#define RTC_ADDR     0x68 // I2C address of the RTC

extern u8 mode, motor, target, editing, entry, digits, saveError, invalidEntry; // variables shared between files
extern u8 waitSeconds; // remaining time before reversing
extern int temp; // current temperature, 265 means 26.5 C

void App_Init(void); // initialise the system
void App_Run(void); // run the main program repeatedly
void keypress(char key); // handle the pressed button
void control(u32 ms); // decide what the motor should do
void drive(u8 direction); // control the H bridge outputs
char readKey(u32 ms); // read the keypad
int measure(void); // get the temperature from the LM35

void initLCD(void); // initialise the LCD
void line(u8 row, const char *text); // print text on a selected row
void display(void); // update the LCD readings
void two(char *text, u8 value); // display a number using two digits
void showTime(char *text); // get the time from the RTC
u8 save(u8 value); // save the temperature in the EEPROM
void restore(void); // get the saved temperature back

u32 now(void); // get the elapsed time in milliseconds
void waitUs(uint16_t n); // create a short delay in microseconds
void logLine(const char *text); // send a message to the Serial Monitor
char serialCommand(void); // receive commands from the computer

u8 start(u8 address, u8 repeat); // start I2C communication
u8 put(u8 data); // send one byte
u8 finish(u8 ok); // end I2C communication
u8 readBytes(u8 address, u8 offset, u8 *data, u8 count); // read data from an I2C device

#ifdef __cplusplus
}
#endif