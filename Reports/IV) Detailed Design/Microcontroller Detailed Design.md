# Microcontroller Subsystem: Detailed Design

---

## General Requirements for the Document

The document should include:

- Synopsis of the suggested solution
- Interfaces to other subsystems
- Analysis of crucial design decisions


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

## Overview of Proposed Solution (TO DO)

Describe the solution and how it will fulfill the specifications and constraints of this subsystem.

what am I going to do about it
<br><br>

## Interface with Other Subsystems (In progress)

Provide detailed information about the inputs, outputs, and data transferred to other subsystems. Ensure specificity and thoroughness, clarifying the method of communication and the nature of the data transmitted.

power system: 3 gpio ins and 2 gpio outs <br>
pcb: pinout will be utilized in that subsystem more than here (look at fig 1) <br>
dsp: working in tandem with that subsystem to ensure sensors ae read and stored

### Power System Interface

### Data Processing and Storage Interface

### PCB Interface

<br><br>

## Buildable Schematic (add paragraph)
The schematic should be relevant to the design and provide ample details necessary for constructing the model. It must be comprehensive so that someone, with no prior knowledge of the design, can easily understand it. Each related component's value and measurement should be clearly mentioned.

*<div align="center">![MCU Pinout](https://hackmd.io/_uploads/rklF0PyxXx.png)</div>*
*<div align="center">Figure 1: MCU Pinout Schematic</div>*

- SPI
- UART
- GPIO
- I2C
<br><br>

## Flowchart

*<div align="center">![Microcontroller Decision Flowchart](https://hackmd.io/_uploads/r1GirUee7e.png)</div>*
*<div align="center">Figure 2: MCU Decision Flowchart</div>*

<br><br>

## Bill of Materials (BOM) (NEEDS UPDATE)
| Component | Part # | Cost Per ($) | Quantity | Total cost ($) |
| --- | --- | --- | --- | --- |
| MCU Devboard | STM32G474RET6 Nucleo | 20.13 | 2 | 40.26 |
| MCU | STM32G474RET6 | 10.70 | 2 | 21.40 |
| Programmer | STLINK-V3MINIE | 25.51 | 2 | 51.02
| Programmer Cable | TC2030-CTX-NL-STDC14 | 43.00 | 2 | 86.00 |
<br><br>

## Analysis
Deliver a full and relevant analysis of the design demonstrating that it should meet the constraints and accomplish the intended function. This analysis should be comprehensive and well articulated for persuasiveness.

<br><br>

## References
All sources that have contributed to the detailed design and are not considered common knowledge should be duly cited, incorporating multiple references.

[1] “STM32G474xB STM32G474xC STM32G474xE: Arm® Cortex®-M4 32-bit MCU+FPU, 170 MHz / 213 DMIPS, 128 KB SRAM, rich analog, math acc, 184 ps 12 chan Hi-res timer, Datasheet DS12288 Rev. 6,” www.st.com. https://www.st.com/resource/en/datasheet/stm32g474cb.pdf (accessed Dec. 04, 2026).

[2] Federal Communications Commission, "Radio Frequency Devices," Electronic Code of Federal Regulations, Title 47, Part 15, Subpart B (Unintentional Radiators), §§ 15.101-15.123. [Online]. Available: https://www.ecfr.gov/current/title-47/chapter-I/subchapter-A/part-15/subpart-B (accessed Dec. 04, 2026).