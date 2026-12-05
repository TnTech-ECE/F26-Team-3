# <div align="center">Enclosure Subsystem Detailed Design - Team 3</div>
<div align="center">Andrew Singletary</div>
<div align="center">Tennessee Technological University Electrical and Computer Engineering</div>

## Function of the Subsystem

&emsp; &emsp; The purpose of this document is to dive into the details of the design behind the enclosure subsystem of Team 3's Data Logger. With the enclosure subsystem, the purpose is to enclose and protect all elements inside of it so that functionality is continuous in any environment. It also acts as the medium for the DL to mount to any Unmanned Vehicle that Valinor Dispatch, the sponsor of this project, wants to get information from. Valinor is particularly interested in this project to have a small profile that allows for some processing power to be delegated to other more significant parts of the vehicle.

&emsp; &emsp; With this goal in mind, this document is going to outline the dimensions that are going to accomplish this small profile as well as other features that will allow for mobility and modular capabilities. As part of doing this, it shall also provide easy accessibility for troubleshooting and repairs to any component inside the enclosure; furthermore, it will secure the components inside to prevent damage to these components. For this subsystem, it will primarily be interacting with the PCB subsystem and the power subsystem to accomplish the task of making a DL that will keep data on all environments their UV's encounter.

## Specifications and Constraints

The following shall statements comprise the specific specifications and constraints that will apply to the enclosure subsystem.

### Specifications
1\. Physical Conditions to be Met:
- The enclosure shall weight less than 500g in mass.
- The enclosure shall be able to easily mount to the outside of Unmanned Vehicles.
- The DL shall be wallet sized (Approx. 2in x 3in x 4in.)

2\. Enclosure Features to be Included:
- The enclosure shall hinder insects from accessing the interior by protecting any exterior penetration.
- The enclosure shall allow for easy access for interchanging parts to promote modularity and flexibility in field applications.
- All components shall be secured using appropriately sized screws for sustainable mounting.

3\. Materials to be Utilized:
- The enclosure shall implement waterproof grommets or liquid seal with tight fittings at every point of exterior penetration to create a consistent seal using EPDM cord.
- All 3-D printed parts shall be made of ABS Filament.

### Constraints
1\. General Operation Constraints
- The enclosure subsystem shall not exceed a cost of $200
- The DL shall have a large operating temperature range (-20ºC ~ 60ºC)

2\.	Standards and Safety Constraints
- The enclosure shall be protected against water and dust from any side of the enclosure as reflected by an IP 67 Rating [1].
- The DL shall avoid hazardous materials in accordance with the Federal Hazardous Substances Act [2].
- The enclosure shall allow the DL to be properly grounded, avoiding electrical shorts or shock as laid out in Article 250 of NFPA 70 [3].
- The process of 3D printing the enclosure subsystem shall prevent fumes from the machine as outlined by the NIOSH relating to 3D Printing Emissions and Controls [5].

## Overview of Proposed Solution

&emsp; &emsp; For the enclosure, Team 3's solution for the enclosure involves using a 3D printer to make custom parts that will all come together to make the enclosure. This method is a very common one to use in the modern day used for many different applications, which include construction, research, engineering to name a few. Because of this, there are multiple methods of 3D printing that have been developed ever since it first was used. Team 3 intends on using Fused Deposition Modeling (FDM) utilizing Acrylonitrile Butadiene Styrene (ABS) filament to print each part that the enclosure will use all printed using a Bambu Labs 3D printer. This will help allow for a durable structure from the ABS filament while staying waterproof and dustproof to fulfill the IP 67 rating [1]. In addition, this is a cheap option that allows for many different models to be printed for prototyping without worrying to keep the structure in tack of a pre-bought enclosure. Lastly, it will help contribute to being lightweight since the filament reflects this property and allows for exact dimensions to be used to design around the PCB size rather than the other way around.

&emsp; &emsp; Once the parts are all 3D printed, the next element that will be tackled is the ability to secure the DL inside the enclosure and allow for mobility of the DL. To secure the elements inside the DL, M3 screws will be used to secure these elements in place. Screws will also be utilized as the mounting mechanism to the Unmanned Vehicles Valinor Dispatch uses, but these will be using M4 screws to match the standard for Valinor's Unmanned Vehicles. These screws will go into screw threaded inserts that will be embedded into the exterior of the base of the enclosure and their vehicles with a screw mount to connect the two on each corner of the enclosure to accomplish the ability to mount the DL. There will be no inserts in the screw mounts so that the pressure caused from the screw tightening against the exteriors will further ensure the structural stability of the connection between them.

&emsp; &emsp; Lastly, there are a couple of features that will be necessary to keep the enclosure IP 67 rated while allowing for access to the DL inside [1]. To start, there will be a patch that will allow a USB-C cable to go through it to allow charging capabilities while the enclosure is closed. *The exact piece being used for this has not exactly been identified, but it will be found before the testing of the DL begins.* Also, the enclosure will have EPDM cord along the ring between the lid and base of the enclosure so that it will retain IP 67 rating while keeping the ability to open and close the enclosure. *There will be a method to open and close the enclosure like a combination of latches and hinges, but the exact elements being used for this are still being identified.*

## Interface with Other Subsystems

&emsp; &emsp; With all of this in mind, even though there is no data that is transmitted between the enclosure and any of the other subsystems, there are two major interactions that are occurring with this subsystem. The first is the connection with the power subsystem. The power subsystem needs a way to charge the battery inside without having an open hole for water to get through. To accomplish this, there will be a port that allows for it to be charged using a USB-C cable as mentioned previously, but it will block water and other elements from getting into the enclosure. *As stated previously, the details of what specifically is being used are still being worked out.*

&emsp; &emsp; The second major interaction is with the PCB subsystem. This interaction is the most important because the dimensions of the PCB have to fit inside of the enclosure without having too much space for the PCB to move around inside, but still have some breathing room for the battery to fit inside as well. When the M3 screws were mentioned previously, they were specifically mentioned related to the PCB since almost all elements are located on the PCB. They will be screwed into standoffs that will leave room below for the battery that is part of the power subsystem so it does not interfere with the sensors on the PCB. Also, there will be a mechanism for grounding to be established between the PCB and the Unmanned Vehicle it is mounted to. *Further discussions need to happen with Valinor to determine the method they like to use for this purpose.*

*Currently there is no design considerations for the SD card reader/writer to be accessible from the outside, but this will likely change.*

## 3D Model of Custom Components

*Figure 1 & Figure 2* show the base of the enclosure as designed based on the previous design considerations. There are holes that do not go all the way through on the sides for the threaded screw inserts and a hole that goes all the way through that will have some kind of port to prevent water from entering through it. In addition, there are standoffs included for the M3 screws to secure the PCB. Lastly, there is space below the standoffs for the battery to fit below the PCB. It also has rounded corners for the enclosure to look more professional. *Reminder that this will be fleshed out before testing begins. Also, reminder that there will be a grounding mechanism that will be added to these designs once this is discussed with Valinor. Lastly, there will be hinges and latches added to the model at a later date.* 

*<div align="center">![Figure 1](https://hackmd.io/_uploads/SJaqq-Wxmg.png)</div>*
*<div align="center">Figure 1: Enclosure Base Side View</div>*

*<div align="center">![Figure 2](https://hackmd.io/_uploads/SJbp9WbxQg.png)</div>*
*<div align="center">Figure 2: Enclosure Base Front View</div>*

The current dimensions for the Base and its elements are as follows: *(All Measurements give a 0.25mm Tolerance or More to the Actual Size)*
- Exterior: 93mm x 116mm x 24 mm (3.66in x 4.57in x 0.94in)
- Interior: 78mm x 100mm x 19 mm (3.07in x 3.94in x 0.75in)
- Standoffs: 6mm x 6mm x 14mm (0.24in x 0.24in x 0.55in) {Hollow for Threaded M3 Screw Inserts; 5mm from Each Wall}
- Patch: 9mm x 9mm x 8.5mm (0.35in x 0.35in x 0.33in) {Hollow inside with Cross of 7mm in length to allow for a USB-C to fit through it}
- Threaded M4 Screw Inserts: 6.75mm x 6.75mm x 6.75mm (0.27in x 0.27in x 0.27in)

*Figure 3* shows the lid of the enclosure based on the previous considerations. The ring that is open is for the EPDM cord so that it presses against the base without leaving a gap for water or dust to get through.

*<div align="center">![Figure 3](https://hackmd.io/_uploads/Hk4vqZWg7l.png)</div>*
*<div align="center">Figure 3: Enclosure Lid Model</div>*

The current dimensions for the Lid and its elements are as follows: *(All Measurements give a 0.25mm Tolerance or More to the Actual Size)*
- Exterior: 93mm x 116mm x 24 mm (3.66in x 4.57in x 0.94in)
- Interior: 78mm x 100mm x 19 mm (3.07in x 3.94in x 0.75in)
- Ring Frame: 85.5mm x 108mm (3.37in x 4.26in)
- Ring Diameter: 2.36mm (0.09in)

*Figure 4* shows the screw mounts that will be used for the enclosure.

*<div align="center">![Figure 4](https://hackmd.io/_uploads/SyLY18yxXl.png)</div>*
*<div align="center">Figure 4: Enclosure Screw Mount</div>*

The current dimensions for the Screw Mount are as follows: *(All Measurements give a 0.25mm Tolerance or More to the Actual Size)*
- General: 10mm x 14mm x 20mm (0.39in x 0.55in x 0.79in)
- M4 Screw Holes: 4.25mm x 4.25mm x 4mm (0.17in x 0.17in x 0.16in)

*Figure 5, Figure 6, Figure 7, & Figure 8* shows the enclosure completely assembled with all extra elements displayed on them. Note that the cord is sticking out of the lid so that the waterproof and dust seal is established for the IP 67 rating [1].

*<div align="center">![Figure 5](https://hackmd.io/_uploads/S1BmsZ-eXx.png)</div>*
*<div align="center">Figure 5: Assembled Base from Top View</div>*

*<div align="center">![Figure 6](https://hackmd.io/_uploads/rkTrsb-g7x.png)</div>*
*<div align="center">Figure 6: Assembled Base from Side View with Inserts Visable</div>*

*<div align="center">![Figure 7](https://hackmd.io/_uploads/rJmOoZ-gXx.png)</div>*
*<div align="center">Figure 7: Assembled Lid</div>*

*<div align="center">![Figure 8](https://hackmd.io/_uploads/Hyj9jZWeml.png)</div>*
*<div align="center">Figure 8: Entire Enclosure Assembled with Inserts Visable</div>*

The current dimensions for the Complete Enclosure and its elements are as follows:
<br>*(All Measurements give a 0.25mm Tolerance or More to the Actual Size)*
- Lid + Base: 93mm x 116mm x 48 mm (3.66in x 4.57in x 1.89in)
- Lid + Base + Mounts: 121mm x 116mm x 48mm (4.76in x 4.57in x 1.89in)

## BOM

Component | Manufacturer | Part # | Distributor| Distributor # | Cost Per ($) | Quantity | Total cost ($) | Purchasing Link
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| M3 Screws **4mm** | Unknown | Unknown | McMaster-Carr | 92000A113 | 0.06 | 100 | 5.82 | [Link](https://www.mcmaster.com/92000A113/) |
| M4 Screws **8mm** | Unknown | Unknown | McMaster-Carr | 92467A217 | 0.20 | 50 | 10.03 | [Link](https://www.mcmaster.com/92467A217/) |
| M4 Screws **10mm** | Unknown | Unknown | McMaster-Carr | 92467A219 | 0.21 | 50 | 10.40 | [Link](https://www.mcmaster.com/92467A219/) |
| M3 Threaded Inserts | Unknown | Unknown | McMaster-Carr | 94459A130 | 0.22 | 50 | 10.91 | [Link](https://www.mcmaster.com/94459A130/) |
| M4 Threaded Inserts | Unknown | Unknown | McMaster-Carr | 94459A160 | 0.24 | 50 | 11.73 | [Link](https://www.mcmaster.com/94459A160/) |
| 2mm EPDM Durometer 70A Round Cord | USA Industrials, Inc. | ZUSA-RC-1165 | United States Plastic Corp | 102110 | 29.37 | 1 | 29.37 | [Link](https://www.usplastic.com/catalog/item.aspx?itemid=170921&v1=&v7=&gad_source=1&gad_campaignid=23497416231&gbraid=0AAAAAD_wVCaBX2YF7l04sk5RXZlmlxgBX&gclid=Cj0KCQiA_bnYBhDcARIsANd3ZIpy1qQoU8jaafYajfZZeRWfVvLo_qKI_ePcq_iKiCCbbwdC0uS2ZGIaAgKNEALw_wcB) |
| ABS Filament | Unknown | Unknown | McMaster-Carr | 1317N537 | 45.00 | 2 | 90.00 | [Link](https://www.mcmaster.com/1317N537/) |

Total Cost for the Enclosure: $ 168.26

Din Rails & a Closing mechanism are considerations, but at this current stage in the project, Team 3 is working to nail down these details to ensure the IP67 rating and the proper grounding of the system as indicated in the constraints by NPFA 70 [3]. This will help fulfill the constraint of properly grounding the DL when it is implemented.

## Analysis

&emsp; &emsp; With all of these details for the design of the enclosure, what is the reasoning exactly for each of these choses. To start, the method of FDM printing needs some further explanation along with ABS filament over other materials commonly used for 3D printing.

&emsp; &emsp; Related to FDM, FDM is the process of using a thermoplastic filament as the composition for any kind of project heating it up through a nozzle and hardening it to make a finished model. It is extremely common since it is the cheapest option for 3D printing currently on the market to produce models that are solid and hold up in many environments regardless of how harsh the environment may be. This will help contribute to making a durable enclosure that has a small profile without compromising its ability to waterproof the DL as indicated through the IP 67 rating [1]. In addition, it will help the enclosure stay closer to its budget cap of $200 [4].

&emsp; &emsp; For the later, ABS filament is very frequently used to pair with FDM 3D printing since it is lightweight and slightly flexible without compromising durability. Polylactic Acid (PLA) based filaments are also very common, but PLA prints end up being brittle when used in comparison to ABS filament models [6]. With these advantages, it does require a higher temperature to heat up than other 3D printing materials like PLA. Also, while 3D printing does have fume concerns, ABS filament particularly is a proponent to this effect, so it will be very important for Team 3 to use a ventilated space to adhere to the standards that NIOSH has set in this regard [5]. Lastly, the durability of ABS is stronger for applications like this where it will endure weather and rough conditions in comparison to PLA [7]. While these drawbacks for the material have substance, Team 3 will be using ABS for 3D printing the enclosure system [4].

&emsp; &emsp; Now that the reasoning behind the choices for the 3D printing have been established, which 3D printer is Team 3 planning on using? There are many brands and sizes of 3D printers, but for this project, Team 3 will be utilizing a Bambu Lab 3D printer that Valinor Dispatch has given access to the team for this project. Bambu Lab 3D printers are great for their simplicity in calibration along with fast print speeds compared to others on the market. Being able to use the printer Valinor Dispatch has access to significantly decreases the cost and difficulties that come from using a library's printer for example. Lastly, since the parts that are going to be printed are smaller than many projects that utilize 3D printing, Bambu Lab's speed will come in handy for prototyping the enclosure without wasting a lot of ABS filament.

&emsp; &emsp; With the 3D printing out of the way, how were the rest of the elements decided? Well, for the mounting, screws are a tried and tested method to secure hardware inside enclosures for centuries, so the type of screw needs to be determined to successfully design this enclosure. M3 and M4 screws are an industry standard for engineering projects, so these are perfect for the purposes of this enclosure, and since the PCB is smaller, using the M3's instead of M4's works better for it. Using screws does mean that a thread needs to be established somewhere for them to go into. There are self-threading screws, but for this enclosure, Team 3 decided using threaded inserts works better for the longevity of the enclosure since crossthreading the enclosure would be much more difficult to fix.

&emsp; &emsp; The last element, which is essential to the waterproofing of the enclosure, is the Ethylene propylene diene monomer (EPDM) cord. The 2mm diameter was determined so that the sides of the enclosure did not have to be super thick to provide enough wall for absorbing impacts while leaving equal room on both sides of the cord for the lid to close onto. The cord is going to be made of EPDM cord, which is an industry standard for its high thermal and chemical resistance, but it also acts as a great material to prevent electricity from leaving the enclosure and water getting into the enclosure [8].

*When the Closing mechanism and Mounting Rail are Determined, they will be added along with the exact choice for the patch to let the USB-C through.*

Overall, this enclosure will be a small profile enough that it is close to wallet size while being mountable and able to protect the DL inside from any damaging impacts that could occur on the Unmanned Vehicles. This design will be great to adhere to the IP 67 rating along with all the other standards relating to material composition and usage. Even though it is not quite exactly wallet size, it will maintain a small enough profile while allowing the battery to have room to fit in the bottom of the enclosure along with the PCB above it on the standoffs. A solid enclosure for the Team 3 DL.

## References
[1] International Electrotechnical Commission, “IP Ratings | IEC,” www.iec.ch, 2024. https://www.iec.ch/ip-ratings (accessed Oct. 21, 2026).

[2] “Federal Hazardous Substances Act (FHSA) Requirements,” CPSC.gov, Apr. 04, 2016. https://www.cpsc.gov/Business--Manufacturing/Business-Education/Business-Guidance/FHSA-Requirements (accessed Oct. 09, 2026).

[3] National Fire Protection Association and National Fire Protection Association. National Electrical Code Committee, "Article 250," NEC 2017: NFPA 70 National Electrical Code. Quincy, Ma: National Fire Protection Association, 2016. 

[4] Gokhare, Vinod G., D. N. Raut, and D. K. Shinde. "A review paper on 3D-printing aspects and various processes used in the 3D-printing." Int. J. Eng. Res. Technol 6.06 (2017): 953-958 https://d1wqtxts1xzle7.cloudfront.net/60611481/a-review-paper-on-3d-printing-aspects-and-various-processes-used-in-the-3d-printing-IJERTV6IS06040920190916-64351-gbq02z-libre.pdf?1568637834=&response-content-disposition=inline%3B+filename%3DIJERT_A_Review_paper_on_3D_Printing_Aspe.pdf&Expires=1796428183&Signature=DhltI8dLS6p36XHuOpuklYvLIWeti~aXu4PLy0BEg-2wuv0Fe-uM8UF7TVKK9IIQ6jI2eQ1e3LegobengnGhIzrHTLw8ZetvL6AkQNQ1~1JJb7Bd46LAbCXZhZaR0u1o2KAu5J~qZ13rFAlVHajSzMK3kkbRzfGvP4vn19bKn8gwYMyCX5ryedlSLNTAL-N0i8OykbX01OwmZVBoyUJGHjUash2szvxP53R95B2zFXeG0Am3HyVPNrXKzbkC8TSVd~awEIa06-i6euzfWwfkkY3hFZ0riQyZEW61R~baRS4SCpN9XEK9lkJxoSKk6qCWiCUfqksvOlKlOXSTBWb6BA__&Key-Pair-Id=APKAJLOHF5GGSLRBV4ZA (accessed Dec. 04, 2026).

[5] CDC, “Characterizing 3D Printing Emissions and Controls in an Office Environment,” NIOSH Science Bulletin, Mar. 02, 2026. https://www.cdc.gov/niosh/bulletin/2018/3d-printing.html#print (accessed Dec. 04, 2026).

[6] B. Stecuła, J. Sitko, K. Stecuła, M. Witkowski, and B. Orzeł, “Comparison of the Strength of Popular Thermoplastic Materials Used in 3D Printing - PLA, ABS and PET-G,” *Combustion Engines*, vol. 199, no. 4, pp. 97–103, July 2024, doi: 10.19206/ce-189386.

[7] Ultimaker, “PETG Vs PLA Vs ABS: 3D Printing Strength Comparison,” UltiMaker, Mar. 21, 2025. https://ultimaker.com/learn/petg-vs-pla-vs-abs-3d-printing-strength-comparison/ (accessed Dec. 04, 2026).

[8] Naiara Lima Costa et al., “A Review of EPDM (Ethylene Propylene Diene Monomer) Rubber-Based Nanocomposites: Properties and Progress,” Polymers, vol. 16, no. 12, pp. 1720–1720, June 2024, doi: 10.3390/polym16121720.
