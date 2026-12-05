# <div align="center">PCB Subsystem Detailed Design - Team 3 Fall 2026</div>
<div align="center">Sean Ottaway</div>
<div align="center">Tennessee Technological University Electrical and Computer Engineering</div>

# Function of the Subsystem

The primary subsystem of this document is the printed circuit board (PCB) details and layout. The PCB is one of the primary subsystems for this project and serves as the physical medium between component integration, power, and power regulation systems. The PCB accommodates the components and facilitates the signal routing between them and establishes a platform for power regulation such as the power regulation system and battery charging system. This subsystem interfaces directly with the microcontroller subsystem, the power subsystem as well as the enclosure subsystem.

# Specifications and Constraints

When developing the PCB system, the system must seamlessly integrate with the other subsystems as well as following general PCB design rules such as thermal control, filtering, physical stack up design, safety zones, and consider manufacturing capabilities.

**Specifications**

1. Subsystem Integration

   - The PCB shall integrate with the other subsystems and support both the hardware and software specifications that were agreed upon during the design process by Team 3 and Valinor Dispatch.
   - The PCB shall seamlessly mount to the enclosure using the specified hardware Team 3 agreed upon.
   - The PCB shall support and accommodate all of the chosen components with their own designated areas on the PCB.

2. Power Regulation

   - The PCB shall accommodate the charging circuit of the power subsystem and efficiently route power to the onboard components.
   - The PCB shall use standard techniques to effectively handle power traveling through the traces and keep from disrupting signal traces via EMI and crosstalk.

3. Physical Stack Up

   - The PCB shall accommodate the SMD components and use standard design techniques to mitigate any signal interference.
   - The PCB shall utilize properly grounded zones through ground planes ensuring all components and connections are properly grounded.
   - The PCB shall utilize organized and efficient power plane zones ensuring all components are receiving the proper amount of power as well as the correct amount of voltage from the proper power rails via the power subsystem.

4. Manufacturing Capabilities

   - Industry standard techniques shall be properly implemented when designing the PCB, utilizing efficient trace routing, proper component spacing, and intuitive component placement for SMD components installed by the PCB manufacturer.

**Constraints**

1. Standards and Safety Constraints

   - The PCB shall conform to IEEE standards for thermal dissipation and handheld devices.
   - If needed, safety zones will be properly marked on the silkscreen notifying users of keep-out zones.
   - The PCB shall use the low voltage battery (<50V) Team 3 agreed upon that follows general low voltage electronics protocol and regulation.

2. General Operation Constraints

   - The PCB shall adhere to, in accordance with the $3000 budget, leaving plenty of budget overhead for development, testing, and manufacturing of other systems.
   - The PCB shall follow the 10°C temp rise specifications when implementing traces for longevity and durability.
   - The PCB shall conform to IEEE standards for thermal dissipation and handheld devices.
   - The PCB shall have enough room to support all components and circuitry from the other subsystems, utilizing multiple layers, and the physical dimensions shall cater to the available size of the enclosure.

# Overview of Proposed Solutions

In the efforts of testing components with breakout boards, the PCB will utilize similar circuit layouts to the breakout boards and follow the component manufacturer's recommended circuitry in the data sheets. The team members responsible for testing the breakout boards will document and communicate the protocols used as well as the pins utilized on the testing MCU board. Prototype PCB models will be designed with plenty of expansion pins from the MCU and other components. Test points will be utilized at each power rail connection between components as well as extra traces to allow components to run off multiple supported protocols via bridging test point connections if needed for diagnostics.

# Interface With Other Subsystems

1. Power Subsystem

   - Includes the battery, battery terminal connector, power regulation components, and power hold/brown out components.
   - This subsystem will have its own dedicated area on the PCB that includes the above listed.
   - Will serve as the main power input for the entire PCB and will utilize noise filtering techniques and components so the other components will not be subjected to interference.

   a. Inputs include the power input from the JST connector that is connected to the battery through the power regulation components such as the battery management chip, the 3.3V regulator chip, and the power hold/brown out circuitry as well as the ground plane traces. Circuitry to power the power status indicator LED.

   b. Outputs include the 3.3V power rails to power onboard components such as the SD Card Holder, IMU, MCU, GPS, Temp Sensor, Magnetometer, and Pressure Sensor. Power expansion pins will be implemented for an external power output for diagnostics.

# Printed Circuit Board Component Schematics
  This section includes the PCB schematics of individual components as well as a zoning layout for the location of the components. All components running off the I2C protocol will share the same data and clock pins via MCU. Pins labeled as VDD are connected to the main 3.3V power rail and pins labelled VDDIO are connected to the PI Filter which is powered through the main 3.3V power rail. 
*<div align="center">![Figure 1](../../Documentation/Electrical/Schematics/Sources/Magnetometer.png)</div>*
*<div align="center">Figure 1 – Magnetometer Schematic</div>*
*Figure 1* shows the circuit diagram for the MMC5983MA Magnetometer. This component will run off the I2C protocol and uses two decoupling capacitors per manufacturer’s specifications [1]. This component is responsible for measuring ambient electromagnetic fields and interfaces directly with the MCU. Also includes 2.54mm pins for expansion for diagnostics. 

<br>

*<div align="center">![Figure 2](../../Documentation/Electrical/Schematics/Sources/Temp.png)</div>*
*<div align="center">Figure 2 – Temperature Sensor Schematic</div>*
*Figure 2* includes the TMP117AIDVR temperature sensor. This component will run off the I2C protocol. The ADD0 pin is an optional pin that can be utilized by pairing multiple I2C compatible temperature sensors and has an open bridge trace if needed to be bridged. Has a standard 0.1uF decoupling capacitor, per manufacturer’s specifications. A 10k pull up resistor was placed on the ALERT pin to keep it at logic high as it will go unused; *Data sheet recommends this* [2]. 

<br>

*<div align="center">![Figure 3](../../Documentation/Electrical/Schematics/Sources/IMU.png)</div>*
*<div align="center">Figure 3 – IMU Schematic</div>*
*Figure 3* includes the circuit diagram for the BMI323 IMU (Inertial Measurement Unit). This component runs off the I2C protocol and is responsible for reading the data logger’s acceleration and rotational rate in 3D space. This component might need to receive secondary power through a PI Filter, which has been assigned to the VDDIO label. Two 0.1uF decoupling capacitors are utilized. The manufacturer’s data sheet has two extra pull up resistors outside of the default I2C pull up resistors, so a 3-point test point was implemented to bridge connections if needed [3]. Two INT pins are being utilized outside of the I2C protocol as this component utilizes interrupt pins controlled directly from the MCU at logic level voltage. 

<br>

*<div align="center">![Figure 4](../../Documentation/Electrical/Schematics/Sources/GPS.png)</div>*
*<div align="center">Figure 4 – GPS Unit Schematic</div>*
*Figure 4* shows the circuit diagram for the M10S GPS Unit. This component is responsible for recording time stamps. The team has decided to run this component from the UART protocol, but we are also implementing support for I2C as a backup protocol. The UART RX0 and TX0 pins have bridged test points where the I2C data and clock pins have unbridged test points. This GPS unit has plenty of extra pins, the team plans to keep those accessible through 2.54mm pins for diagnostic and optional expansion. 

<br>

*<div align="center">![Figure 5](../../Documentation/Electrical/Schematics/Sources/SD_Card.png)</div>*
*<div align="center">Figure 5 – Micro SD Card Slot Schematic</div>*
*Figure 5* shows the circuit diagram for the micro sd card slot. This component is responsible for storing the formatted data and runs off the SPI protocol. All traces that are responsible for signal data are using 20k-ohm pull up resistors per manufacturer specifications [4]. 

<br>

*<div align="center">![Figure 6](../../Documentation/Electrical/Schematics/Sources/Pressure.png)</div>*
*<div align="center">Figure 6 – Pressure Sensor Schematic</div>*
*Figure 6* shows the circuit diagram for the BMP384 pressure sensor. This component is responsible for measuring ambient pressure and runs off the I2C protocol. This component has its I2C protocol pins connected but the team has not finished testing this component therefore, the circuit diagram is not finished. 

<br>

*<div align="center">![Figure 7](../../Documentation/Electrical/Schematics/Sources/MCU.png)</div>*
*<div align="center">Figure 7 – Microcontroller Schematic</div>*
*Figure 7* shows the circuit diagram for the STM32G474RET6 MCU [5]. This is the primary component that handles sensor data and is connected to most of the components on the PCB via signal traces. Primary I2C traces with pull up resistors have been connected as well as extra GPIO traces for extra component peripheral pins, labeled as “Primary I2C Lines”, “IMU Unit”, and “SD Card”. The team has decided to include an external crystal oscillator component as the internal oscillator does not meet the module’s specifications. Considering this is a standalone MCU chip, the chip needs to be programmed through STM’s proprietary programming cable, labeled in Figure 7 as “TC2030-CTX” [4].

<br>

# PCB Component Zoning Overview
*<div align="center">![Figure 8](../../Documentation/Electrical/Schematics/Sources/PCB_Zone.png)</div>*
*<div align="center">Figure 8 – PCB Component Zoning</div>*
*Figure 8* shows the primary component zones chosen for the PCB. Each component has its own dedicated area on the PCB as certain components need to be placed away from others for performance standards. The GPS and Magnetometer are located at the top of the PCB away from the other components to avoid signal interference. The IMU is placed in the center of the PCB and will be programmed with offset parameters to account for the mounted vehicle’s center of mass. The power system is placed in the bottom left of the PCB as the battery’s power cable will come from under the PCB and plug into a JST connector on the edge of the board. The micro SD card slot is placed near the edge of the board for easy access. The MCU and programming cable contacts are placed near the middle as the MCU needs to connect to every component via signal traces. Component placement is subjected to change if needed. 

<br>

# Build of Materials

| Part Type | Distributor Part # | Manufacturer Part #| Link | Price | Quantity | Total Price | Comments |
|-----------|---------|---------|------|------:|---------:|------------:|----------|
| Capacitor C2 | 445-6105-1-ND | C4532X7R1C106K230KM | [Link](https://www.digikey.com/en/products/detail/tdk/C4532X7R1C106K230KM/2443582?gclsrc=aw.ds&gad_source=1&gad_campaignid=20403178757&gbraid=0AAAAADrbLljWb5dF4g8tULJ0VvvagEaA1&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx41HYJMRObZIERba9c4aR15xK_cpN_W3PK4qtwnIIGxFUMmdyeeMiIaAk70EALw_wcB) | $1.03 | 1 | $1.03 | |
| Capacitor C3,C4 | 490-1867-1-ND | GRM32DR71E106KA12L | [Link](https://www.digikey.com/en/products/detail/murata-electronics/GRM32DR71E106KA12L/586590?gclsrc=aw.ds&gad_source=1&gad_campaignid=20509818233&gbraid=0AAAAADrbLlhz7Pyd69qDGNT0EuHsHL-Jp&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx6CYJ3kqxPsbnORxnCGyTNcY3Q5Kz6QsfZb_VCEPkiIeeXMTfZ0xwAaAs9kEALw_wcB) | $0.98 | 2 | $1.96 | |
| Capacitor C1,C5-C9 | 490-11965-1-ND | GRJ43DR72J104KWJ1L | [Link](https://www.digikey.com/en/products/detail/murata-electronics/GRJ43DR72J104KWJ1L/4359778?gclsrc=aw.ds&gad_source=1&gad_campaignid=20509818233&gbraid=0AAAAADrbLlhz7Pyd69qDGNT0EuHsHL-Jp&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx6DjyQ8x3VSl8CQnbzhYsTy6-F_8Cc58CaJZSZ4kpTj_opIon8h_ykaAkDKEALw_wcB) | $1.58 | 6 | $9.48 | |
| Resistor R1,R2,R5,R6 | 13-RC0805JR-131KLCT-ND | RC0805JR-131KL | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805JR-131KL/13694121?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx56K-VLEExj-kuuAgilIv3w2I3OnlFCtDi749swJ8mHmR2X7sBK3rIaAkM4EALw_wcB)| $0.10 | 4 | $0.40 | |
| Resistor R3,R4 | YAG1239CT-ND | RT0805FRE0710KL | [Link](https://www.digikey.com/en/products/detail/yageo/RT0805FRE0710KL/1078908?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4t9X8LYKBTVeL6TQ61MX1DpdL5-AXFA04EEZEH2tJ_oJPNKQkBnZAaAh_cEALw_wcB) | $0.11 | 2 | $0.22 | |
| Resistor R5,R6 | 13-RC0805FR-132KLCT-ND | RC0805FR-132K2L | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-132K2L/13694158?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4hMcsWJFU8uVwXRqbB22hmsiwKlWVu7HpbXhQ85ofeERLBafPZ81MaArISEALw_wcB) | $0.10 | 2 | $0.22 | |
| Resistor R5,R6 | 13-RC0805FR-134K7LCT-ND | RC0805FR-134K7L | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-134K7L/13694180?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx7qgD5oTVi9xXwFLATbutMtxiuFJHUOmfwz9RRW5UNXGNnUhJowIR4aAqtiEALw_wcB) | $0.10 | 2 | $0.22 | Different values from row above |
| Resistor R7,R8 | YAG1333CT-ND | RC0805JR-07470RP | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805JR-07470RP/4935348?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx72IqoDFefBQLOePGg16zm1PauNQdy6pDrIM89sdWF7K0CDSeXKCSMaAqGHEALw_wcB) | $0.12 | 2 | $0.24 | |
| Resistor R9-R12 | 311-20.0KCRCT-ND | RC0805FR-0720KL | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-0720KL/727720?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4PK3PMrgw8SxXdvR7bi4VT4TqImCu03A7DUt40DYyPMyAIPAOyzUMaAq6_EALw_wcB) | $0.10 | 4 | $0.40 | |
| 2.54 mm Pin Header | N/A | 5050XOUO5016 | [Link](https://www.amazon.com/dp/B0FRZW75VS?plpRedirect=mhFallback&ref=clp_cat_related_p_0) | $6.29 | 1 Kit | $6.29 | |
| Crystal Oscillator | 535-9543-1-ND | ABS07-32.768KHZ-7-T | [Link](https://www.digikey.com/en/products/detail/abracon-llc/ABS07-32-768KHZ-7-T/1236859) | $0.86 | 1 | $0.86 | |
| Digital Temperature Sensor U2 | 296-51834-1-ND   | TMP117AIDRVR | [Link](https://www.digikey.com/en/products/detail/texas-instruments/TMP117AIDRVR/9685284)          | $6.29  | 1        | $6.29           |   |
| GPS U5                        | 672-MAX-M10M-00BCT-ND | MAX-M10M-00B | [Link](https://www.digikey.com/en/products/detail/u-blox/MAX-M10M-00B/15712905?gclsrc=aw.ds&gad_source=1&gad_campaignid=20228387720&gbraid=0AAAAADrbLljvJ-1I-1_NaWb_rzqx7soxi&gclid=CjwKCAiAhqHXBhAXEiwATbksU7LjIfOxw2qxhTWNShfTg9Bl4JaITFYMsg_SCnPCYULTqsRj5095vRoCYRoQAvD_BwE)        | $7.86  | 1        | $7.86           |                      |
| IMU U7                       |   IMU ACCEL/GYRO I2C/SPI 14LGA | BMI323 | [Link](https://www.digikey.com/en/products/detail/bosch-sensortec/BMI323/16719593)          | $3.91  | 1        | $3.91           |                      |
| Magnetometer U3              | 1267-MMC5983MACT-ND      | MMC5983MA | [Link](https://www.digikey.com/en/products/detail/memsic-inc/MMC5983MA/10452795)          | $3.32  | 1        | $3.32            |                      |
| microSD Reader J4            | 2223-MSD-3-ACT-ND |  MSD-3-A        | [Link](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/MSD-3-A/21799535)          | $0.57  | 1        | $0.57            |                      |
| Pressure Sensor  U4           | 828-BMP384CT-ND | BMP384         | [Link](https://www.digikey.com/en/products/detail/bosch-sensortec/BMP384/13681277)          | $3.81  | 1        | $3.81           |                      |
| MCU U6             | 497-STM32G474RET6-ND | STM32G474RET6  | [Link](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32G474RET6/10326780)          | $10.70 | 1        | $10.70           |          |

<br>
<br>

# Analysis of Crucial Design Decisions

The PCB subsystem is responsible for interconnecting every component through signal traces while distributing and regulating power from the external battery throughout the board. The following design decisions are based on the project specifications and constraints.

1. Physical Stackup, Traces, and Protocols

   - The PCB will utilize a multilayer design to organize and isolate sensitive signal traces, minimizing crosstalk and electromagnetic interference (EMI) while separating power traces.
   - Since the majority of components are SMDs, vias will be extensively used to connect traces between layers and prevent routing collisions or overlaps.
   - All I2C devices will share common SDA (data) and SCL (clock) lines with associated pull-up resistors. The pull-up resistor values have not yet been calculated due to time constraints.
   - The microSD card slot is the only peripheral utilizing the SPI communication protocol and will be interfaced directly with the MCU.
   - The GPS module supports both UART and I2C communication. UART will be used as the primary communication protocol but has extra test point pads pre-traced for I2C support.
   - Integration with the power subsystem will include filtering components such as capacitors, inductors, and a Pi filter to reduce noise and improve power quality.
   - PCB trace widths will be designed based on a maximum allowable temperature rise of 10°C and verified using a trusted trace-width calculator. [7]

2. Physical Integration with Enclosure

   - The PCB will be mounted to the enclosure using standoffs and screws.
   - M3 or M4 mounting hardware will most likely be used for securing the PCB to the enclosure.
   - The microSD card slot and USB-C connector will be positioned along the internal edge of the enclosure to allow user access through a waterproof cover.
   - The PCB dimensions will be approximately **74 mm × 47 mm**, allowing it to fit within the **84 mm × 57 mm** internal enclosure area.

3. Manufacturing [6]

   - PCB manufacturing recommendations will be coordinated with Valinor and Team 3. Fabrication will most likely be completed through JLCPCB or PCBWay.
   - Where possible, additional spacing will be maintained between traces and components to improve manufacturability and reliability.
   - Standard PCB layout practices, including trace angles greater than 45 degrees and balanced copper plane distribution, will be followed.
   - Design for Manufacturability (DFM) guidelines will be adhered to, with all design rules exceeding the minimum manufacturable tolerances.


<br>
<br>

## Limitations
This section is dedicated to the tasks that were incomplete due to development time, part availability, or time constraints.
*All incomplete tasks will be addressed in Capstone 2*
  
   1. Subsystem Schematics
      - A singular rectangular zone labeled *Power System* is placed where the circuitry for the power system should go. The power system subsystem document has this circuit diagram.
      - Small component values have not been fully completed due to testing limitations and time constraints.
      - Pressure Sensor component schematic has not been completed, and the circuitry has not been verified due to testing time constraints. 
   2. PCB Design
      - Traces were not connected in Kicad due to time constraints
      - Filtering components are not currently listed in the schematics nor any calculations have been made to find values for filtering components.     
<br>

## References

[1] MEMSIC. (2019). *MMC5983MA three-axis magnetic sensor datasheet (Rev. A)* [Data sheet]. https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/333/MMC5983MA_RevA_4-3-19.pdf

[2] Texas Instruments. (2022). *TMP117 high-accuracy, low-power, digital temperature sensor with SMBus™- and I2C-compatible interface (Rev. D)* [Data sheet]. https://www.ti.com/lit/ds/symlink/tmp117.pdf

[3] Bosch Sensortec. (2024). *BMI323 inertial measurement unit: Data sheet* (BST-BMI323-DS000-13). https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmi323-ds000.pdf

[4] Tag-Connect LLC. (n.d.). *TC2030-CTX: 6-pin cable with retaining legs* [Data sheet]. https://s3.amazonaws.com/snapeda/datasheet/TC2030-CTX_Tag-Connect_LLC.pdf

[5] STMicroelectronics. (2024). *STM32G474xB, STM32G474xC, STM32G474xE: Arm® Cortex®-M4 32-bit MCU+FPU, 170 MHz/213 DMIPS, 128 KB SRAM, rich analog, math accelerator, 184 ps 12-channel high-resolution timer* [Data sheet]. https://www.st.com/resource/en/datasheet/stm32g474cb.pdf

[6] HT Global Circuits Team. (2026, September 28). PCB routing? Routing tips & rules for reliable manufacturable PCB boards. HT Global Circuits. https://www.htglobalcircuits.com/blog/4-simple-tips-efficient-pcb-routing/

[7] DigiKey Electronics. (n.d.). PCB trace width conversion calculator. DigiKey. https://www.digikey.com/en/resources/conversion-calculators/conversion-calculator-pcb-trace-width
