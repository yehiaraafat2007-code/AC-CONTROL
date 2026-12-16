#include "Config.h" // shared settings and device addresses
#include <avr/io.h> // access the I2C hardware registers

static u8 transfer(u8 flags, u8 expected) // perform one step of I2C communication
{
    TWCR = 0x84 | flags; // enable I2C and start the required operation

    uint16_t limit = 12000; // limit the number of checks so the program does not get stuck

    while (!(TWCR & 0x80) && --limit) {} // wait for communication to finish or reach the limit

    if (!limit) TWCR = 0; // disable I2C if it takes too long

    return limit && (TWSR & 0xF8) == expected; // check the communication status
}

u8 start(u8 address, u8 repeat) // start communication with the selected device
{
    if (!transfer(0x20, repeat ? 0x10 : 0x08)) return 0; // send start or repeated start

    TWDR = address; // load the device address, last bit selects read or write

    return transfer(0, (address & 1) ? 0x40 : 0x18); // check if the device responded
}

u8 put(u8 data) // send one byte to the device
{
    TWDR = data; // put the byte in the I2C data register

    return transfer(0, 0x28); // 0x28 means the device accepted the byte
}

u8 finish(u8 ok) // end I2C communication
{
    TWCR = 0x94; // send the stop condition

    uint16_t limit = 12000; // prevent waiting forever

    while ((TWCR & 16) && --limit) {} // wait until the stop condition finishes

    if (!limit) TWCR = 0; // disable I2C if the timeout is reached

    return limit && ok; // return 1 if communication was successful
}

u8 readBytes(u8 address, u8 offset, u8 *data, u8 count) // read several bytes from the RTC or EEPROM
{
    u8 ok = start(address << 1, 0) && put(offset) // select the location we want to read
            && start((address << 1) | 1, 1); // restart communication in read mode

    while (ok && count) { // continue while we still have bytes to read

        count--; // reduce the number of remaining bytes

        ok = count ? transfer(0x40, 0x50) : transfer(0, 0x58); // request another byte unless this is the last one

        *data++ = TWDR; // store the received byte and move to the next memory position
    }

    return finish(ok); // end communication and return the result
}