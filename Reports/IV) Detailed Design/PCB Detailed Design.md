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
   - The PCB shall have enough room to support all components and circuitry from the other subsystems and the physical dimensions shall cater to the available size of the enclosure.

# Overview of Proposed Solutions

In the efforts of testing components with breakout boards, the PCB will utilize similar circuit layouts to the breakout boards and follow the component manufacturer's recommended circuitry in the data sheets. The team members responsible for testing the breakout boards will document and communicate the protocols used as well as the pins utilized on the testing MCU board. Prototype PCB models will be designed with plenty of expansion pins from the MCU and other components. Test points will be utilized at each power rail connection between components as well as extra traces to allow components to run off multiple supported protocols via bridging test point connections if needed for diagnostics.

# Interface With Other Subsystems

1. Power Subsystem

   - Includes the battery, battery terminal connector, power regulation components, and power hold/brown out components.
   - This subsystem will have its own dedicated area on the PCB that includes the above listed.
   - Will serve as the main power input for the entire PCB and will utilize noise filtering techniques and components so the other components will not be subjected to interference.

   a. Inputs include the power input from the JST connector that is connected to the battery through the power regulation components such as the battery management chip, the 3.3V regulator chip, and the power hold/brown out circuitry as well as the ground plane traces. Circuitry to power the power status indicator LED.

   b. Outputs include the 3.3V power rails to power onboard components such as the SD Card Holder, IMU, MCU, GPS, Temp Sensor, Magnetometer, and Pressure Sensor. Power expansion pins will be implemented for an external power output for diagnostics.

# Printed Circuit Board Layout
  This section includes the PCB schematics of individual components as well as a zoning layout for the location of the components. All components running off the I2C protocol will share the same data and clock pins via MCU. Pins labeled as VDD are connected to the main 3.3V power rail and pins labelled VDDIO are connected to the PI Filter which is powered through the main 3.3V power rail. 

# Build of Materials

| Part Type | Part # | Link | Price | Quantity | Total Price | Comments |
|-----------|---------|------|------:|---------:|------------:|----------|
| Capacitor C2 | 445-6105-1-ND | [Link](https://www.digikey.com/en/products/detail/tdk/C4532X7R1C106K230KM/2443582?gclsrc=aw.ds&gad_source=1&gad_campaignid=20403178757&gbraid=0AAAAADrbLljWb5dF4g8tULJ0VvvagEaA1&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx41HYJMRObZIERba9c4aR15xK_cpN_W3PK4qtwnIIGxFUMmdyeeMiIaAk70EALw_wcB) | $0.657 | 10 | $6.57 | |
| Capacitor C3,C4 | 490-1867-1-ND | [Link](https://www.digikey.com/en/products/detail/murata-electronics/GRM32DR71E106KA12L/586590?gclsrc=aw.ds&gad_source=1&gad_campaignid=20509818233&gbraid=0AAAAADrbLlhz7Pyd69qDGNT0EuHsHL-Jp&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx6CYJ3kqxPsbnORxnCGyTNcY3Q5Kz6QsfZb_VCEPkiIeeXMTfZ0xwAaAs9kEALw_wcB) | $0.98 | 10 | $9.80 | |
| Capacitor C1,C5-C9 | 490-11965-1-ND | [Link](https://www.digikey.com/en/products/detail/murata-electronics/GRJ43DR72J104KWJ1L/4359778?gclsrc=aw.ds&gad_source=1&gad_campaignid=20509818233&gbraid=0AAAAADrbLlhz7Pyd69qDGNT0EuHsHL-Jp&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx6DjyQ8x3VSl8CQnbzhYsTy6-F_8Cc58CaJZSZ4kpTj_opIon8h_ykaAkDKEALw_wcB) | $1.04 | 10 | $10.42 | |
| Resistor R1,R2,R5,R6 | 13-RC0805JR-131KLCT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805JR-131KL/13694121?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx56K-VLEExj-kuuAgilIv3w2I3OnlFCtDi749swJ8mHmR2X7sBK3rIaAkM4EALw_wcB)| $0.04 | 10 | $0.35 | |
| Resistor R3,R4 | YAG1239CT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RT0805FRE0710KL/1078908?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4t9X8LYKBTVeL6TQ61MX1DpdL5-AXFA04EEZEH2tJ_oJPNKQkBnZAaAh_cEALw_wcB) | $0.03 | 10 | $0.25 | |
| Resistor R5,R6 | 13-RC0805FR-132KLCT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-132K2L/13694158?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4hMcsWJFU8uVwXRqbB22hmsiwKlWVu7HpbXhQ85ofeERLBafPZ81MaArISEALw_wcB) | $0.04 | 10 | $0.38 | |
| Resistor R5,R6 | 13-RC0805FR-134K7LCT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-134K7L/13694180?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx7qgD5oTVi9xXwFLATbutMtxiuFJHUOmfwz9RRW5UNXGNnUhJowIR4aAqtiEALw_wcB) | $0.04 | 10 | $0.38 | Different values from row above |
| Resistor R7,R8 | YAG1333CT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805JR-07470RP/4935348?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx72IqoDFefBQLOePGg16zm1PauNQdy6pDrIM89sdWF7K0CDSeXKCSMaAqGHEALw_wcB) | $0.05 | 10 | $0.54 | |
| Resistor R9-R12 | 311-20.0KCRCT-ND | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-0720KL/727720?gclsrc=aw.ds&gad_source=1&gad_campaignid=20232005509&gbraid=0AAAAADrbLli62LEjUTAGInHFXaBR7jwv6&gclid=Cj0KCQiAw8TYBhCLARIsAORGCx4PK3PMrgw8SxXdvR7bi4VT4TqImCu03A7DUt40DYyPMyAIPAOyzUMaAq6_EALw_wcB) | $0.04 | 10 | $0.38 | |
| 2.54 mm Pin Header | N/A | [Link](https://www.amazon.com/dp/B0FRZW75VS?plpRedirect=mhFallback&ref=clp_cat_related_p_0) | $6.29 | 1 Kit | $6.29 | |
| Crystal Oscillator | 535-9543-1-ND | [Link](https://www.digikey.com/en/products/detail/abracon-llc/ABS07-32-768KHZ-7-T/1236859) | $0.75 | 10 | $7.47 | |
| Digital Temperature Sensor | TMP117AIDRVR   | [Link](https://www.digikey.com/en/products/detail/texas-instruments/TMP117AIDRVR/9685284)          | $6.29  | 3        | $18.87           |   |
| GPS                        | NEO MAX-M10S-00B | [Link](https://www.digikey.com/en/products/detail/u-blox/MAX-M10M-00B/15712905?gclsrc=aw.ds&gad_source=1&gad_campaignid=20228387720&gbraid=0AAAAADrbLljvJ-1I-1_NaWb_rzqx7soxi&gclid=CjwKCAiAhqHXBhAXEiwATbksU7LjIfOxw2qxhTWNShfTg9Bl4JaITFYMsg_SCnPCYULTqsRj5095vRoCYRoQAvD_BwE)        | $7.86  | 3        | $23.58           |                      |
| IMU                        | BMI323         | [Link](https://www.digikey.com/en/products/detail/bosch-sensortec/BMI323/16719593)          | $3.91  | 3        | $11.73           |                      |
| Magnetometer               | MMC5983MA      | [Link](https://www.digikey.com/en/products/detail/memsic-inc/MMC5983MA/10452795)          | $3.32  | 3        | $9.96            |                      |
| microSD Reader             | MSD-3-A        | [Link](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/MSD-3-A/21799535)          | $0.57  | 3        | $1.71            |                      |
| Pressure Sensor             | BMP384         | [Link](https://www.digikey.com/en/products/detail/bosch-sensortec/BMP384/13681277)          | $3.81  | 3        | $11.43           |                      |
| MCU              | STM32G474RET6  | [Link](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32G474RET6/10326780)          | $10.70 | 2        | $21.40           |          |
