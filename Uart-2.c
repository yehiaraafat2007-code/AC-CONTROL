#include "Config.h"//config file

#include <avr/io.h>//allows us to access arduino hardware

static void sendChar(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) {}//this functions sends one chara from arduino to computer
    UDR0 = c;//the line before sees buffer empty or not ,0a serial communication,udre0 means postion of transmit is ready
}

void logLine(const char *text)//sending sentences 
{
    while (*text) sendChar(*text++);//sends one chara at a time ,while text means one a chrachter at a time 
    sendChar('\n');//send *text means send current ,moves the pointer to the next char,/means new line
}

char serialCommand(void)//receiving commands
{
    if (!(UCSR0A & 0x80)) return 0;//arduino can continue doing other tasks when the user hasnt entered anything
    char key = UDR0;//read the recevied charachter and stores it in a varaible 
    if (key == 's' || key == 'S') return 'S';//check lower case or upper
    if (key == 'f' || key == 'F') return 'F';// check if user entered f or F
    if (key == 'r' || key == 'R') return 'R';
    return 0;
}