#include "Config.h" // shared variables and settings

u8 mode = OFF, motor = OFF, target = 24; // start with motor off and default temperature 24 C
u8 editing, digits, entry, invalidEntry, saveError, waitSeconds;
int temp = -1; // no valid temperature reading yet

static void confirmTarget(void) // check the temperature entered by the user
{
    invalidEntry = entry < MIN_TEMP || entry > MAX_TEMP; // check if temperature is outside 16 to 40 C

    if (!invalidEntry) { // continue if the temperature is valid

        target = entry; // make the entered number our new target
        saveError = !save(target); // save in EEPROM and check if saving failed

        logLine(saveError ? "EEPROM save failed" : "EEPROM verified"); // show saving result

        editing = 0; // exit temperature setting mode
    }

    entry = digits = 0; // clear the previous number for the next entry
}

static void addDigit(char key) // enter the temperature one digit at a time
{
    if (key < '0' || key > '9' || digits >= 2) return; // only accept numbers and maximum two digits

    entry = 10 * entry + (key - '0'); // pressing 2 then 6 gives 2 x 10 + 6 = 26

    digits++; // increase the number of entered digits
    invalidEntry = 0; // remove the previous error
}

void keypress(char key) // decide what each keypad button does
{
    if (key == '*') { // press star to enter or cancel temperature setting

        mode = OFF; // stop the motor while entering temperature
        editing = !editing; // switch between editing and normal mode
        entry = digits = invalidEntry = 0; // clear old inputs

    } else if (!editing) { // normal motor control

        if (key >= '0' && key <= '3') mode = key - '0'; // 0 stop, 1 forward, 2 reverse, 3 automatic

    } else if (key == '#') { // confirm the entered temperature

        confirmTarget(); // check and save the temperature

    } else {

        addDigit(key); // add the pressed number
    }
}

static u8 requestedDirection(void) // decide the required motor direction
{
    if (mode != AUTO) return mode; // in manual mode follow the user's command

    if (temp < 0) return OFF; // stop in automatic mode if the sensor reading is invalid

    int difference = temp - target * 10; // multiply by 10 because 26 C is stored as 260

    if (difference >= 10) return FWD; // temperature is at least 1 C above target

    if (difference <= -10) return REV; // temperature is at least 1 C below target

    if (motor == FWD && difference > 0) return FWD; // continue forward until reaching target

    if (motor == REV && difference < 0) return REV; // continue reverse until reaching target

    return OFF; // stop when no movement is required
}

static u8 lastDirection; // remember the previous direction
static u32 stopped; // store the time when the motor stopped

static void stopMotor(u32 ms)
{
    lastDirection = motor; // save the direction before stopping
    stopped = ms; // record the stopping time
    motor = OFF; // update the motor state
    drive(OFF); // switch off the H bridge output
}

static u8 reversalWait(u32 ms, u8 wanted) // calculate the remaining delay
{
    u32 elapsed = ms - stopped; // calculate how long the motor has been off

    if (elapsed >= DEAD_MS) lastDirection = OFF; // after 3 seconds either direction is allowed

    if (wanted == OFF || lastDirection == OFF || wanted == lastDirection) return 0; // no delay needed

    return (DEAD_MS - elapsed + 999) / 1000; // convert remaining milliseconds to seconds and round up
}

void control(u32 ms) // main motor control function
{
    u8 wanted = requestedDirection(); // get the required direction

    if (motor != OFF && motor != wanted) stopMotor(ms); // stop before changing direction

    waitSeconds = reversalWait(ms, wanted); // check the delay without freezing the keypad

    if (wanted == OFF || wanted == motor || waitSeconds) return; // wait if we cannot start yet

    motor = wanted; // update the motor state
    drive(motor); // send the new direction to the H bridge
}