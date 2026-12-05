# Detailed Design - Power Subsystem 

## Function of the Subsystem

&emsp; &emsp; The Power Subsystem (PS) is the power managment and distribution system for the Data Logger (DL). The PS supplies a continuous 3.3V DC source to the rest of the DL from the battery and charges the battery when supplied with a quality external voltage source. The PS regulates the DL's power into the battery, the power out of the battery, and the power into the other subsystems: Printed Circuit Board System​, Microcontroller System​, and Data Analysis & Storage System​. The PS activates the supply when the switch is turned on and must power down when the switch is turned off without losing or currupting data. When the DL is plugged in via a USB-C is will charge the battery quickly. The PS must be able to supply continuous power to the DL for over 24 hours. The PS must follow applicable safety regulations and constraints. 
     
<br><br>

## Specifications and Constraints

### Specifications

#### The Power Subsystem shall provide power to the DL from an onboard battery with enough charge to run for 24 hours without being recharged.

  - The DL, being a mobile, versatile device, cannot be frequently powered from mains voltages. Therefore the DL must have an onboard battery. The DL will also need to have a long enough battery life in the battery to last a number of missions without recharge while in the field. 24 hours of use ample time to be reliably used in the field for multiple mission in a row.

#### The Power Subsystem shall provide 3.3 volts and the specified current to the MCU and sensors without risk of overcurrent or overvoltage to the MCU, sensors, or Battery.

  - The MCU and sensors chosen for this solution have a low operating voltage range making 3.3V ideal for the system. A voltage too low will lead to sensor failure or failure in the microcontroller. A voltage or current too high can also permanently damage components and endanger to the user. The battery chosen for this device must have a voltage and current rating high enough to meet the 3.3V and current ratings for each component.

#### The Power Subsystem shall activate the DL when the switch is turned on and must power down when the switch is turned off without losing or currupting data. 

  - A common issue encountered when simulating solutions was losing and corrupting data when the switch was turned off. In cases where the switch is deactivated while data is logging the PS must conclude the writing process and ensure all the files logged are safe before deactivating.

### Constraints

&emsp; &emsp;The data logger has a number of constraints specific to the power subsystem. These come from published industry standards and regulations as well as other subsystem requirements among other things. 

- The PS shall conform to IEEE standards for thermal dissipation and handheld devices [1]

- The PS shall ensure the module and battery are properly grounded, avoiding electrical shorts or shock as laid out in Article 250 of NFPA 70 [2]

- The PS shall use a low voltage battery (<50V) to follow general low voltage electronics protocol and regulation

- The PS shall adhere to, in accordance with the $3000 budget, leaving plenty of budget overhead for development, testing, and manufacturing of other systems.

- The PS shall reduce power disipation when possible as to not interfere with temperture readings of the environment.
  
<br><br>

## Overview of Proposed Solution

The Power System will be housed directly on the PCB with the MCU and sensors. The proposed solution for the Power System uses five subsystems: 

### USB-C Subsystem
&emsp; &emsp;The USB-C Subsystem takes power from an external power source via a USB-C port and sends it into the Input/Output Regulation Subsystem. The subsystem will consist of just a USB-C port on the PCB.

### Input/Output Regulation Subsystem
&emsp; &emsp; The Input/Output Regulation Subsystem takes power from the USB-C Subsystem or the Battery/Circuit Protection Subsystem and either charges the battery at up to 1.5A or sends power to the 3.3V Regulation Subsystem. The Input/Output Regulation Subsystem has three GPIO communication ports connected to the MCU for error detection and charge enabling. The subsystem will consist of a BQ24074GT battery charging IC as well as required resistors and smoothing capacitors for proper implementation.

### 3.3V Regulation Subsystem
&emsp; &emsp; The 3.3V Regulation Subsystem takes the power from the Input/Output Regulation Subsystem and steps it down from 3.65-4.2V to 3.3V. The subsystem will consist of a TCR2EF33 3.3V voltage regulator IC and a smoothing capacitor.

### Battery/Circuit Protection System
&emsp; &emsp; The Battery/Circuit Protection System takes power supplied from the Input/Output Regulation system and cuts the supply to the battery if the voltage is too low or both voltage and current are too high. There are additional protections from static buildup among other things. The subsystem will consist of a BQ29702DSER battery protection IC as well as two BSS214NW MOSFETs and required resistors and smoothing capacitors. The subsystem will also be attached directly to a Jauch Quartz 3000mAh 3.7V battery.

### Safe Disable Circuit
&emsp; &emsp; The Safe Disable Circuit takes the power from the 3.3V Regulation Subsystem and if the switch is on or the MCU is enabling the power, the Safe Disable Circuit will keep the DL running. If the switch is turned off, intentionally or by mistake, the DL will stay powered until the data has concluded writing and the MCU disables the power. This is implimented via an or gate attached to the gate of a MOSFET that will let current pass to the DL subsystems when the gate reads a one value. The subsystem will consist of the actual switch, a 74HC32 or gate, and a BSS214NW MOSFET.

<br><br>

## Interface with Other Subsystems

&emsp; &emsp; The Power Subsystem supplies the power into the other subsystems: Printed Circuit Board System​, Microcontroller System (MCU)​, and Data Analysis & Storage System​. The Power Subsystem is housed on the PCB Subsystem along with the other electrical subsystems. The only subsystem the Power Subsystem takes data input or output from is the MCU.

### MCU Data Inputs

- The Power Subsystem takes two inputs from the MCU. The first input is Charge Enable. When the MCU reads that the power is good and the environment is at a reasonable temperature (i.e-20°C to 60°C, read from the temperature sensor) the MCU will enable charging. This allows the  battery to be safely charged without risk of battery failure or overheating. The second input is Power Enable. This is used in the Safe Disable Circuit. When the MCU recieves power and is writing, it enables Power Enable. When the MCU is done writing and power is turned off, the MCU disables Power Enable. This ensures that if the switch is turned off, intentionally or by mistake, the DL will stay powered until the MCU is done with the required processes. 


### MCU Data Outputs

- The Power Subsystem sends three outputs to the MCU. The first output is Switch Monitor. Switch Monitor reads from the output of the switch to see if the switch is activated or not. This is used in conjunction with Power Enable. When the switch is deactivated it will start the deactivation sequence and conclude writing data before disabling power. The second output is charging true. This is output from the BQ24074RGT IC and will read as a one when the battery is being charged and a zero when the battery is not being charged. The third output is Power Good. This is also an output from the BQ24074RGT IC. This is used in conjunction with Charge Enable. When the input power from the USB-C subsystem is within the tolerances of the circuit, the Power Good output will read as a one, otherwise it will read as a zero and the battery will not charge. This is read to assist in error detection. 


<br><br>

## Buildable Schematic 
*<div align="center">![Figure 5](../../Documentation/Electrical/Schematics/Sources/PSCircuitSchematic.png)</div>*
<p align="center">
  Figure 1. Schematic
</p>

<br><br>

## Flowchart

![Flowchart](https://hackmd.io/_uploads/HJ5DoUglQg.png)
*<div align="center">Figure 2: Flowchart</div>*

<br>

## Bill of Materials (BOM)


| Component | Manufacturer | Part # | Distributor | Distributor Part # | Cost Per ($) | Quantity | Total Cost ($) | Link |
|---|---|---|---|---|---|---|---|---|
| USB-C Port | Same Sky| UJ20-C-H-G-SMT-1-P16-TR |DigiKey|2223-UJ20-C-H-G-SMT-1-P16-TRCT-ND| $0.49 | 1 | $0.49 | [Link](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/UJ20-C-H-G-SMT-1-P16-TR/24818576?s=N4IgTCBcDaIK4GcBGACAxiAugXyA)|
| Input regulation IC | Texas Instruments | BQ24074RGTR | DigiKey | 296-38873-1-ND |2.43| 1 |2.43| [Link](https://www.digikey.com/en/products/detail/texas-instruments/BQ24074RGTR/2047269)|
| Battery protection IC* | Texas Instruments | BQ29702DSER | DigiKey | 296-39945-1-ND | $0.57 | 1 | $0.57 | [Link](https://www.digikey.com/en/products/detail/texas-instruments/BQ29702DSER/4899787) |
| 3.3v Regulator | Toshiba Semiconductor and Storage | TCR2EF33,LM(CT | DigiKey | TCR2EF33LM(CTCT-ND | $0.14 | 1 | $0.14 | [Link](https://www.digikey.com/en/products/detail/toshiba-semiconductor-and-storage/TCR2EF33-LM-CT/4503183?s=N4IgTCBcDaIMwDo4AIBqB7ANgFwIYHMBTZAJUPwFdNdt0AnEAXQF8g) |
| Transistor (Q1,Q2,Q3)* | Infineon Technologies | BSS214NWH6327XTSA1 | DigiKey | BSS214NWH6327XTSA1CT-ND | $0.37 | 3 | $1.11 | [Link](https://www.digikey.com/en/products/detail/infineon-technologies/BSS214NWH6327XTSA1/5959965?s=N4IgjCBcoKwOwAYqgMZQGYEMA2BnApgDQgD2UA2iAMxyIAsAnCALrEAOALlCAMocBOASwB2AcxABfYgDYEADmQg0kLHiKkKIGDAR0IxbQhgLiDBNLDGQxOXW21rWnRceHpAJhbsukXgJHiUuAMckzQShg4BMRkkJRIzEEAtJ7hygIAruqxlDAsEgVAA) |
| Battery | Jauch Quartz | LP705176JS+PCM+2 WIRES 70MM | DigiKey | 1908-LP705176JS+PCM+2WIRES70MM-ND | $21.59 | 1 | $21.59 | [Link](https://www.digikey.com/en/products/detail/jauch-quartz/LP705176JS-PCM-2-WIRES-70MM/9560997?gclsrc=aw.ds&gad_source=4&gad_campaignid=20243136172&gbraid=0AAAAADrbLlismywxQ7WURthfyVpzAM9U-&gclid=CjwKCAiAhqHXBhAXEiwATbksU_NHZMns89RoSdnLlWYQi7C6qBOYp1QBK97-6_Af1sXxuTq03ZkZBhoCb-4QAvD_BwE) |
| Or Gate* | Texas Instruments | SN74HC32DR | DigiKey | 296-1199-1-ND | $0.40 | 1 | $0.40 | [Link](https://www.digikey.com/en/products/detail/texas-instruments/SN74HC32DR/276842?s=N4IgjCBcoEwCwHYqgMZQGYEMA2BnApgDQgD2UA2iAMwAcMViIAusQA4AuUIAyuwE4BLAHYBzEAF9iYAJw1pyEGkhY8RUhRAAGZuMkgYGhHAAWaJuKA) |
| Switch* | Würth Elektronik | 450404015514 | DigiKey | 732-13665-1-ND | $0.80 | 1 | $0.80 | [Link](https://www.digikey.com/en/products/detail/w%C3%BCrth-elektronik/450404015514/9950812) |
| R1| YAGEO|RC0805JR-07620RL |Digikey |311-620ARCT-ND |$0.10 | 1|$0.10 | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805JR-07620RL/728357?s=N4IgjCBcpgTAnBaIDGUBmBDANgZwKYA0IA9lANogDM8VsAHCALrEAOALlCAMrsBOASwB2AcxABfYrAAM9AKxRQaSFjxFSFEADYZAAgDyACwC2uZm06QQAVSED2%2B9AFl8mXAFc%2B%2BCZJCxNstJyujrSuiQmzOJAA)|
| R2| Stackpole Electronics Inc| RMCF0805JT1K10| Digikey | RMCF0805JT1K10CT-ND| $0.10| 1| $0.10|[Link](https://www.digikey.com/en/products/detail/stackpole-electronics-inc/RMCF0805JT1K10/1757802?s=N4IgjCBcpgTAnBaIDGUBmBDANgZwKYA0IA9lANogDM8VsAHCALrEAOALlCAMrsBOASwB2AcxABfYrAAM9AKxRQaSFjxFSFcADowAAgDWAeQAWAW1zM2nSCACqQge0PoAsvky4Arn3wTJIWE1ZaTldMB19ZnEgA) |
| R3|KOA Speer Electronics, Inc.|RK73H2ATTD1002F |Digikey |2019-RK73H2ATTD1002FCT-ND|$0.10| 1|$0.10|[Link](http://digikey.com/en/products/detail/koa-speer-electronics-inc/RK73H2ATTD1002F/10234111?s=N4IgTCBcDaIAwA44FYAEAnApgZwJbYBcB7dEAXQF8g) |
| R4| YAGEO| RC0805FR-07330RL| Digikey| 311-330CRCT-ND| $0.10| 1| $0.10| [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-07330RL/727866?s=N4IgjCBcpgTAnBaIDGUBmBDANgZwKYA0IA9lANogDM8VsAHCALrEAOALlCAMrsBOASwB2AcxABfYrAAM9AKxRQHLgFUhA9gHl0AWXyZcAVz74QxQ100ALALa4zIG8K5Uq0hzcwAPF24mSQWAoQWWk5AAITXAFcdhI%2BZnEgA)|
| R5,R6,R7| YAGEO| RC0805FR-072K2L|Digikey |311-2.20KCRCT-ND|$0.10|3 |$0.30 | [Link](https://www.digikey.com/en/products/detail/yageo/RC0805FR-072K2L/727676?s=N4IgjCBcpgTAnBaIDGUBmBDANgZwKYA0IA9lANogDM8VsAHCALrEAOALlCAMrsBOASwB2AcxABfYrAAM9AKxRQHLgFUhA9gHl0AWXyZcAVz74QxQ100ALALa4zIG8K6wZ0hzcwAPF24mSQWAoQWWk5AAITXAFcdhI%2BZnEgA)|
| C1,C4| Samsung Electro-Mechanics| CL32B105KBHNNNE|Digikey|1276-1811-1-ND |$0.29 |2 |$0.58 |[Link](https://www.digikey.com/en/products/detail/samsung-electro-mechanics/CL32B105KBHNNNE/3887469?s=N4IgjCBcpgbFoDGUBmBDANgZwKYBoQB7KAbRAA4AWS2ABhAF0CAHAFyhAGVWAnASwB2AcxABfAmACc5SQhDJI6bPiKkQ9BuJAAmWpVnQQbDgFUBfVgHkUAWRxosAVx44QBRxwCtAMTcgAtoIcEAT%2BaAAewWJa2mpg2mC0AASIaMxoiBaEPIyiQA) |
| C2|Taiyo Yuden |EMK325B7475KN-T | Digikey|587-1392-1-ND |$0.55|1|$0.55|[Link](https://www.digikey.com/en/products/detail/taiyo-yuden/EMK325B7475KN-T/930743?s=N4IgjCBcpgLFoDGUBmBDANgZwKYBoQB7KAbRAHZYBWMKkAsABgA5KAme8KgTjdnJABdAgAcALlBABlMQCcAlgDsA5iAC%2BDAGwIQySOmz4ipEM1ixNjIaImRpcpao0g2jWNx3jJAVUXyxAPIoALI4aFgArrI4nBGSAK0AYpwAtkqSsAB0AgQpaAAeGdnqBAC0HNC6UHIRRsSQZHQEHoLOpR6VejV1JhCtzhVkYGxMAASIaCJoiP6EskJqQA) |
| C3| KEMET| C1210C104KCRACTU| Digikey|399-C1210C104KCRACTUCT-ND |$0.65|1 |$0.65|[Link](https://www.digikey.com/en/products/detail/kemet/C1210C104KCRACTU/3084015?s=N4IgTCBcDaIIxjgBgARwK0DEQF0C%2BQA) |
| Total ||||||21|$30.01||


<br>

*Specific component part subject to change
<br><br>

## Analysis

### Power Usage (Charging)

&emsp; &emsp; The input regulation chip chosen for the solution Can charge the battery at up to 1.5A. The IC charges the batteries at 4.4V, making the maximum power usage while charging 6.6W [3]. Not all of this power is  dissipated into heat so this level of power consumption and thermal dissipation is far below the IEEE standards for handheld devices. This wattage is completely reasonable for this type of circuit. 

### Current Usage (Recording Data)

&emsp; &emsp; The battery chosen is a 3.7v 3000mAh rechargeable LiPo battery. With the DL needing to stay powered for 24 hours, the battery has a max current demand of 125mA. This level of power consumption and thermal dissipation is far below the IEEE standards for handheld devices. The max current demand per component is as follows: 


|Component|Current Draw|
|---|---|
|LED|20 mA|
|MCU|56 mA|
|Pressure Sensor|3.4 µA|
|Magnetometer|450 µA|
|IMU| 790 µA|
|GPS|4.5 mA|
|Temperature Sensor|220 µA|
|3.3V Regulator|60 µA|
|Battery Protection IC|4µA|
|Input Regulation IC|31.5mA|
|||
|Total|113.53mA|

&emsp; &emsp; With a total current demand of about 113.53mA, we can expect the data logger to run for about 26 hours without being recharged. This means the DL will be able to run for the required 24 hours when the DL is charged to at least 90%. The power consumption dissipated into heat can be calculated and accounted for for error in the temperature reading. 


<br><br>

## References

[1] IEEE, “Handheld Devices,” IEEE Technology Navigator, 2026. https://technav.ieee.org/topic/handheld-devices/ (accessed Oct. 22, 2026).  

[2] National Fire Protection Association and National Fire Protection Association. National Electrical Code Committee, "Article 250," NEC 2017: NFPA 70 National Electrical Code. Quincy, Ma: National Fire Protection Association, 2016.  

[3] I. Texas Instruments, “BQ2407x Standalone 1-Cell 1.5-a Linear Battery Charger With PowerPath.” Oct. 2021. Accessed: Dec. 04, 2026. [Online]. Available: https://www.ti.com/lit/ds/symlink/bq24074.pdf?HQS=dis-dk-null-digikeymode-dsf-pf-null-wwe&ts=1796444546888 