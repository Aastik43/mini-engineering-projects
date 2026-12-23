# ESP32 Resistance & Continuity Tester

I built an ESP32-based system to calculate unknown resistance, displaying the measurement on an OLED. The system also includes a continuity tester that activates a buzzer when the circuit is continuous. 

## Demonstration

[Watch project demonstration](demo.mp4)

## Hardware

- ESP32 development board
- SSD1306 128x64 OLED
- Active buzzer
- 1 kΩ reference resistor
- Breadboard and jumper wires

## Implementation

### Resistance Measurement

I used a voltage divider and measured V_out using the GPIO34 pin

Using Ohm's law, I derived the following equation:

$$
R_2 = \frac{V_{out}R_1}{V_{in}-V_{out}}
$$

The ESP32 calculates R_2 and displays it on the OLED.

### ADC Calibration

To increase the accuracy of R_2, I measured the actual supply voltage (3.35 instead of 3.3) and measured the reference resistor's resistance (0.99 kΩ) and set them as constants. 

I also realized that the ESP32's V_out measurement was different compared to a multimeter's value. So, I used calibration. I collected three calibration points:

| ESP32 Voltage | Multimeter Voltage |
|---|---|
| 0.626 V | 0.600 V |
| 1.723 V | 1.710 V |
| 3.004 V | 3.050 V |

These points were found by using 220Ω, 1kΩ, and 10kΩ resistors (R_2) respectively. Since the error was not constant and varied with voltage, I used two equations derived from these measurements to implement a piecewise linear calibration. 

### Continuity and Open-Circuit Detection

I experimentally determined the vOut readings for a jumper wire and an open circuit to find out voltage thresholds for conditions, because readings may not be exact. With the jumper wire, the reading was 0.142V, and without anything connected it was 3.150V. Hence, I set the continuity threshold to 0.160 V and the open-circuit threshold to 3.130 V.

## Skills Developed

- Voltage divider design and circuit analysis
- Analog-to-digital conversion (ADC)
- Experimental measurement and calibration
- Embedded C++ programming

## Limitations | Possible Fix

- R_2 can become too large, causing a false open-circuit reading | Allow selectable reference (R_1) resistors.

Intended for testing unpowered and disconnected circuits only.

## Source Code

[View ESP32 firmware](resistance_tester/)
