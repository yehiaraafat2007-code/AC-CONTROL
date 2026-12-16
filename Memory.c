#include "Config.h" // EEPROM address and temperature limits

static u8 savedTarget(void) // read the saved temperature
{
    u8 data[2]; // first byte stores the value and second byte checks it

    saveError = !readBytes(EE_ADDR, EE_OFFSET, data, 2); // read two bytes from EEPROM

    if (saveError || data[0] + data[1] != 255) return 0; // both bytes should add up to 255

    if (data[0] < 128 + MIN_TEMP || data[0] > 128 + MAX_TEMP) return 0; // check if the saved temperature is valid

    return data[0] - 128; // subtract 128 to get the original temperature
}

void restore(void) // restore the temperature when the Arduino starts
{
    u8 value = savedTarget(); // get the saved temperature

    if (value) { // check if we found a valid setting

        target = value; // use the saved temperature

        logLine("EEPROM target restored"); // confirm that the reading worked

    } else {

        logLine(saveError ? "EEPROM read error" : "Default 24 C"); // keep the default temperature if no valid setting exists
    }
}

u8 save(u8 value) // save the new temperature
{
    if (savedTarget() == value) return 1; // avoid writing the same temperature again

    if (saveError) return 0; // stop if communication failed

    u8 data = 128 + value; // add 128 so a temperature of 26 becomes 154

    u8 ok = start(EE_ADDR << 1, 0) && put(EE_OFFSET) // select EEPROM and storage location
            && put(data) && put(255 - data); // store 154 and 101 for a temperature of 26 C

    if (!finish(ok)) return 0; // finish communication and check for errors

    waitUs(10000); // give the EEPROM about 10 ms to finish writing

    return savedTarget() == value; // read it again to make sure it saved correctly
}