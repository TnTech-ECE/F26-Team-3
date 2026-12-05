# Data Analysis and Storage System Detailed Design

## Function of the Subsystem

The Data Analysis and Storage System (DASS) shall cover the process of taking the sensor output from the microcontroller, writing it in Ulog format, and performing t sensor fusion and data denoising. This helps extract true information from the data logger. This process is included in almost all data collection devices as most of them come out of the package noisy. This subsystem's purpose will be to give the consumer an easily readable graph using all the methods above.

## Specifications and Constraints

### Specifications
* DASS shall write timestamped data onto an SD (or microSD) card in uLog format
* Data shall be measured with a 16-bit resolution or at the highest resolution available from each sensor if higher. Accuracy for each sensor shall have an error of no more than 2%
* DASS shall utilize Sensor Fusion to understand the environment around the vehicle the DL is mounted to

### Constraints
* DASS shall always stay below 125ma current draw
* DASS shall use only the sensors that team 3 had agreed upon
* DASS shall have an error of no more than 1%

## Overview of Proposed Solution

Describe the solution and how it will fulfill the specifications and constraints of this subsystem.

DASS shall use the microcontroller to format the data into Ulog format and pass it to the data writer. The Ulog format in this scenario is extremely useful as it allows large amounts of data to be sent to the microSD card without it taking up a large amount of space. After the data is in the microSD card it shall be moved to a custom MATLAB code that shall analyze and filter the data utilizing various methods including but not limited to: Moving Average Filter, Lowpass Filter, and Extended Kalman Filters (EKF). By using these filters, the data shall be cut down to 1% total error or lower.

### Ulog Format

Ulog is commonly used in data logging for its shear usefulness of space management. It puts the sensor data into little endian memory format and is in binary. This gives the data logger a longer run time by ensuring that memory will not get overwritten or stop recording because of filling the storage. [1]

### DSP

#### Moving Average Filter

A moving average filter is a more complex version of a simple average filter. A simple average filter takes every sample given from the sensor, adds all of them up, and divides by the number of samples. This turns any graph into a straight line across the entire graph. A moving average takes this same concept, yet instead of taking every sample, it takes a number $M$ of samples. It then does the exact same math of taking the $M$ samples, adding them up, and dividing by $M$. This gives a more flattened-out graph than a normal average filter while still retaining important values that are true changes. The only problem with a moving average filter is that each sample carries the same weight. If $M$ is chosen to be 5, then each sample will be worth 20%, and when moving to the next 5 samples, it shifts to the next window. This can blur sharp edges. This is a fast version that works well for processing on the MCU; however, since Team 3 will be doing postprocessing in MATLAB after, a Lowpass filter is a better alternative. [2]

#### Lowpass Filter

A lowpass filter is an Infinite Impulse Response (IIR) filter, so it uses feedback from prior outputs for current calculations. This gives it a feedback loop, which is good for accuracy and for tailoring the filter response. However, such freedom comes with precautions because poor parameter choices can cause instability or unwanted ringing/lag. Lowpass filters can typically be more accurate, though they require more processing/memory than a simple moving average because each step updates using the prior output $(Y_{n-1})$ The formula for a Lowpass filter is:

$$Y_{n}=\alpha\cdot X_{n}+((1.0-\alpha)\cdot Y_{n-1})$$

Alpha (a) is the tuning parameter that changes how the filter acts. Typically, a lower alpha means a stronger filter with less noise, yet the data is not quite as accurate during fast changes because previous samples are weighted more heavily than new samples. This causes slower responses to an increase in data. A higher alpha value will cause less filtering, yet it has a quicker response for true increases in data. Choosing in the middle is most optimal. [3]

#### Extended Kalman Filter

Extended Kalman Filters (EKF) are a modified version of Kalman filters. Both are recursive state estimators rather than basic lowpass filters, and the EKF extends the filter to nonlinear systems using linearization (Jacobians). Instead of having alpha, a Kalman filter uses a Kalman gain $K$. The difference between a Kalman filter and an EKF is that the KF is for linear systems whereas the EKF is for nonlinear systems. The job of the EKF is broken into two main stages: the prediction stage and the update stage.

In the prediction stage, the filter takes the state model of the sensors and the desired output. It gets predicted values from mathematical conversions, including but not limited to velocity derived from position/kinematics, and propagates state/covariance forward. It also computes a Kalman gain used in the update stage, which weights the residual (difference between predicted and measured sensor data) based on uncertainty.

In the update stage, the filter takes the Kalman gain and sensor measurements to update the state estimate and error covariance matrix, helping the Kalman gain in the next sample adapt based on how close the measured value was to the predicted value. Almost all of this process can and will be done in MATLAB as it is heavy on computation, and it significantly reduces noise.[4]

## Interface with Other Subsystems

The MicroSD reader shall interact with the MCU on the software level and shall interact with the PCB on the hardware level. The MCU shall use the PCB traces to connect an SPI interface (clock, MISO, MOSI, and chip select as needed) and 1 GPIO pin to the reader. The SPI clock (SCK) synchronizes serial bit transfers between the MCU and the reader (while timestamps come from MCU timing/RTC). The MISO line shall be used to send data/status from the microSD card back to the MCU to check card readiness/errors or status. The MOSI line is how the MCU sends data to the microSD card in ULog format. The GPIO pin is used for card detection to verify whether the microSD card is inserted into the reader.

## Buildable Schematic

*<div align="center">![Figure 5](../../Documentation/Electrical/Schematics/Sources/SD_Card.png)</div>*
*<div align="center">Figure 5 – Micro SD Card Slot Schematic</div>*

## Flowchart

*<div align="center">![Figure 5](../../Documentation/Flowcharts/SD Card is inserted.png)</div>*
*<div align="center">Figure 5 – Micro SD Card Slot Schematic</div>*

</div>

## BOM

| Part Type | Distributor Part # | Manufacturer Part # | Link | Price | Quantity | Total Price | Comments |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| microSD Card (64GB) | B0G8KLQ64L | SDSQUJQ-064G-GZ6MA | [Amazon Link](https://www.amazon.com/SANDISK-128GB-Ultra-microSD-UHS-I/dp/B0G8KLQ64L/ref=sr_1_5?channelId=500&clpRedir=Y&dib=eyJ2IjoiMSJ9.U6ldqWYU044RU_2Flt6FahaPo5o6qdqE1rR1tB2S6qr7z3mpq2jwKrjG0BvYvi8u-yrZ8hSRd4eVFWATJBq1q0GJPzayZe__Zm45IuGUWeWVvydMbCyORk-mAw4KhpBcswFcJzDWIN2xmQtcg52MdFKmDhiUt8jec4XZcLz1ZFeCYVuyZPh5odmO6A6QfBBThLTXyWYDRsSmZDrx5MP_wFMhxohSttmdx0bSZJJ1Hig.Q1bHn8zNFQFtzlor0fj-wsQst8Y21pfWZeFD2RKKckk&dib_tag=se&keywords=micro%2Bsd%2Bcard&plpRedirect=mhFallback&qid=1796429010&sr=8-5&th=1) | $21.99 | 1 | $21.99 | SANDISK 64GB Ultra microSD Card + Adapter, Up to 145MB/s Read Speeds |

## Analysis

DASS shall write timestamped data onto an SD (or microSD) card in ULog format by utilizing the MCU's processing. Data shall be measured at the highest resolution available from each sensor, and post-processed accuracy shall have an error of no more than 1% through filtering and fusion. Sensor fusion shall be implemented in the EKF to lower error and strengthen accuracy. Current draw shall stay below 125 mA by buffering/batching sensor data into packets rather than continuous unbuffered transfers, reducing peak/sustained transfer overhead. The sensors provided by Team 3 shall be sufficient to gather the required data.

## References

All sources that have contributed to the detailed design and are not considered common knowledge should be duly cited, incorporating multiple references.

[1] "Ulog file format," PX4 Autopilot, https://docs.px4.io/main/en/dev_log/ulog_file_format (accessed Dec. 4, 2026).

[2] 277 chapter 15 equation 15-1 equation of the moving average filter. in, https://www.analog.com/media/en/technical-documentation/dsp-book/dsp_book Ch15.pdf (accessed Dec. 4, 2026).

[3] Industrial Monitor Direct, "Moving average vs low pass filter in PLCs: Complete guide," Industrial Monitor Direct, https://industrialmonitordirect.com/blogs/knowledgebase/moving-average-vs-low-pass-filter-for-plc-ph-signal-filtering?srsltid=AY6E963Q5NOBFQM6Osl0O7m1O0UnT7aOtFKMiO0bMpdZdl8HC0LtIQUv (accessed Dec. 4, 2026).

[4] Carnegie Mellon University, "Extended Kalman Filter Lecture Notes," https://www.cs.cmu.edu/~motionplanning/papers/sbp_papers/kalman/ekf_lecture_notes.pdf (accessed Dec. 4, 2026).
