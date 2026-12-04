# Microcontroller Subsystem: Detailed Design

---

## General Requirements for the Document

The document should include:

- Explanation of the subsystem’s integration within the overall solution
- Detailed specifications and constraints specific to the subsystem
- Synopsis of the suggested solution
- Interfaces to other subsystems
- Analysis of crucial design decisions


## Function of the Subsystem

This segment should elucidate the role of the subsystem within the entire system, detailing its intended function, aligned with the conceptual design.

Big overhead, broad, main goals

&emsp;&emsp;This subsystem will function as the brain of the Data Logger. It will take in data through various connection types such as SPI, I2C, UART, and GPIO. The microcontroller will ensure that the data recieved is properly transmitted and written out onto the MicroSD caard in ULog format. There will be checks in place so that the data nor the SD card itself is corrupted during this process. It will be housed on the PCB and be isolated from the sensors to avoid as much noise as possible. 

in order to effectively send data to the Data Processing and Storage system as well as 

<br><br>

## Specifications and Constraints

This section should provide a list of constraints applicable to the subsystem, along with the rationale behind these limitations. For instance, constraints can stem from physics-based limitations or requirements, subsystem prerequisites, standards, ethical considerations, or socio-economic factors.

The team should set specifications for each subsystem. These specifications may require modifications, which must be authorized by the team. It could be necessary to impose additional constraints as further information becomes available.

Every subsystem must incorporate at least one constraint stemming from standards, ethics, or socio-economic factors.


limitations, necessities of system
<br><br>

## Overview of Proposed Solution

Describe the solution and how it will fulfill the specifications and constraints of this subsystem.

what am I going to do about it
<br><br>

## Interface with Other Subsystems

Provide detailed information about the inputs, outputs, and data transferred to other subsystems. Ensure specificity and thoroughness, clarifying the method of communication and the nature of the data transmitted.

power system: 3 gpio ins and 2 gpio outs <br>
pcb: pinout will be utilized in that subsystem more than here <br>
dsp: working in tandem with that subsystem to ensure sensors ae read and stored

### Power System Interface

### Data Processing and Storage Interface

### PCB Interface

<br><br>

## Buildable Schematic 

Integrate a buildable electrical schematic directly into the document. If the diagram is unreadable or improperly scaled, the supervisor will deny approval. Divide the diagram into sections if the text and components seem too small.

The schematic should be relevant to the design and provide ample details necessary for constructing the model. It must be comprehensive so that someone, with no prior knowledge of the design, can easily understand it. Each related component's value and measurement should be clearly mentioned.

*<div align="center">![MCU Pinout](https://hackmd.io/_uploads/rklF0PyxXx.png)</div>*
*<div align="center">Figure 1: MCU Pinout Schematic</div>*
<br><br>

## Flowchart

*<div align="center">![Microcontroller Decision Flowchart](https://hackmd.io/_uploads/r1GirUee7e.png)</div>*
*<div align="center">Figure 2: MCU Decision Flowchart</div>*

<br><br>

## Bill of Materials (BOM)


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