# Automotive AC Control Panel

## Group Members

- Yassin Fadel
- Adam Hussein
- Yehia Raafat

## 1. Introduction

We designed an automotive AC control panel using an Arduino Uno.

The system measures the temperature using an LM35 sensor and allows
the user to control the fan manually or automatically using a keypad.

The LCD displays the current temperature, selected temperature,
motor direction and time. The EEPROM saves the selected temperature
even when the system is turned off.

## 2. Project Code

[GitHub Repository](https://github.com/yehiaraafat2007-code/AC-CONTROL)

| File | Description |
|------|-------------|
| [code.ino](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/code.ino) | Main program |
| [App.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/App.c) | System initialisation and execution |
| [Config.h](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Config.h) | Pin configurations and definitions |
| [Control.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Control.c) | Manual and automatic control |
| [I2c-3.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/I2c-3.c) | I2C communication |
| [Keypad.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Keypad.c) | Reading keypad inputs |
| [Lcd.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Lcd.c) | Displaying system information |
| [Memory.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Memory.c) | Reading and writing EEPROM |
| [Motor.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Motor.c) | Motor direction control |
| [Sensors.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Sensors.c) | Temperature and time readings |
| [Timer.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Timer.c) | Timing and delays |
| [Uart-2.c](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/Uart-2.c) | Serial communication |

## 3. System Operation

| Keypad Button | Function |
|---------------|----------|
| 1 | Forward rotation |
| 2 | Reverse rotation |
| 3 | Automatic mode |
| 0 | Stop motor |
| * | Enter temperature |
| # | Save temperature |

The user can select a temperature between 16°C and 40°C.

For example, pressing `*26#` saves the target temperature as 26°C.

## 4. Test Cases

We created 15 test cases using Robot Framework to check the
different functions of the system.

[View Test Cases](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/AC_15_Tests_norport.robot)

## 5. Bill of Materials

The BOM includes the components used in the project and their costs.
An optimised BOM was also created to reduce the overall cost.

- [Original BOM](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/bom%203.csv)
- [Optimised BOM](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/optimized_bom%203.csv)

## 6. Video Demonstration

The video shows the working prototype and its different operating modes.

[Watch Project Demonstration](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/ac_control_compressed.mp4)

## 7. System Design

The design file explains the system structure, components,
pin connections and operating logic.

[View Design File](https://github.com/yehiaraafat2007-code/AC-CONTROL/blob/main/design.md)