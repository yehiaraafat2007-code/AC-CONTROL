*** Settings ***
Documentation    Automotive AC panel tests using the project's C files and simulated Uno hardware.
...              Run from the project folder with python -m robot test/assignment_test_cases.robot
Library          Process
Library          OperatingSystem
Suite Setup      Prepare Panel


*** Variables ***
${CODE}    ${CURDIR}/../code
${EXE}     ${CURDIR}/panel_test_runner.exe
${CC}      gcc
${BUNDLED}    ${False}

*** Test Cases ***
Test Case 1: Blank EEPROM
    [Documentation]    Start at 24 C with the fan off when memory is empty.
    # Arrange
    ${memory}=    Set Variable    blank
    # Act
    ${log}=    Run Panel    ${memory}
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=24 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    Default 24 C
    Should Contain    ${log}    T 26.0C S 24C

Test Case 2: Saved Temperature
    [Documentation]    Load 28 C at startup and keep the motor off.
    # Arrange
    ${memory}=    Set Variable    28
    # Act
    ${log}=    Run Panel    ${memory}
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=28 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    EEPROM target restored

Test Case 3: Forward
    [Documentation]    Press 1 and check the forward output pins and LCD.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:1
    # Assert
    Should End With    ${log}    motor=1 mode=1 target=26 edit=0 invalid=0 wait=0 pins=2A writes=0 error=0 temp=260
    Should Contain    ${log}    Motor command: FORWARD
    Should Contain    ${log}    FWD

Test Case 4: Reverse
    [Documentation]    Press 2 and check the reverse output pins and LCD.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:2
    # Assert
    Should End With    ${log}    motor=2 mode=2 target=26 edit=0 invalid=0 wait=0 pins=26 writes=0 error=0 temp=260
    Should Contain    ${log}    Motor command: REVERSE
    Should Contain    ${log}    REV

Test Case 5: Stop
    [Documentation]    Press 0 while the fan is running.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:10
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    Motor command: FORWARD

Test Case 6: Direction Change
    [Documentation]    Keep the motor off for 3000 ms before reversing.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:12    check    ms:2999    check    ms:1
    # Assert
    Should End With    ${log}    motor=2 mode=2 target=26 edit=0 invalid=0 wait=0 pins=26 writes=0 error=0 temp=260
    Should Contain    ${log}    motor=0 mode=2 target=26 edit=0 invalid=0 wait=3 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    motor=0 mode=2 target=26 edit=0 invalid=0 wait=1 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    W03s

Test Case 7: Cancel Entry
    [Documentation]    Press * again to discard a partial setting.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:*3*
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260

Test Case 8: Save 26 C
    [Documentation]    Save 26 C and read it back from simulated EEPROM.
    # Arrange
    ${memory}=    Set Variable    24
    # Act
    ${log}=    Run Panel    ${memory}    keys:*26#    restore
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=0 invalid=0 wait=0 pins=00 writes=1 error=0 temp=260
    Should Contain    ${log}    EEPROM verified
    Should Contain    ${log}    EEPROM target restored

Test Case 9: Reject 15 C
    [Documentation]    Keep the old target and prompt for a retry.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:*15#
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=1 invalid=1 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    Retry 16-40 + #

Test Case 10: Reject 41 C
    [Documentation]    Keep the old target and prompt for a retry.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:*41#
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=1 invalid=1 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    Retry 16-40 + #

Test Case 11: Cooling Until Target
    [Documentation]    Continue inside the one degree band and stop at the target.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:3    temp:270    ms:500    temp:265    ms:500    check    temp:260    ms:500
    # Assert
    Should End With    ${log}    motor=0 mode=3 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    motor=1 mode=3 target=26 edit=0 invalid=0 wait=0 pins=2A writes=0 error=0 temp=265

Test Case 12: Heating Until Target
    [Documentation]    Continue inside the one degree band and stop at the target.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:3    temp:250    ms:500    temp:255    ms:500    check    temp:260    ms:500
    # Assert
    Should End With    ${log}    motor=0 mode=3 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    motor=2 mode=3 target=26 edit=0 invalid=0 wait=0 pins=26 writes=0 error=0 temp=255

Test Case 13: Sensor Failure
    [Documentation]    An invalid measurement in auto mode should stop the fan and show ERR.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    keys:3    temp:270    ms:500    check    temp:-1    ms:500
    # Assert
    Should End With    ${log}    motor=0 mode=3 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=-1
    Should Contain    ${log}    motor=1 mode=3 target=26 edit=0 invalid=0 wait=0 pins=2A writes=0 error=0 temp=270
    Should Contain    ${log}    ERR
    Should Contain    ${log}    T --.-C

Test Case 14: Serial Commands
    [Documentation]    Check the application response to decoded F, R and S commands.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    serial:F    check    serial:R    ms:3000    check    serial:S
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    motor=1 mode=1 target=26 edit=0 invalid=0 wait=0 pins=2A writes=0 error=0 temp=260
    Should Contain    ${log}    motor=2 mode=2 target=26 edit=0 invalid=0 wait=0 pins=26 writes=0 error=0 temp=260

Test Case 15: Clock Display
    [Documentation]    Convert 9:34 PM to 24 hour time on the next LCD refresh.
    # Arrange
    ${memory}=    Set Variable    26
    # Act
    ${log}=    Run Panel    ${memory}    pm    ms:1000
    # Assert
    Should End With    ${log}    motor=0 mode=0 target=26 edit=0 invalid=0 wait=0 pins=00 writes=0 error=0 temp=260
    Should Contain    ${log}    21:34

*** Keywords ***
Prepare Panel
    IF    ${BUNDLED}
        File Should Exist    ${EXE}
        RETURN
    END
    ${result}=    Run Process    ${CC}    -std\=c99    -DF_CPU\=16000000UL
    ...    -I${CURDIR}    -I${CODE}    ${CURDIR}/panel_test.c
    ...    ${CODE}/App.c    ${CODE}/Control.c    ${CODE}/Motor.c
    ...    ${CODE}/Memory.c    ${CODE}/Lcd.c    -o    ${EXE}
    Should Be Equal As Integers    ${result.rc}    0    ${result.stderr}

Run Panel
    [Documentation]    Start a fresh process. Temperatures are in tenths of a degree and ms advances simulated time.
    [Arguments]    ${memory}    @{actions}
    ${result}=    Run Process    ${EXE}    ${memory}    @{actions}    timeout=5s    on_timeout=kill
    Should Be Equal As Integers    ${result.rc}    0    ${result.stderr}
    RETURN    ${result.stdout}
