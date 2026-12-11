# 🌱 AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

 1. Project Overview

AgroTimer is an intelligent plant monitoring and automated irrigation system developed using the **LPC2148 microcontroller** and Embedded C.

The system monitors soil moisture and temperature using a Soil Moisture Sensor and an LM35 Temperature Sensor. Based on the measured soil moisture level and predefined threshold values, the controller operates a DC water pump to provide the required irrigation.

The internal Real-Time Clock (RTC) is used to schedule irrigation at predefined times. The system also supports automatic and manual operating modes, configurable irrigation settings, maximum pump runtime, and emergency shutdown.

A 16×2 LCD displays sensor readings and system status, while UART communication provides serial monitoring of sensor values and important system events.

The main objective is to reduce water wastage, minimize manual intervention, and provide an efficient and reliable irrigation solution.

2. Project Objectives

- Automate plant irrigation based on soil moisture levels.
- Monitor soil moisture and temperature using ADC inputs.
- Control the water pump automatically using predefined moisture thresholds.
- Schedule irrigation using the internal Real-Time Clock (RTC).
- Configure dry threshold, irrigation schedules, and maximum pump runtime.
- Provide automatic and manual operating modes.
- Implement emergency shutdown using external interrupts.
- Display sensor readings and pump status on a 16×2 LCD.
- Monitor system activities and events through UART communication.
- Reduce unnecessary water consumption and manual effort.

 3. Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | LPC2148 Microcontroller | Main processing and control unit |
| 2 | Soil Moisture Sensor | Measures soil moisture level |
| 3 | LM35 Temperature Sensor | Measures ambient temperature |
| 4 | DC Water Pump | Supplies water to plants |
| 5 | Relay / Motor Driver | Controls the water pump |
| 6 | 16×2 LCD Display | Displays sensor readings and system status |
| 7 | 4×4 Matrix Keypad | User input and configuration |
| 8 | Internal RTC | Maintains date and time |
| 9 | Push Buttons / Switches | Mode selection, configuration and emergency control |
| 10 | Power Supply | Provides the required electrical power |
| 11 | Connecting Wires | Hardware interconnections |

 Microcontroller Pin Connections

| Component | LPC2148 Pin |
|---|---|
| Soil Moisture Sensor | P0.28 / AD0.1 |
| LM35 Temperature Sensor | P0.29 / AD0.2 |
| Pump Control | P0.4 |
| Automatic Mode Switch | P0.18 |
| Manual Mode Switch | P0.19 |
| Configuration Switch (SW3) | P0.3 / EINT1 |
| Emergency Switch (SW4) | P0.7 / EINT2 |
| LCD Data Lines (D0–D7) | P0.8–P0.15 |
| LCD RS | P0.16 |
| LCD EN | P0.17 |
| LCD RW | GND |
| Keypad Rows | P1.16–P1.19 |
| Keypad Columns | P1.20–P1.23 |
| UART0 TX | P0.0 |
| UART0 RX | P0.1 |

 4. Software and Tools Used

### Software and Development Tools

| Software / Tool | Purpose |
|---|---|
| Embedded C | Microcontroller programming |
| Keil µVision IDE | Writing, compiling and debugging Embedded C programs |
| Flash Magic | Programming the microcontroller |
| Proteus Design Suite | Circuit design and hardware simulation |
| UART Serial Terminal | Monitoring sensor readings and system messages |

Embedded Peripherals Used

- **GPIO:** Digital input and output control.
- **ADC:** Soil moisture and temperature sensor interfacing.
- **RTC:** Date and time management and irrigation scheduling.
- **Timer:** Periodic sensor sampling and pump runtime measurement.
- **EINT1:** Configuration menu request through an external interrupt.
- **EINT2:** Emergency pump shutdown through an external interrupt.
- **LCD:** Display interfacing for sensor readings, menus and system status.
- **Keypad:** User input for configuration settings.
- **UART:** Serial communication for sensor readings and system event logging.

 5. Working Principle

The AgroTimer system operates according to the following sequence:

1. **System Initialization:** The LPC2148 microcontroller initializes the required peripherals, including GPIO, LCD, ADC, RTC, keypad, timers, external interrupts and UART. The pump output is intended to remain OFF during initialization.

2. **Sensor Monitoring:** The soil moisture sensor measures soil moisture, while the LM35 sensor measures temperature. The ADC converts the analog sensor signals into digital values.

3. **Moisture Calculation:** The controller processes the ADC readings and converts the soil moisture reading into a percentage using the configured conversion formula.

4. **RTC Scheduling:** The internal RTC provides the current time. The controller checks it against the configured morning and evening irrigation schedules.

5. **Automatic Irrigation:** When the scheduled irrigation time is reached and the measured soil moisture is below the configured dry threshold, the controller switches ON the water pump.

6. **Pump Runtime Monitoring:** The timer measures the elapsed pump operating time. When the configured maximum runtime expires, the controller switches OFF the pump.

7. **Target Moisture Control:** The pump also switches OFF when the measured soil moisture reaches the predefined target moisture level.

8. **Manual Operation:** The user selects manual mode using the manual-mode switch. In the current implementation, selecting manual mode starts the pump automatically. Pump operation remains subject to the configured runtime limit and moisture stop condition.

9. **Configuration Menu:** Pressing SW3 activates EINT1 and requests the configuration menu. The user can update RTC time, soil moisture dry threshold, irrigation schedules and maximum pump runtime using the keypad.

10. **Emergency Shutdown:** Pressing SW4 activates EINT2. The emergency interrupt immediately commands the pump output OFF and sets the emergency flag. The emergency condition is handled by the main program, which displays the emergency alert and records the event through UART.

11. **Status Monitoring:** The 16×2 LCD displays soil moisture, temperature, operating mode and pump status. UART communication transmits sensor readings and important system events to a PC serial terminal.
