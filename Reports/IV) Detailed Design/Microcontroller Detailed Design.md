# Microcontroller Subsystem: Detailed Design

---

## Function of the Subsystem
&emsp;&emsp;This subsystem will function as the brain of the Data Logger. It will take in data from the included sensors through various connection types such as SPI, I2C, UART, and GPIO. The microcontroller will ensure that the data recieved is properly transmitted and written out onto the MicroSD caard in ULog format. There will be checks in place so that the data nor the SD card itself is corrupted during this process. It will be housed on the PCB and be isolated from the sensors to avoid as much noise as possible. 
<br><br>

## Specifications and Constraints
### Specifications
&emsp;&emsp;The microcontroller chosen for this project is the STM32G474RET6 [1]. This microcontroller was chosen over similar models (M32L4 or STM32L4+ series) due to first, its speed. The G474 has a speed of 170 MHz compared to the other's 80 or 120 MHz. It also wins in terms of it's integrated analog, it is better suited for battery monitoring as well as analog sensing which is needed both for the onboard rechargable battery as well as the many analog sensors that will be implemented on the PCB. This microcontroller will allow for the reading of all attached sensors as well as writing the data from these sensors out to the microSD through ULog format. The firmware needed for this subsystem will be written in C and designed using the STM32CubeMX software. 

### Constraints
- This MCU was specifically requested by Team 3's sponsor Valinor Dispatch
- Must not exceed 4.0V
- Must not exceed 120mA
- Maximum Frequency of 170MHz
- The DL shall not exceed unintentional-radiator emission limits of the standard FCC 47 CFR Part 15 Subpart B [2]
<br><br>

## Overview of Proposed Solution
&emsp;&emsp;This subsystem is made up almost entirely of firmware that will interface with the sensors onboard the PCB and write out in ULog format to the MicroSD card. The firmware needed for this subsystem will consist of 5 main parts: 

1\. **Setup**
- This section will initialize all the peripherals needed. It will also initialize each of the four tasks needed and the ring buffer required for the logger task. It will also handle mounting the microSD card.

2\. **Sensor Task**
- The sensor task will read the data coming from the sensors at regular intervals and push the data to the next task for analysis.

3\. **Analyzer Task**
- This task will take the data analysis curated by Nic through the Data Analysis subsystem and implement it on the microcontroller before pushing the data to the logger.

4\. **Logger Task**
- The logger task takes the data from the analyzer task and writes out in ULog format to the microSD card. A ring buffer is used to keep the sensor and the logger from interrupting the other’s timing and throwing each other off balance.

5\. **Supervisor Task**
- This task determines when and if the logger should be actively writing out or not based on a few different factors. It checks if the microSD card has been inserted and has power, if so it tells the logger to write out, if not it flushes the buffer to keep it from getting full of old data.
<br><br>

## Interface with Other Subsystems
Provide detailed information about the inputs, outputs, and data transferred to other subsystems. Ensure specificity and thoroughness, clarifying the method of communication and the nature of the data transmitted.

### Power System Interface
&emsp; &emsp;The microcontroller will have 5 total pins connected to the power system of the DL. These pins will be two GPIO output pins, seen on the left side of the buildable schematic below, one of with controls the charging of the onboard battery (ChgEn) and the other controls the powering off of the DL(Power_Enable). The microcontroller will also have 3 GPIO input pins coming from the power system, one will read in if the battery is getting low (PGood), one tells the microcontroller if the battery is actively charging (Charging), and one tells the microcontroller if the power switch has been turned off. These pins will help inform the microcontroller of the state of the battery as well as ensure proper write out onto the SD card upon a power off.

### Data Processing and Storage Interface
&emsp; &emsp;The microcontroller utilizes 3 main connection types in order to communicate with the sensors present on the DL. These types are: SPI, UART, and I2C. The microcontroller will use these pins to read in data from the sensors and then will send the data to the data processing subsystem in order to be parsed and processed for the information needed from them. Some of these processes will be present on the MCU using pre-processing and some will be processed after beign written to the SD card using MATLAB, both of these types of processing are addressed in the Data Processing and Storage Subsystem.

### PCB Interface
&emsp; &emsp;The microcontroller interfaces with the PCB subsystem through the pins present on the MCU. Seen below is the buildable schematic and on this schematic are the many different pins being utilized by the microcontroller. Each of these pins is routed to their respective sensors and components on the PCB so that the system as a whole can accomplish the task of gathering data and writing out to a MicroSD card. The SPI pins being utilized on the MCU will be routed to the MicroSD card reader. The UART pins will be routed to the GPS module. The I2C pins will be routed to the Magnometer, Temperature Sensor, IMU, and the Pressure Sensor. The GPIO pins seen on the left of the schematic will be routed to the power system. The SYS_J pins will be routed to pinholes used for programming the microcontroller. There are also 3 GPIO output pins that will be utilized for the RGB LED. There will also be a Ring Crystal Oscillator attached to the MCU as well for the clock. All of the detailed routings for these can be seen in the PCB Subsystem Detailed Design.
<br><br>

## Buildable Schematic (add paragraph)
*<div align="center">![MCU Pinout](https://hackmd.io/_uploads/Bkv15iglXx.png)</div>*
*<div align="center">Figure 1: MCU Pinout Schematic</div>*
<br><br>

## Flowchart

*<div align="center">![Microcontroller Decision Flowchart](https://hackmd.io/_uploads/r1GirUee7e.png)</div>*
*<div align="center">Figure 2: MCU Decision Flowchart</div>*

<br><br>

## Bill of Materials (BOM)
| Component | Part # | Cost Per ($) | Quantity | Link |
| --- | --- | --- | --- | --- |
| MCU Devboard | STM32G474RET6 Nucleo | 20.13 | 1 | [Link](https://www.digikey.com/en/products/detail/stmicroelectronics/NUCLEO-G474RE/10231585) |
| MCU | STM32G474RET6 | 10.70 | 1 | [Link](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32G474RET6/10326780) |
| Programmer | STLINK-V3MINIE | 25.51 | 1 | [Link](https://www.digikey.com/en/products/detail/stmicroelectronics/STLINK-V3MINIE/16284301) |
| Programmer Cable | TC2030-CTX-NL-STDC14 | 43.00 | 1 | [Link](https://www.tag-connect.com/product/tc2030-ctx-nl-stdc14-for-use-with-stm32-processors-with-stlink-v3) |
<br><br>

## Analysis
&emsp;&emsp;This subsystem will use many different connection types in order to read in data from multiple sensors on the DL and will write out this data to a MicroSD card using FATFS in Ulog format. It will achieve this through 3 main connection types, SPI, I2C, and UART. The firmware will consist of 5 main tasks: Setup, Sensor, Analyzer, Logger, and Supervisor. These tasks will work together to ensure that the MCU system takes in data at the appropriate frequencies, will keep the RGB LED up to date on what is going on internally, and will prevent the corruption of the data and/or the SD card during write out.
<br><br>

## References
[1] “STM32G474xB STM32G474xC STM32G474xE: Arm® Cortex®-M4 32-bit MCU+FPU, 170 MHz / 213 DMIPS, 128 KB SRAM, rich analog, math acc, 184 ps 12 chan Hi-res timer, Datasheet DS12288 Rev. 6,” www.st.com. https://www.st.com/resource/en/datasheet/stm32g474cb.pdf (accessed Dec. 04, 2026).

[2] Federal Communications Commission, "Radio Frequency Devices," Electronic Code of Federal Regulations, Title 47, Part 15, Subpart B (Unintentional Radiators), §§ 15.101-15.123. [Online]. Available: https://www.ecfr.gov/current/title-47/chapter-I/subchapter-A/part-15/subpart-B (accessed Dec. 04, 2026).