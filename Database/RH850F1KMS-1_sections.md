# RH850F1KMS-1 Sections

Total sections: 46

## 1. 1 Introduction
- start_page: 4

The ‘RH850/F1KM-S1 Starter Kit’ serves as a simple and easy to use platform for evaluating the
features and performance of Renesas Electronics’ 32-bit RH850/F1KM-S1’ microcontroller.
Features:
• Connections for on-chip debugging and flash memory programming
• Access to all microcontroller I/O pins
• User interaction through potentiometer, rotary switch, buttons and LEDs
• Serial interface connections for
− 1x UART/USB
− 1x LIN
− 1x SENT
− 2x CAN-FD
• Multiple power supply options by
− RENESAS E2 On-Chip debugger (5V/200mA)
− Provided 12V DC power supply via DC Jack
This document will describe the functionality provided by the Starter Kit and guide the user
through its operation. For details regarding the operation of the microcontroller refer to the
RH850/F1KM-S1 Hardware User Manual.
Renesas provides a SENT Extension Board “Y-RH850-SENT-EXT-BRD-V2” that comes with a
sample software, which receives the SENT messages from a ZSSC4161D and gives feedback
via the peripheral LEDs on the starter kit.
Please find below a short overview of the related Documents:
Table 1 Related documents
Description DOC-Number

## 2. 2 Cautions
- start_page: 5

Special care must be taken with the high power LEDs
current provided by the debugger is limited to 200mA. Thus, an external power
supply is required in case all functions on the Starter Kit are used to full extend.

## 3. 3 Quick Start Information
- start_page: 6

(no content)

## 4. 3.1 Connector and jumper overview
- start_page: 6

(no content)

## 5. 3.1.1 Microcontroller assembled and Port Pin Interfaces
- start_page: 6

On the RH850/F1KM-S1 Starter Kit the following device is assembled:
R7F701684
As external clock supply of the microcontroller, a 16MHz crystal is mounted.
Each microcontroller I/O pin is connected to a pin header interface. The pin header interfaces
allow easy probing of I/O pins and provide the ability to selectively connect the I/O pins to power,
ground or other signals. Table 2 and Table 3 are showing the assignment of the pin header
interface.
Table 2 J3 – J4 – Signal Assignment
J3 J4
Pin Function Pin Pin Function Pin
P10_3 P10_4 2 AP0_13 AP0_12 2
Table 3 J7 – J8 – Signal Assignment
J7 J8
Pin Function Pin Pin Function Pin
P9_6 P10_6 2 JP0_5 JP0_4 2
3
P10_7 P10_8 4 3 JP0_3 JP0_2 4
7
P10_11 P10_12 8 7 FLMD0 P0_10 8
9
P10_13 P10_14 10 9 P0_9 P0_8 10
11
P11_1 P11_2 12 11 P0_7 P8_3 12
13
P11_3 P11_4 14 13 P8_4 P8_5 14
15
P11_5 P11_6 16 15 P8_6 P8_7 16
19
P10-1 P10_2 20 19 AP0_15 AP0_14 20
Table 4. Jumper / Connector Settings Overview
Jumper Description Settin
g
Note
FB J1
RGB LED Connector
LED16
J2
Blue LED Circle to MCU
connector
ENC J5 Encoder to MCU connector 1 – 2 a: Encoder input 0 ↔ P10_9
PWM J6
PWM output to RGB LED
connector
J9 Interrupt Button to MCU
connector
J10
LED
Indication LED to MCU
Connector
J11 Potentiometer to MCU
Connector
J12 MCU power distribution 1 – 2 REG: REGVCC supply
J14
UART
UART to USB connector 1 – 2 UART/USB TX ↔ P0_2
J15 LIN Transceiver to MCU
connector
J19 SENT interface connector 1 – 2 SENT RX ↔ P9_0
J20
CAN0/1 transceiver TX/RX to
MCU connector
Note: Default jumper setting (Power Supply by E2 Debugger) is indicated by bold font.
J21
Digital LPS input to MCU
connector
DIN ↔ P8_3
J22
VBAT selector

## 6. 3.3 Board Overview RH850/F1KM-S1 [Y-ASK-RH850F1KM-S1-V3]
- start_page: 10

The RH850/F1KM-S1 Version of the V3 Starter Kit (without Motor Control Part equipped) is
shown in the figure below.
Figure 1. Starter Kit V3 top view RH850/F1KM-S1 without MC

## 7. 4 Starter Kit Hardware
- start_page: 11

(no content)

## 8. 4.1 Starter Kit functions
- start_page: 11

(no content)

## 9. 4.1.1 RH850/F1KM-S1 Starter Kit
- start_page: 11

Figure 2. Functional overview

## 10. 4.2 Functional Areas
- start_page: 12

The functional areas provide various circuits and components useful for interacting with the
microcontroller’s I/O:
Shared LIN and SENT Area Reset and Interrupt
Pushbuttons
Potentiometer
Debug Connector Mikrocontroller Area Power Supply
Area
Indicator LEDs
UART/USB Area
Analog and digital
input area (LPS)
Rotary Encoder with
RGB LED and push
button
Motor Control Area -
Not equipped!
Display Area DC Jack
General purpose LEDs
Figure 3. Functional Areas

## 11. 4.2.1 Power Supply
- start_page: 13

(no content)

## 12. 4.2.1.1 Power supply configuration
- start_page: 13

The Starter Kit provides two options for powering the board’s integrated circuits. It is possible to
supply the Starter Kit by using the E2 Debugger or by connecting the provided external 12 Volt
power supply to the DC Jack.
With the default jumper setting (see Table 5) the Starter Kit is configured to be power supplied by
the E2 Debugger.
The operation of the LIN interface is only possible by using the provided external 12 Volt power
supply.
When the board is supplied by the E2-Debugger, use the following jumper setting:
Table 5 Jumper setting for power supply by E2-Debugger
Jumper Description Setting Note
J22 VBAT selector 1-2, 12V – 12V_IN open
2-3, 5V – 12V_IN closed
When the board is supplied via the DC Jack, please choose the following jumper settings:
Table 6. Jumper setting for power supply over DC Jack
Jumper Description Setting Note
J22 VBAT selector 1-2, 12V – 12V_IN closed
2-3, 5V – 12V_IN open
The power supply area includes a DC Jack type connector for providing external power supply to
the Starter Kit and its components. The external supply is reversibly protected against
overvoltage. Nevertheless, please always observe the right polarity and voltage.
Table 7. Power supply connector specification
Connector Description Input Voltage
Range
DC Jack* DC Power Jack ID=2.0mm, center positive +10V to +15V

## 13. 4.2.1.2 Power supply measurement
- start_page: 13

The current which is consumed by MCU can be measured by using J12. Please find below a
description of the jumper.
RH850/F1KM-S1:
Table 8. RH850/F1KM-S1 MCU power measurement
Jumper Description Pins Note
J12 MCU power
measurement
1-2 REGVCC power supply (5 V)
3-4 EVCC, AV0REF power supply (5 V)

## 14. 4.2.2 LEDs
- start_page: 14

(no content)

## 15. 4.2.2.1 RGB LED
- start_page: 14

A RGB LED is provided to allow visual observation of microcontroller output port state and to
show the functionality of the PWM Diagnostic Macro. The RGB LED, which is part of the Rotary
Encoder, is driven by three N-channel transistors. Feedback for each RGB LED channel is
connected to the A/D converter of the microcontroller to evaluate the LED drive state. The LED
PWM signals are active high.
Please use the following jumper configuration to activate the full RGB LED functionality:
Table 9. White RGB Signals Configuration
Jumper Description Setting Note
J1
RGB LED
Connector
1-2 R_PWM feedback ↔ AP0_5
3-4 G_PWM feedback ↔ AP0_6
5-6 B_PWM feedback ↔ AP0_7
J6
PWM output to
RGB LED
connector
1-2 R_PWM signal ↔ P11_7
3-4 G_PWM signal ↔ P11_6
5-6 B_PWM signal ↔ P11_5

## 16. 4.2.2.2 Green Indicator LEDs
- start_page: 14

Two green low power LEDs (LED1 and LED2) are provided to allow visual observation of
microcontroller output port states. The LED signals are active high.
Table 10. Green Indicator LED Signals
Jumper Setting LED Device Port
J10 1-2 LED18 P0_14
3-4 LED17 P8_5

## 17. 4.2.2.3 Blue Power Supply LEDs
- start_page: 15

The three indicator LEDs are showing which power supply voltages are available:
Table 11. Power Indicator LEDs
Name on board Signal Name Meaning
D16 VDD_12V Microcontroller area powered by DC Jack
D17 VDD_5V Microcontroller area powered by E2

## 18. 4.2.2.4 Blue LED Circle
- start_page: 15

Sixteen blue LEDs are driven by the TLC5925, which can be controlled by the SPI command to
change the output states.
Table 12. Blue LED Circle Signals
Jumper Setting Signal Device Port
J2 1-2 LAT P8_10
3-4 BLNK P8_11
5-6 MCLK P11_3
7-8 MOSI P11_2
9-10 MISO P11_4

## 19. 4.2.3 Digital Inputs for Low Power Sampler (LPS)
- start_page: 15

Eight digital input signals, which are generated by a DIP switch array (S3), are provided to trigger
the microcontroller’s Low Power Sampler. The input signals are connected to the microcontroller
via 8 to 1 Multiplexer (IC4). When the DIP switches (S3) are changed during low power mode
(DeepSTOP mode), the microcontroller will wake up.
Please use the following jumper configuration to connect the DIP Switch and multiplexer to the
microcontroller
Table 13. LPS Jumper Configuration
Jumper Description Setting Note
J21 Digital LPS input
to MCU
connector

## 20. 4.2.4 Pushbutton Switches
- start_page: 16

Two pushbutton switches (S1and S2) are provided to allow the switching of microcontroller input
port states. Those switches are active low and normally open.
Table 14. Pushbutton Switch Signals
Switch Device signal Active Level Inactive State
S1 P8_2 (INTP6) low open
S2 RESET low open
Please use the following jumper configuration to connect the interrupt pushbutton switch (S1) to
the microcontroller.
Table 15. Interrupt Pushbutton Jumper Configuration
Jumper Description Setting Note
J9 Interrupt pushbutton to MCU connector 1-2 Button ↔ P8_2
Additionally, a pushbutton is provided with the Rotary Encoder. For details, please refer to “Rotary Encoder
with Pushbutton”.

## 21. 4.2.5 Analog Input - Potentiometer
- start_page: 16

A potentiometer (POT1) is provided to generate an analog voltage, which can be delivered to the
microcontroller’s analog input pins.
By turning the potentiometer POT1, a voltage derived from the MCU output signal APO (P0_1)
can be adjusted. The APO signal can be controlled by the Low Power Sampler (LPS) macro. If
the LPS macro is not used, APO has to be set to high manually (use P0_1 as general purpose
digital output).
Table 16. Analog Input Signal
Potentiometer Analog Input MCU
POT1 AP0_4
Please use the following jumper configuration to connect the potentiometers to the
microcontroller:
Table 17. Potentiometer Jumper Configuration
Jumper Description Setting Note
J11 Potentiometer to MCU Connector 1-2 POT1 ↔ AP0_4
3-4 POT1 supply ↔ APO

## 22. 4.2.6 Rotary Encoder with Pushbutton Switch
- start_page: 17

An incremental Rotary Encoder (ENC1) is provided on the starter kit. The outputs ENC1_a and
ENC1_b of the Rotary Encoder can be connected to the microcontroller internal encoder timer via
jumpers. In addition, the Rotary Encoder (ENC1) incorporates a pushbutton switch ENC1_Switch,
which can also be connected to a pin of the microcontroller via jumper. The switch is active low
and normally open.
Table 18. Encoder Jumper Configuration
Jumper Description Setting Note
J5 Encoder to MCU connector 1-2 P10_9 ↔ ENC1_a
3-4 P10_10 ↔ ENC1_b
5-6 P0_13 ↔ ENC1_Switch

## 23. 4.2.7 Serial Communication Interfaces
- start_page: 17

(no content)

## 24. 4.2.7.1 SENT and LIN
- start_page: 17

Local Interconnect Network (LIN) transceiver (IC5) is supplied to provide a LIN interface. The
transceiver can be connected to the microcontroller’s LIN macro (RLIN21).
The DB9 connector CN5 is shared between the board’s LIN and SENT interface. Renesas
provides a SENT Extension Board “Y-RH850-SENT-EXT-BRD-V2” that can be connected to the
DB9 connector and comes with a sample software, which receives the SENT messages from an
Renesas ZSSC4161D.
Please close the following jumpers to connect the LIN transceiver to the microcontroller:
Table 19. LIN Transceiver Jumper Configuration
Jumper Description Setting Note
J15 LIN Transceiver to MCU connector 1-2 LIN RX ↔ P0_7
3-4 LIN TX ↔ P0_8
Please close the following jumpers to connect the SENT interface to the microcontroller:
Table 20. SENT Jumper Configuration
Jumper Description Setting Note
J19 SENT interface connector 1-2 SENT SPCO ↔ P9_1
3-4 SENT RX ↔ P9_0
5-6 SENT PROG ↔ AP0_14
The serial interfaces are connected to the DB9 connector CN5 via DIP switch S5.
Only one interface can be used at a time. Please see the configuration for LIN in Table 21 and for
SENT in Table 22.
Table 21. Switch S5 configuration for LIN
Switch Configuration Signal DB9 pin (CN5)
S5
Table 22. Switch S5 configuration for SENT
Switch Configuration Signal DB9 pin (CN5)
S5
(SENT_SPCO)
8
*Caution: If you want to connect your own sensor board, make sure not to exceed the maximum output
current of the Port AP0_14! If you do, please don’t use AP0_14 but turn on the 5th switch of the S5 dip
switch.
Note: Please ensure that only one interface is configured for operation at the same
time (either LIN or SENT) by using DIP switch S5.

## 25. 4.2.7.2 UART/USB Interface
- start_page: 18

UART TO USB transceiver (U1) is supplied to provide a serial interface. The transceiver can be
connected to the microcontroller’s UART macro (RLIN30).
Please close the following jumpers to connect the UART/USB transceiver to the microcontroller:
Table 23. UART/USB Transceiver Jumper Configuration
Jumper Description Setting Note
J14 UART to USB connector 1-2 UART/USB TX ↔ P0_2
3-4 UART/USB RX ↔ P0_3
5-6 UART/USB EN ↔ AP0_9

## 26. 4.2.7.3 CAN Interfaces
- start_page: 18

Controller Area Network (CAN) transceivers (IC6 and IC8) are supplied to provide two CAN bus
interfaces. Each transceiver can be connected to one of the microcontroller’s CAN interfaces
(CAN1, CAN4). The CAN bus interfaces are connected to the DB9 connectors CN6 and CN8.
The CAN0/1 transceiver is enabled by default and able to transmit and receive data via the CANH
and CANL bus lines. This receive-only mode can be used to test the connection of the bus
medium. In silent mode it can still receive data from the bus, but the transmitter is disabled and
therefore no data can be sent to the CAN bus. DIP switch S4 provides additional CAN bus
interface configuration options including the ability to selectively interconnect CAN bus interfaces
on-board.
The CAN transceiver support CAN and CAN-FD communication.
Please close the following jumpers to connect the CAN0 transceiver (IC6) and CAN1 transceiver
(IC8) to the microcontroller:
Table 24. CAN0 and CAN1 Transceiver Jumper Configuration
Jumper Description Setting Note
J20
(optional)
CAN0 transceiver TX/RX to MCU
connector
CAN1 transceiver TX/RX to MCU
connector
The on-board CAN bus and the terminal resistors of each CAN channel can be activated by DIP
switch S4.
Table 25. DIP Switch S4 - CAN Interfaces Signals
Transceiver CAN channel Switch Note
IC6 CAN0 1 Enable termination resistor
IC8 CAN1 2 Enable termination resistor
All All 3 Connect to on-board CAN bus

## 27. 4.2.8 On-chip Debug and Flash Programming Connector
- start_page: 19

Connector CN1 is provided to allow the connection of microcontroller debug and flash
programming tools. Connector CN1 is a 14 pin, 0.1” pin pitch connector. The pinout of this
connector supports the Renesas E2 On-chip debug emulator and the Renesas PG-FP6 Flash
Programmer. For more information about the E2, please see Chapter 5.1 E2 On-Chip Debug
Emulator [RTE0T00020KCE00000R]. For more information about the PG-FP6, please see
Chapter 5.2 PG-FP6 Programmer [RTE0T00001FWREA000R]

## 28. 4.2.9 OLED Board (optional)
- start_page: 20

The Starter Kit offers a pin header to optionally connect an external display to the board. For
example, following OLED Display is compatible to the connector:
https://www.adafruit.com/product/326
Table 26. OLED header (optional)
Connector PCB Display

## 29. 5 Development tools
- start_page: 21

(no content)

## 30. 5.1 E2 On-Chip Debug Emulator [RTE0T00020KCE00000R]
- start_page: 21

The E2 On-Chip Debug Emulator is a powerful debugging tool with flash programming functions
which supports various Renesas microcontrollers.
Updates and User Manuals for this tool can be found on the Renesas website:
http://www.renesas.com/e2

## 31. 5.2 PG-FP6 Programmer [RTE0T00001FWREA000R]
- start_page: 21

The PG-FP6 Programmer is an easy to use and fast Flash Programmer, which supports various
Renesas microcontrollers.
Updates and User Manuals for this tool can be found on the Renesas website:
http://www.renesas.com/pg-fp6

## 32. 5.3 Development Software
- start_page: 21

The following development software tools are included in the Starter Kit package:
• Green Hills MULTI IDE (90 days evaluation version)
• IAR Embedded Workbench for Renesas RH850 (128KB Kickstart version)
• iSYSTEM winIDEA with E2 support
• CS+ integrated development environment (Evaluation Version via download)
• Renesas Flash Programmer (RFP)
• Renesas Smart Configurator (SC)
More information about the usage of these software tools is shown in the Quick Start Guide which
is also part of the Starter Kit package.
The included demo software provides the following functions:
• Basic MCU Initialization
• PWM Generation for user LEDs and RGB LEDs
• PWM Diagnostic Function for RGB LEDs
• A/D-Converter for PWM-Diagnostics and Potentiometers
• Standby modes including Low Power Sampler (LPS)
• Push-Button Function
• Encoder Function
• CAN Frame Transmission
• LIN Frame Transmission
• UART/USB Transmission
• SENT Transmission
• SPI Transmission
• Operating System Timer
• Timer Array Unit J
• Timer Array Unit B

## 33. 6.1 Framework Description
- start_page: 22

Renesas provides a software framework with its Starter Kits, so that the customer can easily
access and use the modules of the controller. The Starter Kits are equipped with a lot of peripheral
devices like encoder, potentiometer, LEDs, optional display, CAN-, LIN- and UART/USB-
transceivers, buttons and. To use these modules, the Starter Kit contains software functions which
allows an easy and fast use.
The framework is divided in 3 layers:
Figure 4. Framework Layers
In the layer peripherals you can find the source code related to the peripherals of the
microcontroller. For example, you can find all related functions for the ports in the r_port.c. Only
the functions defined in this source file should set or read the port registers.
In the modules layer, you can find modules like CAN-FD, which accesses not only the functions
for the RS-CANFD peripheral of the MCU, but also for example the functions of the port
peripheral. It can also contain a not controller specific module like “led”. This module for example
uses functions of the port-, timer- and pwmd peripheral to get the behavior of the led you want.
The highest layer is the app layer which contains the actual application. For example, the sample
application for the Starter Kit uses the lower layer modules to write to the display, turn on some
LEDs and checks the transceivers of the Starter Kit.
It is intended that a higher layer should only access the lower layers and not the other way around.

## 34. 6.2 Sample Software Classic
- start_page: 23

The software contains a test function executed at the start and two run modes.
For live documentation of the RH850 actions connect a USB-Port of your computer via a USB
Cable to the USB connector “J18” of the board.
Note: Use a USB 1.0/2.0 Type A to mini-USB 1.0/2.0 mini-B computer cable and a baud-rate of
Figure 5. Software flow

## 35. 6.3 Start Up Test
- start_page: 24

Once started, the clock will be initialized, and a start-up test is performed. During the test, the
LEDs of the Blue LED Circle will successively be turned on and then turned off in the same
pattern. Simultaneously the RGB LED will sweep through different colors and then turn off.
Afterwards the RGB LED will light up in white for 500ms, as well as the whole Blue LED Circle.
LED1 and LED2 will light during the whole test. The Serial Interfaces CAN, LIN and the RGB LED
PWM feedback signals are checked. The result is printed out in the debugger and via
UART/USB. Also, a Test Picture will be output on the Display. After this the SW continues with
Mode 1.

## 36. 6.4 Mode 1
- start_page: 24

LED1 and LED2 glow in different intensities depending on the potentiometer POT1 position. The
converted analogue value of POT1 is used to update the duty cycle of the PWM module which
drives these LEDs. The LEDs of the Blue LED Circle follow the Rotary Encoder ENC1. By
pressing the Rotary Encoder Pushbutton, the color of the RGB LED is changed.
Startup Test
Mode 2
DeepStop
Mode 1
Device Reset
The load current through each of the RGB LEDs is evaluated by converting feedback/sense
signal into digital values and applying conversion result upper / lower limit check function of ADC
(PWM diagnostic function). In case the measured current is either too high or too low, a fault is
assumed and in turn the PWM of the corresponding LED is switched OFF. By switching to Mode
A short push on pushbutton S1 will switch to Mode 2, holding it pressed for 3s or more will switch
to DeepSTOP mode.
After 30s without user action, the microcontroller will enter
DeepSTOP mode on its own.
Mode 1 is called in a 1ms cycle using the Operating System Timer.

## 37. 6.5 Mode 2
- start_page: 25

LED1 and LED2 blink alternately and the LEDs of the Blue LED Circle run around the Rotary
Encoder in a specific frequency. The frequency is determined by the analogue value of POT1
which is converted to a corresponding Timer Array Unit J interval time. After each interval, the
duty cycle of the LEDs LED1 and LED2 is adjusted to generate the alternatively blinking pattern,
as well as the positions of the Blue LED Circle. The number of blue LEDs which are circling can
be increased/decreased by the Rotary Encoder ENC1.
The load current through each of the RGB LEDs is evaluated by converting feedback/sense
signal into digital values and applying conversion result upper / lower limit check function of ADC
(PWM diagnostic function). In case the measured current is either too high or too low, a fault is
assumed and in turn the PWM of the corresponding LED is switched OFF. By switching to Mode
A short push on pushbutton S1 will switch to mode 1, holding it pressed for 3s or more will switch
to DeepSTOP mode.
After 30s without user action, the microcontroller will enter DeepSTOP mode on its own.
Mode 2 is called in a 1ms cycle using the Operating System Timer.

## 38. 6.6 StandBy
- start_page: 25

Entering standby mode will turn off all unnecessary functions and switch the controller into
DeepSTOP for low power consumption. This is indicated by a 2s interval of LED2 generated by
the Timer Array Unit J.
A wake-up can be performed by a short push the pushbutton S1, the Rotary Encoder Pushbutton,
changing the configuration of the DIP switch S6 or turning potentiometer POT1 more than 25% of
the actual state. DIP switch and POT1 related wake-up events are generated by using the Low
Power Sampler triggered by Timer Array Unit J in a 500ms interval. Performing a wake-up will
resume the last mode the SW was in before standby was entered.

## 39. 7.1 Component placement
- start_page: 27

Figure 6. Component Placement
Note: This component placement is related to the following release version of the PCB:
“D01474754_06_V02”
D9
R4
D8
D1
21
C6
2
1
U2
DP2
R148
Q5 R136
R133
Q4
C38
R93 J17
R117
R89
IC4
T5
R97
R11R8 C9
S3
24
C2
1
2
Y1 R75
R55 GND
1
U4
P0_11
TP4
R34 R40
(P11_0)
R28 C8
INT
C4 J22
R128
9
J18
C21 C73
IC1 R64 R72 C49
1
DP1 DP3
R145 R146
R156
R1 R96
T3
R77
R76
CAN0RX AP0_12AP0_13 5V
R79 C80
R140
AP0_4AP0_5 P0_12
P9_3P9_2 P0_0
C11
5V
C71
R63R3
13
CN5
CN7
5V
GND
GND2
S5
R108IC5
TP1
C50
J19
LED21
R144
R74
C43
C48
C46
TP7
C34
R123
D11
R51
C31
R12U3
R9
R2
R45
C26
C39
R110
D7
D6
R155
S4
LED17
R30
R103
D5
R81 R83
D2
L1
C35
R61
R68
12V
R139
C66
C28
IC3
S2
C41
R130
S1
21
C5
22
2
1
C55
C33
SELDP1
SELDP0
P11_1
21
R27
J1
FC1
EVCC
REG C74
D15
C67
MC
R26
R
R13
b
a
B
D13
C61
C65
IC7
R163
R162
R161
R160
R153
R25
R6
GND3
CN1
VBAT
GND
SENT
TP2
R106
C56
R109
C53
Q7
TP3 R137
+
CN2
CAN1
J15
R102
C64
R138R141
R82
R80
C40
R125
T7
T6
R50
R85
R87
R90
R91
R95
R126
R112
T4
IC8
C76
R52
R5
R33
R56 C10
R43
R37
R47
R107
R101
J16
C68
R113
LED18 R99
GND
C19
R32
R44 R42
R29
C25
C18
R98
R94
T2
CAN0
7
8
R143
C3
R86 R88
D4
R67
J4
R62
R60
22
D3
J13
T1
TP5
C27
R58
R39
C24 P0_13
P8_2 R135
R78
CN6
IC6
R35 P0_3
P0_5
R70
R66
R48R49
RESET
J9
C30
R31
C13
R38
IC2 C17
P10_3
P10_5
C58
R54
R129
INT J11
1
5V
22
J3
U1
POT1LPS
S6
SELDP2
DPO
DIN
J21
P10_7
(P9_6)
P10_13
P10_11
P11_5
P11_3
GND
P10_1
C79R158 D17
C60
10
2
J2 J5 J6
L3
J14
UART
R131R132
R151
MI
MO
C7
LA
B R15
Q1
G Q2R24
G
R
C1
R20
C22
R149
D14
L2
R134
C78R150
Q3
C20
R10
R19
R65
POT1
C12
R16
R18
R118
LIN
R121
C62
R159
LED
R116
TP6 R46
R36R23
R41
J8
CAN1RX
CAN1TX C37 C36
C29
C44
CAN0TX
AP0_6
AP0_8AP0_9
AP0_7 P0_14
P8_10
C45
AP0_0
AP0_2AP0_3
AP0_1 P0_4
P0_6
C47
5V
(P9_5)P9_4
GND P10_4
(P10_15)
U5
12V
12V_IN
R157
APO
P10_9
R57
C32
P11_7
LED16 FB ENC PWM
C70
B
BL R147
GND1
SPCO
LINRX
RoHS Compliant
HALLA
HALLB
HALL_IN
R122
D12
D10
R154
R142
CAN
CAN0RT
C63R120
R124
P8_8
P0_7
JP0_3
R104
R59
R166
R167
C16
C15
C14
C23
C75
J12
C72
R119
LED19LED20
UART USB
PROG!
LINTX
MOTOR ERROR
Q6
C77
GND
HALLC
R71
Release Version:
R127
C51
R111
CN8
INTERCOM
CAN1RT
J20
C54
C59
R105
23
J10
C52
AP0_15
P8_9
AP0_14
5V
P8_4
P8_3
P8_5
(P8_1)
FLMD0
P0_9
P0_10
P0_8
JP0_5 JP0_4
JP0_2
R114
.ItemRevision
R84R100
R69R92
R53
P0_1
P8_11
R73
DISP1
R165
R164
Digital Input
R7
R152
R22
R21
R17
ENC1
C57
R14 2
GND
5V
CN3
P8_6 P8_7
JP0_1 JP0_0
(P8_0)
P9_1
AP0_10AP0_11
P9_0 P0_2
P8_12
J7
Debug 14
www.renesas.com/ASK-RH850F1X
SENT&LIN SENT_RX
P10_8
P10_6
P10_14
P10_12
P11_6
P11_4
P10_2
RH850/F1x 100pin V3 StarterKit
D014754_06_
CN4
P10_10
P10_0
P11_2
12V_IN

## 40. 7.2 Schematics
- start_page: 28

(no content)

## 41. 7.2.1 Y-ASK-RH850F1KM-S1-V3 Schematics (without Motor Control)
- start_page: 28

Figure 7. Schematics
Note: This Schematic is related to the following release version of the PCB: “D01474754_06_V02”
1
1
2
2
3
3
4
4
5
5
6
6
7
7
8
8
9
9
10
10
11
11
12
12
D D
C C
B B
A A
1
Renesas Electronics
Europe GmbH
Arcadiastrasse 10
Germany121.11.2018 16:00:37
Title
Size Number
Date:
Revision
Sheet ofTime:
A1
Y-ASK-RH850F1KM-Sx-V3
1.0
HS
Company
Author
Variant [No Variations]
*
P10_0
P10_1
P10_2
P10_3
P10_4
P10_5
P10_6
P10_7
P10_8
P10_9
P10_10
P10_11
P10_12
P10_13
P10_14
P10_15
P11_0
P11_1
P11_2
P11_3
P11_4
P11_5
P11_6
P11_7
P0_0
P0_1
P0_2
P0_3
P0_4
P0_5
P0_6
P0_7
P0_8
P0_9
P0_10
P0_11
P0_12
P0_13
P0_14
P8_0
P8_1
P8_3
P8_2
P8_4
P8_5
P8_6
P8_7
P8_8
P8_9
P8_10
P8_11
P8_12
JP0_0
JP0_1
JP0_2
JP0_3
JP0_4
JP0_5
AP0_0
AP0_1
AP0_2
AP0_3
AP0_4
AP0_5
AP0_6
AP0_7
AP0_8
AP0_9
AP0_10
AP0_11
AP0_12
AP0_13
AP0_14
AP0_15
P9_0
P9_1
P9_2
P9_3
P9_4
P9_5
MCU
RESET
FLMD0
DCUTDI_FLCS0SI_FLUR0RX
DCUTDO_FLCS0SO_FLUR0TX
DCUTCK_FLCS0SCI
DCUTMS
DCUTRST
DCURDY
DCUTDI_FLCS0SI_FLUR0RX
DCUTDO_FLCS0SO_FLUR0TX
DCUTCK_FLCS0SCI
DCUTMS
DCURDY
DCUTRST
FLMD0
RESET
5K6
R59
1nF
C41
679-2385-1-ND
S2
SPST-NO
VDD_5V
RESET
100K
R58
EVCC
A0VSS
A0VREF
EVCC
GND
EVCC
EVCC
GND
47K
R160
47K
R161
47K
R162
47K
R163
47K
R165
47K
R166
47K
R164
47K
R167
DIGITAL WAKE UP
GND
DPO
0.1uF
C8
0.1uF
C24
0.1uF
C29
0.1uF
C11
0.1uF
C45
10pF
C37
10pF
C36
X1
X2
X1X2
0.1uF
C67
GND
10K
R153
GND
DIN
DIN_C
DIN_B
DIN_AI31 I22 I13 I04
Y 5
Y 6
E7
GND 8
S2 9S1 10S0 11
I712 I613 I514 I415
VCC 16
IC7
CD74HC151
10K
R150
10K
R151
10K
R152
GND
0R55
TCK_FSCI
TRST
TDO_FTXSO
TDI_FSIRX
TMS
TRDY
FLDBG_RESET
FLDBG_FLMD0
GND
GND
VDD_5V
4K7R63
VDD_5V
10K
R3
GND
VDD_5V
1
2
3
4
5
6
7
89
10
11
12
13
14
15
16
S6
DIP Switch, 8 Position
VDD_5V
FLMD1
POT1
APO
10K
R53
S1
SPST-NO
VDD_5V
10nF
C30
390R
R51
LED17
390R
R52
LED18
AD INPUT LED EX INT
GND
10nF
C32
ADCA0I0S
LED and Encoder
GND
39R
R15
1nF
C12
1nF
C20
10K
R27
100R
R13
39R
R14
10K
R7
1.8K
R158
5K6
R157
D16 D17
VDD_5V
POWER
VBATF
VDD_12V
1
3
2
J22
VDD_12V VDD_5V
J21 DIN
DIN_A
DIN_B
DIN_C
DPO
ADCA0I0S
APO
J10 1 2J9
LED1M_LED1
LED2M_LED2
0R72
GND
VDD_5V
10K
R57
GND 5
LIN 6
BAT 7
INH 8
TXD4
RXD1
SLP2
WAKE3
IC5
TJA1020/TJA1021
0.1uF
C53
LIN1
RX1_LIN
TX1_LIN
VBATF
VDD_5V
VBATF VBATF
VBATF
VDD_5V
10K
R102
1nF
C56
LIN MASTER
TX1_LIN
250mW
1K
R106
1KR108
1KR109
USB
TXD_USB
RXD_USB
TP1
TP3
1
2
3
4
5
67
8
9
10
11
12
S5
DIP Switch, 6 Position
GND
GND
PIN26-PIN54 PIN75-PIN100
PIN55-PIN74PIN1-PIN22
TP2
TDI_FSIRX
FLMD1
GND
TRST 10KR64
GND
100RR65
0.1uF
C2
0.1uF
C3
0.1uF
C4
0.1uF
C5
GND GND GND GND
VDD_5V VDD_5V VDD_5V VDD_5V
GND3GND1
L1
74279214
10µF/10V/X5R 10%
C27
10nF/X7R/50V
C28
GND GND
1K
R139
0.1uF
C66
1K
R155
0.1uF
C76
CANTX0
CANRX0
CANTX1
CANRX1
VDD_5V
VDD_5V
CANH
CANL
250mW
120R
R142
250mW
120R
R154
TP4
TP6
CAN
CANTX0
CANRX0
CANTX1
CANRX1
J20
TP5
TP7
3
4
6
5
S4B
DIP Switch, 4 Position
0
R143
0
R159
1
2
8
7
S4A
DIP Switch, 4 Position
VDD_5V
VDD_5V
10K
R140
10K
R156
GNDGND
C74
GND
10nF/50V/X7R
C69 5K23 1%
R147
1K64 1%
R149
GND
GND3 OUT 2VCC1
FC1
NFE31PT222Z1E9L
100nF
C70
GNDGND GND
100nF
C71
VDD_5V
i Net Class
iNet Class
3,3µF/50V Keramik z.B. AVX
C73
GND
Cboot 1
SoftStart2
SYNC3
FB 4ON5 GND6
Vin7
Vswitch 8
U2
LM22670-ADJ
D15
Diode MBRS240LT3G
10µH
L3
WAKEPWRGND
9-15V (+)-
PowerCon 2.1mm
1017873
D14
VDD_12V_IN
VDD_12V
100µF/16V/X5R
C75
GND
100µF/16V/X5R
C72
GND
1
2
3
4
5
6
7
8
9
11
10
CN5
DB9 male
1
2
3
4
5
6
7
8
9
11
10
CN6
DB9 female
1
2
3
4
5
6
7
8
9
11
10
CN8
DB9 female
ACCESSORIES
JumperBag
Rubber Pads 4pc.
TXD1
GND2
RXD4
NSIL5
VCC 3
CANL 6
CANH 7STBY8
IC6
ATA6560
TXD1
GND2
RXD4
NSIL5
VCC 3
CANL 6
CANH 7STBY8
IC8
ATA6560
GND
GND
0.1uF
C17
4
2
1
b
c
a
3
5
ENC1 PEL12T-4225S-S1024
GND 1
SDI2 CLK3
LE4 OUT0 5
OUT1 6
OUT2 7
OUT3 8
OUT4 9
OUT5 10
OUT6 11
OUT7 12
OUT8 13
OUT9 14
OUT10 15
OUT11 16
OUT12 17
OUT13 18
OUT14 19
OUT15 20
OE21
SDO22
R-EXT23
VDD24
IC1
TLC5925IPWRG4
LED1
LED Blue
LED2
LED Blue
LED3
LED Blue
LED4
LED Blue
LED5
LED Blue
LED6
LED Blue
LED7
LED Blue
LED8
LED Blue
LED16
LED Blue
LED15
LED Blue
LED14
LED Blue
LED13
LED Blue
LED12
LED Blue
LED11
LED Blue
LED10
LED Blue
LED9
LED Blue
VDD_5V
VDD_5V
VDD_5V
GND
MOSI
MISO
MCLK
LAT
VDD_5V
BLNK1 2
J2
Q2
PDTC123JT
Q3
PDTC123JT
Q1
PDTC123JT
J1
12
34
56
J5
J6
GND
GNDGND
GND
VDD_5V GND
10K
R18
10K
R16
GND GND
1nF
C21
10K
R1010K
R6
GND GND
1K
R19
1K
R20
VDD_5V
PWM.R
PWM.G
PWM.B
FB.R
FB.G
FB.B
VDD_5V
GND
1nF
C14
10KR21
1nF
C15
10KR17
1nF
C16 10KR22
GND
0.1uF
C7
GND
1µF 16V X7R
C23 0.1uF
C22
GND
VDD_5V
0.1uF
C49
GND
VDD_5V
J11
47R
R26
47R
R24
47R
R25
C68
10µF/10V/X7R
GND
VDD_5V
C33
10µF/10V/X7R
GND
VDD_5V
C77
10µF/10V/X7R
GND
VDD_5V
C78
10µF/10V/X7R
GND
VDD_5V
C79
10µF/10V/X7R
GND
VDD_5V
C1
10µF/10V/X7R
GND
VDD_5V
VDD_5VEVCC
D13
PCB with blue solder resist
P10_31
P10_42
P10_53
P10_154
P11_05
P0_06
P0_17
P0_28
P0_39
EVCC10
P0_411
P0_512
P0_613
P0_1114
P0_1215
P0_1316
P0_1417
EVSS18
P8_219
P8_1020
P8_1121
P8_1222
JP0_523
JP0_424
JP0_325
JP0_226
JP0_127
JP0_028
RESET29
EVCC30
AWOVSS31
AWOVCL32
REGVCC33
X234
X135
FLMD036
P0_1037
P0_938
P0_839
P0_740
EVSS41
P8_042
P8_143
P8_344
P8_445
P8_546
P8_647
P8_748
P8_849
P8_950
A0VSS 51A0VREF 52AP0_15 53AP0_14 54AP0_13 55AP0_12 56AP0_11 57AP0_10 58AP0_9 59AP0_8 60AP0_7 61AP0_6 62AP0_5 63AP0_4 64AP0_3 65AP0_2 66AP0_1 67AP0_0 68P9_0 69P9_1 70P9_2 71P9_3 72P9_4 73P9_5 74P9_6 75
EVCC 76ISOVCL 77ISOVSS 78EVSS 79P10_6 80P10_7 81P10_8 82P10_9 83P10_10 84P10_11 85P10_12 86P10_13 87P10_14 88P11_1 89P11_2 90P11_3 91P11_4 92P11_5 93P11_6 94P11_7 95EVCC 96EVSS 97P10_0 98P10_1 99P10_2 100
IC2
RH850F1KM
GND EVCC
0R34
P9_60R31
0
R35
0R28 REGVCC
GND
0
R61
0
R62
0
R60
GND
0.1uF
C35
0.1uF
C44
0R39
0R38
0
R40
GND
0.1uF
C6
0.1uF
C13
M_MOTOR_VP
M_MOTOR_UN
M_MOTOR_UP
M_LEDR
M_LEDG
M_LEDB
M_LEDC_MISO
M_LEDC_MCLK
M_LEDC_MOSI
M_MOTOR_HALLC
M_MOTOR_HALLB
M_MOTOR_HALLA
M_ENC_B
M_ENC_A
M_CAN1_TX
M_CAN1_RX
M_MOTOR_ERROR
M_SENT_SPCO
M_SENT_RX
M_POT1
M_LEDR_FB
M_LEDG_FB
M_LEDB_FB
M_DISPLAY_3V3
M_MOTOR_IUM
M_MOTOR_IVM
M_MOTOR_IWM
M_MOTOR_VBUS
M_MOTOR_MUTE
M_MOTOR_ERR2
M_MOTOR_ERR1
M_DISPLAY_RESET
M_LED2
M_LPS_DPIN
M_LIN_RX
M_LIN_TX
M_CAN4_RX
M_CAN4_TX
M_LEDC_BLNK
M_LEDC_LAT
M_S1_BUTTON
M_LED1
M_DISPLAY_SCL
M_DISPLAY_SDA
M_LPS_SELDP2
M_LPS_SELDP1
M_LPS_SELDP0
M_UART_RX
M_UART_TX
M_LPS_APO
M_LPS_DPO
S4_ISOVSS
S4_ISOVCL
M_MOTOR_WN
M_MOTOR_WP
M_MOTOR_VN
M_LIN_RX
M_LIN_TX
M_CAN4_RX
M_CAN4_TX
M_CAN1_TX
M_CAN1_RX
M_UART_RX
M_UART_TX
M_ENC_BUTTON
M_LPS_SELDP2
M_LPS_SELDP1
M_LPS_SELDP0
M_LPS_DPO
M_LPS_DPIN
VBUS 1
D- 2
D+ 3
GND 4
SHLD 5
J18
440247-1
GND
SGND
L2
BLM18PG121
10nF
C61 GND
100nF
C57
GND
GND
GND
100nF
C58
GND
100nF
C60
GND FTDI3.3
100nF
C55
GND
SGND GND
330R
R134
100nF
C65
VDD_5V
TXD_USB
RXD_USB
P10_3 P10_4
P10_5
P0_0
P0_1 P0_2
P0_3 P0_4
P0_5 P0_6
P0_11 P0_12
P0_13 P0_14
P8_2 P8_10
P8_11 P8_12
JP0_3
JP0_4JP0_5
P10_15
P11_0
P0_7
P0_8P0_9
P0_10
P8_3
P8_4 P8_5
P8_6 P8_7
P8_8 P8_9
JP0_0JP0_1
JP0_2
FLMD0
AP0_0AP0_1
AP0_2AP0_3
AP0_4AP0_5
AP0_6AP0_7
AP0_8AP0_9
AP0_10AP0_11
AP0_12AP0_13
AP0_14AP0_15
P9_0 P9_1
P9_2 P9_3
P9_4 P9_5
P9_6
P10_0
P10_1 P10_2
P10_6
P10_7 P10_8
P10_9 P10_10
P10_11 P10_12
P10_13 P10_14
P11_1 P11_2
P11_3 P11_4
P11_5 P11_6
P11_7
J3
Jumper 11x2
J8
Jumper 12x2
J4
Jumper 11x2
J7
Jumper 11x2
GND
VDD_5V
GND
VDD_5V
GND
VDD_5V
M_LEDR
M_LEDG
M_LEDB
M_LEDC_MISO
M_LEDC_MCLK
M_LEDC_MOSI
M_LEDC_BLNK
M_LEDC_LAT
M_LEDR_FB
M_LEDG_FB
M_LEDB_FB
M_S1_BUTTON
APO
M_POT1
M_LPS_APO
DISPLAY
M_DISPLAY_3V3
M_DISPLAY_RESET
M_DISPLAY_SCL
na1
2
3
4
5
6
7
8
DISP1
Header 8
M_DISPLAY_SDA
VDD_5V
GND
22K
R118
VDD_5V
560R
R121
2,2nF
C62
GND
M_SENT_SPCO
M_SENT_RX SENT_RX
SENT_RX
SENT_SPCO
10k
10k Q5
PDTA114ET
10k
10k Q7
PDTA114ET
390R
R144
A 1K2
LED21
10k
10k Q6
PDTA114ET
M_MOTOR_ERROR
M_MOTOR_ERR2
M_MOTOR_ERR1
100R
R135
100R
R137
100R
R138
VDD_5V
M_MOTOR_FLT
2k2
47k
Q4
PDTC123JT
SENT_SPCO
GND
100R
R133M_MOTOR_MUTE
T2
NP75N04YUG
T3
NP75N04YUG
T4
NP75N04YUG
T5
NP75N04YUG
0R01 3W 1%
R841k 1%
R81
1k 1%
R86
GND
1k 1%
R100
1k 1%
R104
GND
T6
NP75N04YUG
T7
NP75N04YUG
1k 1%
R122
1k 1%
R127
GND
VCC12
15k 1%
R126
15k 1%
R123
15k 1%
R103
PREDR_VOW
15k 1%
R98
BOUT
BOUT
15k 1%
R83
15k 1%
R88
BOUT
PREDR_VOU
VCC12
UT
U
UB
UG
RSUP
RSUN
VT
V
VB
VG
RSVP
RSVN
WT
W
WB
WG
RSWP
RSWN
PREDR_VOV
GND
D1
Diode BAS21
51R
R69100R
R67
D2
Zener 16V
D3
Diode BAS21
51R
R77100R
R76
D4
Zener 16V
51R
R94 D5
Diode BAS21
100R
R92
D6
Zener 16V
51R
R97 D8
Diode BAS21
100R
R96 D7
Zener 16V
51R
R112 D9
Diode BAS21
100R
R111
51R
R117 D11
Diode BAS21
100R
R116
D10
Zener 16V
D12
Zener 16V
blue
12V
GND
Vbat
5k6
R68
10K
R75
0R01 3W 1%
R101
0R01 3W 1%
R125
1000µF 35V YXF
C50
VCC12
GND
J16
SolDip
J17
SolDip
NT2
probe
NT1
probe
NT3
probe
VN
UN
WN
10k
R71
10k
R95
10k
R114
VOW4
VOV7
VOU10
VDD3
BIN1
BOUT 2
RSWN 5RSWP 6
RSVN 8RSVP 9
RSUN 11RSUP 12
WT 13
W 14
WB 15
WG 16
VG 17VB 18
V 19VT 20
UT 21
U 22
UB 23
UG 24
CP1 25
CP2 26
VGB 27
CP3 28
CP4 29
VGT 30
VBAT 31
VMON 32
PGND33
SCREF34
DTCTL35
MUTE36
IWB37 IWT38 IVB39 IVT40 IUB41 IUT42
ERR143
ERR244
GND45
OCW46 OCV47 OCU48
IC4
R2A25108KFP
GND GND
VCC12
10µF/10V/X5R 10%
C43 1µF/10V/X7R
C40
1µF/10V/X7R
C46GND
10µF/10V/X5R 10%
C38
GND
10µF/10V/X5R 10%
C48
VCC12
10k
R80
10k
R74
GND
VDD_5V
10k
R82
GND
VDD_5V
10k
R110
10k
R107
GND
VDD_5V
PREDR_ERR1
PREDR_ERR2
PREDR_MUTE
PREDR_VOW
PREDR_VOV
PREDR_VOU
BOUT
VCC12
UT
U
UB
UG
RSUP
RSUN
VT
V
VB
VG
RSVP
RSVN
WT
W
WB
WG
RSWP
RSWN
100nF
C39
GND
VDD_5V
Testpoint
GND2
GND
2k2
R11
27k
R4
GND
VDD_5V
GND
300R
R5
47nF
C9
M_ZDW M_ZDV M_ZDU
U
2k2
R36
27k
R29
GND
VDD_5V
GND
300R
R30
47nF
C18
V
2k2
R46
27k
R42
GND
VDD_5V
GND
300R
R43
47nF
C25
W
VDD_5V
GND
100nF
C64
VDD_5V
GND
PREDR_ERR1
PREDR_ERR2
PREDR_MUTE
10K
R136
GND
M_MOTOR_FLT
M_MOTOR_WN
M_MOTOR_WP
M_MOTOR_VN
M_MOTOR_VP
M_MOTOR_UN
M_MOTOR_UP
M_MOTOR_WN
M_MOTOR_WP
M_MOTOR_VN
M_MOTOR_VP
M_MOTOR_UN
M_MOTOR_UP
47k
R85
47k
R87
47k
R89
47k
R90
47k
R91
47k
R93
10k
R99 PREDR_VOW
M_MOTOR_IUM
M_MOTOR_IVM
M_MOTOR_IWM
M_MOTOR_VBUS
GND
10k
R105
GND
10k
R113
GND
PREDR_VOV
PREDR_VOU
VCC12
47K
R120
4K7
R124
GNDGND
100R
R141
1
2
3
4
5
6
CN7
Header 6
M_MOTOR_HALLC
M_MOTOR_HALLB
M_MOTOR_HALLA
100R
R145
100R
R146
100R
R148
GND
GND
VDD_5V
VDD_5V
GND
VDD_5V
GND
VDD_5V
M_ENC_B
M_ENC_A
M_ENC_BUTTON
VDD_5V
GND1
OVP8
IN4
ENUV3
OUT 5
FLT 6
ILIM 7SS2
IC3 TPS25921
GND
48k7
R79
GND
1nF
C47
GND
470k
R66
51k
R73
47k
R78
GND
GND
100R
R70M_EN_EFUSE
100nF
C42
GND
1
3
2
J13
VCC12 Vbat+Vbat+
PREDR_FLT
PREDR_FLT
VDD_12V_IN
10k
R1304K7
R129
GND
10k
R119
GND
10k
R128
VDD_5V
UART_EN
M_UART_EN
12
34
56
J14
M_UART_EN UART_EN
TCK1 GND 2
TRST3 FPMD0 4
TDO5 FPMD1 6
TDI7 VDD 8
TMS9 EVTO 10
RDY11 GND 12
RESET13 GND 14
CN1
Flash E1
J12
10k
R49
10k
R48
VDD_5V
1kna
R54
GND
SENT
390R
R131
green
LED19
390R
R132
green
LED20
VDD_5VVDD_5V
GND 51
GND 52
GND 53
GND 54
GND55
GND56
GND57
GND58
1766110
CN3
QTS-025-01-L-D-RA
VDD_5V VDD_5V
GND GND
VCC12 VCC12
GND
GND
PREDR_MUTE
PREDR_ERR2
PREDR_ERR1
PREDR_VOW
PREDR_VOV
PREDR_VOU
M_ZDW
M_ZDV
M_ZDU
M_MOTOR_WN
M_MOTOR_WP
M_MOTOR_VN
M_MOTOR_VP
M_MOTOR_UN
M_MOTOR_UP
10k
R9
10k
R33
10k
R45
0R0
R50
M_ST
27k
R56
47nF
C31
GND
M_ZDW
M_ZDV
M_ZDU
8,6nF
C63
8,6nF
C52
8,6nF
C54
8,6nF
C59
2
3
1
411
U3A
MCP6544-I/ST
7
5
6
411
U3B
MCP6544-I/ST
8
10
9
411
U3C
MCP6544-I/ST
14
12
13
411
U3D
MCP6544-I/ST
300R
R8
300R
R32
300R
R44
GND
GND
GND
1M
R37
1M
R12
1M
R47
100k
R2
100k
R1
100k
R23
100k
R41
M_BEUM_BEVM_BEW
GND
47nF
C10
GND
47nF
C19
GND
47nF
C26M_ST
M_BEU
M_BEV
M_BEW
M_BEU
M_BEV
M_BEW
16MHzY1
P8_0
P8_1
GND
GND
GND
GND
GND
GND
GND
GND
GND
GND
GND
GND
REGVCC
GND
GND
EVCC
EVCC
EVCC
GND
EVCC
REGVCC
REGVCC
REGVCC
REGVCC
DP1
BAT54S
DP2
BAT54S
DP3
BAT54S
100nF
C34
VDD_5V
GND
M_EN_EFUSE
GND
VCC12
C51
100µF 35V 0.08R
T1
SIS413DN
S3
SPST-NO
1
2
CN2
MSTB_2,5/2-ST-5,08
1
2
3
CN4
MSTB_2,5/3-ST-5,08
VDD_5V
M_SENT_PROG
M_SENT_PROG SENT_PROG
NC 24NC 8
VCCIO 4
RXD 5
RI 6
GND7
DSR 9
DCD 10CTS 11
CBUS4 12
CBUS2 13
CBUS3 14
USBDP15
USBDM16
3V3OUT17
GND18
RESET19
VCC 20
GND21
CBUS1 22CBUS0 23
AGND25
TEST26
OSCI27
OSCO28
TXD 1
DTR 2
RTS 3
U1
FT232RL-Tube
2
1
4
U5MC74VHC1GT125DT1G
GND4
CLK3
D2
1
Q 5
Q 6
CLR
PR
U4A
MC74VHC74DT
10
CLK11
D12
13
Q 9
Q 8
CLR
PR
U4B
MC74VHC74DT
VDD_5V
VDD_5V
J19
100nF
C80
GND
VDD_5V
GND
VDD_5V
Revision History
Rev. Date Description
Page Summary

## 42. 1.00 June 2018 ─ First edition issued
- start_page: 29

(no content)

## 43. 1.01 November 2018 20, 24, 27,
- start_page: 29

34, 35
Schematics/component placement updated, Hall Sensor connection added,
SENT description extended, Framework Description added

## 44. 1.02 February 2019 ─ Minor corrections
- start_page: 29

(no content)

## 45. 1.03 April 2019 23 Motor connector table corrected.
- start_page: 29

(no content)

## 46. 1.03 October 2019 15, 16 Max power supply current added.
- start_page: 29

SENT Sensor references with new one.
Publication Date: January 2023
Published by: Renesas Electronics
SALES OFFICES http://www.renesas.com
Refer to "http://www.renesas.com/" for the latest and detailed information.
Renesas Electronics America Inc.
Tel: +1-408-588-6000, Fax: +1-408-588-6130
Renesas Electronics Canada Limited
Tel: +1-905-898-5441, Fax: +1-905-898-3220
Renesas Electronics Europe Limited
Dukes Meadow, Millboard Road, Bourne End, Buckinghamshire, SL8 5FH, U.K
Tel: +44-1628-585-100, Fax: +44-1628-585-900
Renesas Electronics Europe GmbH
Arcadiastrasse 10, 40472 Düsseldorf, Germany
Tel: +49-211-65030, Fax: +49-211-6503-1327
Renesas Electronics (China) Co., Ltd.
7th Floor, Quantum Plaza, No.27 ZhiChunLu Haidian District, Beijing 100083, P.R.China
Tel: +86-10-8235-1155, Fax: +86-10-8235-7679
Renesas Electronics (Shanghai) Co., Ltd.
Unit 204, 205, AZIA Center, No.1233 Lujiazui Ring Rd., Pudong District, Shanghai 200120, China
Tel: +86-21-5877-1818, Fax: +86-21-6887-7858 / -7898
Renesas Electronics Hong Kong Limited
Unit 1601-1613, 16/F., Tower 2, Grand Century Place, 193 Prince Edward Road West, Mongkok, Kowloon, Hong Kong
Tel: +852-2886-9318, Fax: +852 2886-9022/9044
Renesas Electronics Taiwan Co., Ltd.
7F, No. 363 Fu Shing North Road Taipei, Taiwan
Tel: +886-2-8175-9600, Fax: +886 2-8175-9670
Renesas Electronics Singapore Pte. Ltd.
Tel: +65-6213-0200, Fax: +65-6278-8001
Renesas Electronics Malaysia Sdn.Bhd.
Unit 906, Block B, Menara Amcorp, Amcorp Trade Centre, No. 18, Jln Persiaran Barat, 46050 Petaling Jaya, Selangor Darul Ehsan, Malaysia
Tel: +60-3-7955-9390, Fax: +60-3-7955-9510
Renesas Electronics Korea Co., Ltd.
11F., Samik Lavied' or Bldg., 720-2 Yeoksam-Dong, Kangnam-Ku, Seoul 135-080, Korea
Tel: +82-2-558-3737, Fax: +82-2-558-5141
© 2023 Renesas Electronics Corporation. All rights reserved.
Colophon 1.0
RH850/F1KM-S1 Starter Kit V3
RH850

