# Detailed Design - Power Subsystem 

## Function of the Subsystem

The Power Susbsystem (PS) is the power managment and distribution system for the Data Logger (DL). The PS regulates the DL's power into the battery, the power out of the battery, and the power into the other subsystems (Data ). 

This segment should elucidate the role of the subsystem within the entire system, detailing its intended function, aligned with the conceptual design.

<br><br>

## Specifications and Constraints

### Specificaitions

- The DL shall have an onboard battery with enough charge to run for 24 hours without being recharged

- 

- 

### Constraints

- The DL shall conform to IEEE standards for thermal dissipation and handheld devices [13]

- The DL shall ensure the module and battery are properly grounded, avoiding electrical shorts or shock as laid out in Article 250 of NFPA 70 [14]

- The DL shall use a low voltage battery (<50V) to follow general low voltage electronics protocol and regulation


For instance, constraints can stem from physics-based limitations or requirements, subsystem prerequisites, standards, ethical considerations, or socio-economic factors.

<br><br>

## Overview of Proposed Solution

Describe the solution and how it will fulfill the specifications and constraints of this subsystem.

<br><br>

## Interface with Other Subsystems

Provide detailed information about the inputs, outputs, and data transferred to other subsystems. Ensure specificity and thoroughness, clarifying the method of communication and the nature of the data transmitted.

microcontroller - battery voltage out
PCB - power from the USB-C
PCB - RGBLED
Sensors - temperature

<br><br>

## Buildable Schematic 

Integrate a buildable electrical schematic directly into the document. If the diagram is unreadable or improperly scaled, the supervisor will deny approval. Divide the diagram into sections if the text and components seem too small.

The schematic should be relevant to the design and provide ample details necessary for constructing the model. It must be comprehensive so that someone, with no prior knowledge of the design, can easily understand it. Each related component's value and measurement should be clearly mentioned.

<br><br>

## Printed Circuit Board Layout

Include a manufacturable printed circuit board layout.

<br><br>

## Flowchart

![Flowchart](https://hackmd.io/_uploads/HJ5DoUglQg.png)


<br>

## Bill of Materials (BOM)


| Component | Manufacturer | Part # | Distributor | Distributor Part # | Cost Per ($) | Quantity | Total Cost ($) | Link |
|---|---|---|---|---|---|---|---|---|
| USB-C Port | Same Sky| UJ20-C-H-G-SMT-1-P16-TR |DigiKey|2223-UJ20-C-H-G-SMT-1-P16-TRCT-ND| $0.49 | 1 | $0.49 | [Link](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/UJ20-C-H-G-SMT-1-P16-TR/24818576?s=N4IgTCBcDaIK4GcBGACAxiAugXyA)|
| Input regulation IC | Texas Instruments | BQ24074RGTR | DigiKey | 296-38873-1-ND |2.43| 1 |2.43| [Link](https://www.digikey.com/en/products/detail/texas-instruments/BQ24074RGTR/2047269)|
| Battery protection IC* | Texas Instruments | BQ29702DSER | DigiKey | 296-39945-1-ND | $0.57 | 1 | $0.57 | [Link](https://www.digikey.com/en/products/detail/texas-instruments/BQ29702DSER/4899787) |
| 3.3v Regulator | Toshiba Semiconductor and Storage | TCR2EF33,LM(CT | DigiKey | TCR2EF33LM(CTCT-ND | $0.14 | 1 | $0.14 | [Link](https://www.digikey.com/en/products/detail/toshiba-semiconductor-and-storage/TCR2EF33-LM-CT/4503183?s=N4IgTCBcDaIMwDo4AIBqB7ANgFwIYHMBTZAJUPwFdNdt0AnEAXQF8g) |
| Transistor* | Infineon Technologies | BSS214NWH6327XTSA1 | DigiKey | BSS214NWH6327XTSA1CT-ND | $0.37 | 3 | $1.11 | [Link](https://www.digikey.com/en/products/detail/infineon-technologies/BSS214NWH6327XTSA1/5959965?s=N4IgjCBcoKwOwAYqgMZQGYEMA2BnApgDQgD2UA2iAMxyIAsAnCALrEAOALlCAMocBOASwB2AcxABfYgDYEADmQg0kLHiKkKIGDAR0IxbQhgLiDBNLDGQxOXW21rWnRceHpAJhbsukXgJHiUuAMckzQShg4BMRkkJRIzEEAtJ7hygIAruqxlDAsEgVAA) |
| Battery | Jauch Quartz | LP705176JS+PCM+2 WIRES 70MM | DigiKey | 1908-LP705176JS+PCM+2WIRES70MM-ND | $21.59 | 1 | $21.59 | [Link](https://www.digikey.com/en/products/detail/jauch-quartz/LP705176JS-PCM-2-WIRES-70MM/9560997?gclsrc=aw.ds&gad_source=4&gad_campaignid=20243136172&gbraid=0AAAAADrbLlismywxQ7WURthfyVpzAM9U-&gclid=CjwKCAiAhqHXBhAXEiwATbksU_NHZMns89RoSdnLlWYQi7C6qBOYp1QBK97-6_Af1sXxuTq03ZkZBhoCb-4QAvD_BwE) |
| Or Gate* | Texas Instruments | SN74HC32DR | DigiKey | 296-1199-1-ND | $0.40 | 1 | $0.40 | [Link](https://www.digikey.com/en/products/detail/texas-instruments/SN74HC32DR/276842?s=N4IgjCBcoEwCwHYqgMZQGYEMA2BnApgDQgD2UA2iAMwAcMViIAusQA4AuUIAyuwE4BLAHYBzEAF9iYAJw1pyEGkhY8RUhRAAGZuMkgYGhHAAWaJuKA) |
| Switch* | Würth Elektronik | 450404015514 | DigiKey | 732-13665-1-ND | $0.80 | 1 | $0.80 | [Link](https://www.digikey.com/en/products/detail/w%C3%BCrth-elektronik/450404015514/9950812) |
| Total ||||||10|$27.53||

<br>

*Specific component part subject to change
<br><br>

## Analysis

Deliver a full and relevant analysis of the design demonstrating that it should meet the constraints and accomplish the intended function. This analysis should be comprehensive and well articulated for persuasiveness.
<br><br>

## References

[1]

[2]

[3]


###### General Requirements for the Document (delete this)

The document should include:

- Explanation of the subsystem’s integration within the overall solution
- Detailed specifications and constraints specific to the subsystem
- Synopsis of the suggested solution
- Interfaces to other subsystems
- 3D models of customized mechanical elements*
- A buildable diagram*
- A Printed Circuit Board (PCB) design layout*
- Analysis of crucial design decisions

*Note: These technical documentation elements are mandatory only when relevant to the particular subsystem.

 If the component is included in your schematic diagram, ensure inclusion of the component name on the BOM (i.e R1, C45, U4).

- How the specific subsystem integrates within the broader solution
- The constraints and specifications relevant to the subsystem
- The rationale behind each crucial design decision
- The procedure for constructing the solution

at least one constraint stemming from standards, ethics, or socio-economic factors.
