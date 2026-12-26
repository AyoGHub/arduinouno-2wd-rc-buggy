# Arduino Uno Bluetooth 2WD RC Buggy

A Bluetooth-controlled 2WD RC buggy that implements the Arduino Uno microcontroller

## Features

- Bidirectional drive control for 2 DC motors; differential (tank) drive steering with both pivot and gradual turning capability
- TB6612FNG driver board provides dual motor control for the Arduino UNO
- 2 rear RGB indicator lights that change color depending on the control input, which can also be toggled off or on (+ pure white and ambient rainbow states)
- 1 blue overhead LED, 1 white rear central LED, and 4 frontal headlights (2 white, 2 blue) with enough power to illuminate surfaces over 3 m away
- Detachable frontal wooden delivery basket (3 x 3 x 3 cm) for carrying small loads
- "Arduino Control RC" app on an Android smartphone provides wireless Bluetooth control with the integrated HM-10 module.
- 6 V battery supply

## Hardware

- Arduino Uno
- 2 DC motors
- 2 rear drive wheels + tires
- Plastic chassis and cardboard shell
- 1 front caster wheel
- Breadboard
- Battery holder
- 4 x 1.5 V AA batteries
- TB6612FNG driver board
- 2 RGB LEDs
- 3 blue LEDs
- 3 white LEDs
- Jumper wires
- HM-10 Bluetooth module

## System Design, Wiring and Power

- The Arduino Uno is powered via jumper wires from its VIN GPIO pin through a 6 V source (4 1.5 V AA batteries connected in series with a battery holder) to an onboard 5 V voltage regulator, which safely drops the voltage through the microcontroller to ground
- The TB6612FNG driver connects to the 2 DC motors and microcontroller, with its high-voltage pins carefully isolated from the logic pins to prevent shorts
- The HM-10 communicates with the Arduino Uno using jumper wires between RX and TX pins. It provides the wireless connection between the microcontroller and smartphone using BLE. Because its logic was designed for 3.3 V signals instead of 5 V, the circuit required a voltage divider (1k & 2k for a 2/3 divider) on the Arduino's TX signal
- Most of the breadboard was utilized during circuit assembly due to its size limitation (170 points), so the wires were kept as short as possible to save space.
- All LEDs had current-limiting resistors in series to prevent burnouts. Pins A0, 13, and VIN were used, with the LEDs in parallel so they all had enough voltage to light up. 
