# Detailed Design Document

| Information | Details |
|-------------|---------|
| Project Name | Automotive AC Control Panel |
| Group Members | Yassin Fadel, Adam Hussein, Yehia Raafat |
| Date | 16/12/2026 |

## Introduction

This project is an automotive AC control panel using an Arduino Uno.
It measures the current temperature and allows the user to control
the fan direction and set the required temperature using a keypad.

### Purpose

The aim is to control the fan manually or automatically depending
on the difference between the current and required temperatures.

### Scope

- Measure temperature using the LM35.
- Set the required temperature using a 4×4 keypad.
- Control the motor using the L298N.
- Display the temperature, motor status and time on the LCD.
- Save the required temperature using the EEPROM.

## Architectural Overview

The ATmega328P receives inputs from the keypad and temperature
sensor and controls the motor and LCD. The RTC, LCD and EEPROM
communicate through I2C.

```plantuml
@startuml

rectangle "AC Control Panel" {

    rectangle "Application" #Orange {
        rectangle "Main Program"
        rectangle "Temperature Control"
    }

    rectangle "Drivers" #LightGreen {
        rectangle "LCD"
        rectangle "Keypad"
        rectangle "Motor"
        rectangle "LM35"
        rectangle "EEPROM"
        rectangle "RTC"
    }

    rectangle "Microcontroller" #LightBlue {
        rectangle "ADC"
        rectangle "I2C"
        rectangle "UART"
        rectangle "Timer"
        rectangle "Digital I/O"
    }
}

@enduml
```

### Assumptions & Constraints

- The microcontroller operates at 16 MHz.
- The temperature setting ranges from 16°C to 40°C.
- The default temperature is 24°C.
- The motor runs at a fixed speed.
- A 3-second delay is used before reversing the motor.

## Functional Description

The LM35 measures the current temperature. The user enters the
required temperature using the keypad, which is then saved in
the EEPROM.

In automatic mode, the motor rotates forward when the temperature
is at least 1°C above the required value and reverses when it is
at least 1°C below it. The motor stops when the target is reached.

The LCD displays the current temperature, required temperature,
motor status and time.

### Keypad Functions

| Key | Function |
|-----|----------|
| 1 | Forward |
| 2 | Reverse |
| 3 | Automatic mode |
| 0 | Stop |
| * | Set or cancel temperature |
| # | Confirm and save |

### System Flowchart

```plantuml
@startuml

start
:Initialise system;
:Read saved temperature;

repeat
:Read keypad;
:Read temperature;

if (Automatic mode?) then (Yes)
    :Compare temperature with target;
    :Select forward, reverse or stop;
else (No)
    :Follow manual command;
endif

:Check reversal delay;
:Control motor;
:Update LCD;

repeat while (System running?) is (Yes)
stop

@enduml
```

## Implementation of the Module

The program is written in native C using the ATmega328P registers.

App_Init() initialises the hardware and App_Run() runs continuously
inside the main loop.

The ADC reads the temperature, Timer1 handles timing, and UART
is used to monitor the system during testing.

## Integration and Configuration

### Static Files

| File Name | Contents |
|-----------|----------|
| code.ino | Main program |
| App.c | System initialisation and execution |
| Control.c | Temperature and mode control |
| Motor.c | Motor direction |
| Keypad.c | Keypad scanning |
| Lcd.c | LCD display |
| Sensors.c | LM35 and RTC readings |
| Memory.c | EEPROM storage |
| I2c.c | I2C communication |
| Timer.c | Timing and delays |
| Uart.c | Serial communication |
| Config.h | Shared settings and declarations |

### Include Structure

All source files include Config.h to access the shared variables,
settings and function declarations.

```plantuml
@startuml

[code.ino] ..> [Config.h]
[App.c] ..> [Config.h]
[Control.c] ..> [Config.h]
[Motor.c] ..> [Config.h]
[Keypad.c] ..> [Config.h]
[Lcd.c] ..> [Config.h]
[Sensors.c] ..> [Config.h]
[Memory.c] ..> [Config.h]
[I2c.c] ..> [Config.h]
[Timer.c] ..> [Config.h]
[Uart.c] ..> [Config.h]

@enduml
```

### Configuration

| Name | Value | Description |
|------|-------|-------------|
| DEAD_MS | 3000 | Reversal delay (ms) |
| VREF_MV | 5000 | ADC reference (mV) |
| MIN_TEMP | 16 | Minimum temperature |
| MAX_TEMP | 40 | Maximum temperature |
| LCD_ADDR | 0x27 | LCD address |
| EE_ADDR | 0x50 | EEPROM address |
| EE_OFFSET | 0x70 | Storage location |
| RTC_ADDR | 0x68 | RTC address |

### Pin Connections

| Component | Arduino Pins |
|-----------|--------------|
| Keypad Rows | D12, D8, D7, D6 |
| Keypad Columns | D5, D4, D3, D2 |
| LM35 | A0 |
| L298N ENA | D9 |
| L298N IN1 | D11 |
| L298N IN2 | D10 |
| LCD, RTC and EEPROM SDA | A4 |
| LCD, RTC and EEPROM SCL | A5 |