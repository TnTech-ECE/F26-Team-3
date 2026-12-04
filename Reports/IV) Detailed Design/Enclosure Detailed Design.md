# Enclosure Subsystem: Detailed Design
- The procedure for constructing the solution

## Function of the Subsystem

&emsp; &emsp; With the enclosure subsystem, the goal is to achieve the IP67 rating that is in the specifications for the project while allowing the Data Logger to properly function [1]. If the enclosure does not accomplish this rating, then there is no purpose to the enclosure. While it is not as complicated to develop, it takes many considerations to ensure that there is enough space in the enclosure and systems function while being inside the enclosure.

The function of the enclosure subsystem is explained in the following shall statements
- The subsystem shall enclose and secure all other subsystems by providing protection and structure for easy accessibility and intuitive field implementation.**
- The enclosure shall provide a waterproof casing capable of withstanding water and dust from weather and environmental conditions.
- All components inside the enclosure shall be secured to allow for mobility of the DL.
- The enclosure shall provide accessibility for troubleshooting and repairing every component.

## Specifications and Constraints

The following shall statements comprise the constraints and specifications of the enclosure.

### Specifications
1\. Physical Limitations
- The enclosure shall weight less than 500g in mass.
- The enclosure shall be able to easily mount to the outside of Unmanned Vehicles.
- The DL shall be wallet sized (Approx. 2in x 3in x 4in.)

2\. Enclosure Purposes
- The enclosure shall hinder insects from accessing the interior by protecting any exterior penetration.
- The enclosure shall allow for easy access for interchanging parts to promote modularity and flexibility in field applications.
- All components shall be secured using appropriately sized screws for sustainable mounting.

3\. Materials Utilized
- The enclosure shall implement waterproof grommets or liquid seal with tight fittings at every point of exterior penetration to create a consistent seal using EPDM cord.
- All 3-D printed parts shall be made of ABS Filament.

### Constraints
1\. General Operation Constraints
- The enclosure subsystem shall not exceed a cost of $200
- The DL shall have a large operating temperature range (-20ºC ~ 60ºC)

2\.	Standards and Safety Constraints
- The enclosure shall be protected against water and dust from any side of the enclosure as reflected by an IP 67 Rating [1].
- The DL shall avoid hazardous materials in accordance with the Federal Hazardous Substances Act [2] 
- The DL shall ensure the module and battery are properly grounded, avoiding electrical shorts or shock as laid out in Article 250 of NFPA 70 [3] 

## Overview of Proposed Solution

*Describe the solution and how it will fulfill the specifications and constraints of this subsystem.*

&emsp; &emsp; For the enclosure, the proposed solution for the enclosure involves using a 3D printer to make custom parts that will all come together to make the enclosure. In addition, there are extra components like screws, inserts, and a USB Port for power as a couple of examples. 

## Interface with Other Subsystems

*Provide detailed information about the inputs, outputs, and data transferred to other subsystems. Ensure specificity and thoroughness, clarifying the method of communication and the nature of the data transmitted.*

## 3D Model of Custom Mechanical Components

*Should there be mechanical elements, display diverse views of the necessary 3D models within the document. Ensure the image's readability and appropriate scaling. Offer explanations as required.*

*<div align="center">![Figure 1](https://hackmd.io/_uploads/ByeNcHkgXx.png)</div>*
*<div align="center">Figure 1: Enclosure Base 1</div>*

*<div align="center">![Figure 2](https://hackmd.io/_uploads/BJGdpSJlQl.png)</div>*
*<div align="center">Figure 2: Enclosure Base 2</div>*

*<div align="center">![Figure 3](https://hackmd.io/_uploads/HJOJCrygmx.png)</div>*
*<div align="center">Figure 3: Enclosure 1</div>*

*<div align="center">![Figure 4](https://hackmd.io/_uploads/SJHr0SJxQx.png)</div>*
*<div align="center">Figure 4: Enclosure 2</div>*

*<div align="center">![Figure 5](https://hackmd.io/_uploads/BkDoArJg7g.png)</div>*
*<div align="center">Figure 5: Enclosure 3</div>*

*<div align="center">![Figure 6](https://hackmd.io/_uploads/rJURCryxXl.png)</div>*
*<div align="center">Figure 6: Enclosure 4</div>*

*<div align="center">![Figure 7](https://hackmd.io/_uploads/SkTSk8kl7g.png)</div>*
*<div align="center">Figure 7: Enclosure Lid</div>*

*<div align="center">![Figure 8](https://hackmd.io/_uploads/SyLY18yxXl.png)</div>*
*<div align="center">Figure 8: Enclosure Screw Mount</div>*

## BOM

Component | Manufacturer | Part # | Distributor| Distributor # | Cost Per ($) | Quantity | Total cost ($) | Purchasing Link
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Screws **8mm** | Unknown | Unknown | McMaster-Carr | 92467A217 | 0.20 | 50 | 10.03 | [Link](https://www.mcmaster.com/92467A217/) |
| Screws **10mm** | Unknown | Unknown | McMaster-Carr | 92467A219 | 0.21 | 50 | 10.40 | [Link](https://www.mcmaster.com/92467A219/) |
| Threaded Inserts | Unknown | Unknown | McMaster-Carr | 94459A160 | 0.24 | 50 | 11.73 | [Link](https://www.mcmaster.com/94459A160/) |
| 2mm EPDM Durometer 70A Round Cord | USA Industrials, Inc. | ZUSA-RC-1165 | United States Plastic Corp | 102110 | 29.37 | 1 | 29.37 | [Link](https://www.usplastic.com/catalog/item.aspx?itemid=170921&v1=&v7=&gad_source=1&gad_campaignid=23497416231&gbraid=0AAAAAD_wVCaBX2YF7l04sk5RXZlmlxgBX&gclid=Cj0KCQiA_bnYBhDcARIsANd3ZIpy1qQoU8jaafYajfZZeRWfVvLo_qKI_ePcq_iKiCCbbwdC0uS2ZGIaAgKNEALw_wcB) |
| ABS Filament | Unknown | Unknown | McMaster-Carr | 1317N537 | 45.00 | 2 | 90.00 | [Link](https://www.mcmaster.com/1317N537/) |

Total Cost for the Enclosure: $ 151.53

Din Rails are a consideration, but at this current stage in the project, we have not nailed down the details for this as a grounding system for the DL. This will help fulfill the constraint of properly grounding the DL when it is implemented.

## Analysis

*Deliver a full and relevant analysis of the design demonstrating that it should meet the constraints and accomplish the intended function. This analysis should be comprehensive and well articulated for persuasiveness.*

## References
[1] International Electrotechnical Commission, “IP Ratings | IEC,” www.iec.ch, 2024. https://www.iec.ch/ip-ratings (accessed Oct. 21, 2026).

[2] “Federal Hazardous Substances Act (FHSA) Requirements,” CPSC.gov, Apr. 04, 2016. https://www.cpsc.gov/Business--Manufacturing/Business-Education/Business-Guidance/FHSA-Requirements (accessed Oct. 09, 2026).

[3] National Fire Protection Association and National Fire Protection Association. National Electrical Code Committee, "Article 250," NEC 2017: NFPA 70 National Electrical Code. Quincy, Ma: National Fire Protection Association, 2016. 
