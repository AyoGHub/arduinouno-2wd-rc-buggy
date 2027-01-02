# Arduino Uno Bluetooth 2WD RC Buggy

A Bluetooth-controlled 2WD RC buggy that implements the Arduino Uno microcontroller (see [`20261224_095831.jpg`](20261224_095831.jpg))

## Features

- Bidirectional drive control for 2 DC motors; differential (tank) drive steering with both pivot and gradual turning capability
- TB6612FNG driver board provides dual motor control for the Arduino Uno
- 2 rear RGB indicator lights that change color depending on the control input, which can also be toggled off or on (+ pure white and ambient rainbow states)
- 1 blue overhead LED, 1 white rear central LED, and 4 frontal headlights (2 white, 2 blue) with enough power to illuminate surfaces over 3 m away
- Detachable frontal wooden delivery basket (3 x 3 x 3 cm) for carrying small loads (see [`buggy_carrying_load.jpg`](buggy_carrying_load.jpg))
- "Arduino Control RC" app on an Android smartphone provides wireless Bluetooth control with the integrated HM-10 module
- 6 V battery supply

## Hardware

- 1x Chassis
- 2x DC motors
- 1x Arduino Uno
- 1x Motor driver (TB6612FNG)
- 4x Spacers
- 1x Screw terminal
- 2x Wheels + Tires
- 1x HM-10 Bluetooth module
- 1x 170-point breadboard
- 6x M3*30 Screws
- 6x M3*8 Screws
- 8x M3 Nuts
- 1x Switch
- 4x Fasteners
- 4x L12 Spacers
- 1x Hammer caster
- 1x Battery box
- 4x 1.5 V AA batteries
- 2x RGB LEDs
- 3x blue LEDs
- 3x white LEDs
- 1x Wooden delivery basket (3 x 3 x 3 cm)
- Jumper wires


## System Design, Wiring and Power

- The Arduino Uno is powered via jumper wires from its VIN GPIO pin through a 6 V source (4 1.5 V AA batteries connected in series with a battery holder) to an onboard 5 V voltage regulator, which safely drops the voltage through the microcontroller to ground
- The TB6612FNG driver connects to the 2 DC motors and microcontroller, with its high-voltage pins carefully isolated from the logic pins to prevent shorts
- The HM-10 communicates with the Arduino Uno using jumper wires between RX and TX pins. It provides the wireless connection between the microcontroller and smartphone using BLE. Because its logic was designed for 3.3 V signals instead of 5 V, the circuit required a voltage divider (1k & 2k for a 2/3 divider) on the Arduino's TX signal
- Most of the Arduino pins and breadboard holes were utilized during circuit assembly due to the size limitations (170 points), so the wires were kept as compact as possible to save space (see [`20261224_095857.jpg`](20261224_095857.jpg))
- Another limitation of the design was the 6 V power for two DC motors and the rest of the electronics. The motor speed was calibrated so the buggy's battery life wouldn't be too low, while maintaining a controlled speed
- All LEDs had current-limiting resistors in series to prevent burnouts. The RGB LEDs were connected to pins A1, A2, and A3. The others used pins A0, 13, and VIN, with the different types in parallel so they all had enough voltage to light up 


## Controls

- Holding the phone horizontally, on the Arduino Control RC app, I mapped the emulated PlayStation controller inputs to Bluetooth commands (single letters) so the right joystick steers and drives the buggy simultaneously  (see [`Screenshot_20261231_182033_Arduino_Control_RC[1].jpg`](Screenshot_20261231_182033_Arduino_Control_RC[1].jpg))
- 8 directional inputs are possible on the right joystick, with 7 modes of control: Forward, Backwards, Left, Right, Left Tilt, Right Tilt, and Stop (no direction). The joystick smoothly transitions between states for fluid handling
- With the left joystick, the RGB LEDs can be toggled into an off or pure white state using any direction
- The RGB LEDs indicate modes of operation, so the user knows what inputs they send to the buggy while steering
  
## Code and Development (Arduino IDE)

- "buggy.ino" is the C++ program running on the Arduino Uno, available in [`buggy.ino`](buggy.ino)
- The program reads the BLE inputs sent to the Arduino through the HM-10 and maps them to the rear lights (digitalWrite) and motor driver output (digitalWrite for logic and analogWrite for PWM)
- It uses Arduino GPIO pins to control the driver, RGB LEDs, Bluetooth module, and motors

## Photos/Demo

- All relevant photos are in this repository
- This buggy competed against at least 16 others in a soccer/football tournament-style event and came 1st
- A demo is available to watch using the link below:
- https://www.youtube.com/shorts/qMI9LF7b580

## Experience Gained

- A deeper understanding of motor control and power conservation through PWM calibration
- Integrating a Bluetooth module with a microcontroller to send commands between devices
- Developing C++ code that provides functionality for RGB LEDs
- Linking technology to real-world applications in transportation and delivery services
  
