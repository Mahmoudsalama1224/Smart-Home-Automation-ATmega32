Smart Home Automation System — ATmega32

An embedded smart-home controller built on the ATmega32 @ 16 MHz using a layered driver architecture (MCAL / HAL / APP) and simulated in Proteus. The system monitors temperature, ambient light and flame, drives a PWM-controlled fan, and reports the live status on a 16x2 LCD.

Project developed as part of the Standard Embedded Systems Diploma at Edges Academy.

Features

• Temperature monitoring with an LM35 sensor read through the ADC.
• Automatic fan control: the DC fan speed is driven by Timer0 PWM and scales with the measured temperature.
• Light-level monitoring with an LDR; three LEDs indicate the ambient light level.
• Fire protection: the flame sensor triggers the buzzer and a critical alert on the LCD.
• Live LCD dashboard (16x2) showing fan state, temperature and light intensity.
• Configurable, reusable drivers with separate header/source files and a configuration layer.

Hardware Components

Component	Purpose
ATmega32 (16 MHz)	Main microcontroller
LCD 16x2 (LM016L)	Status display
LM35	Temperature sensor (ADC)
LDR	Light-intensity sensor (ADC)
Flame sensor	Fire detection
L293D + DC motor	Fan driven by PWM
Buzzer	Fire alarm
3x LEDs	Light-level indicators

Pin Mapping

Signal	ATmega32 Pin
LCD data / control	TBD
LM35	TBD
LDR	TBD
Flame sensor	TBD
Motor driver (IN1 / IN2 / EN1)	TBD
Buzzer	TBD
LED 1 / LED 2 / LED 3	TBD

Following the Edges reference design, the unused L293D channel (IN3 / IN4 / EN2) and the LCD power pins (VSS / VDD / VEE) are left unconnected in the Proteus model.

Software Architecture

SmartHome/
├── APP/        Application layer (main loop and system logic)
├── Common/     Shared types and bit-manipulation macros
├── HAL/        Hardware abstraction (LCD, LM35, LDR, flame sensor, DC motor, buzzer, LEDs)
├── MCAL/       Microcontroller drivers (GPIO, ADC, Timer PWM)
└── Simulation/ Proteus project

Each driver exposes a clean API in its header, keeps its configuration in a dedicated config file, and depends only on the layer below it.

Build and Run

Requirements: Eclipse with the AVR plugin and AVR-GCC toolchain, and Proteus 8.

1. Import the project into Eclipse and select ATmega32 with F_CPU = 16000000UL.
2. Build the project and confirm there are 0 errors.
3. Open the Proteus design in the Simulation folder.
4. Double-click the ATmega32, set Program File to the generated .hex, and set the clock frequency to 16 MHz.
5. Run the simulation.

Demo

• Proteus simulation screenshot: [add image]
• Video demonstration: [add link]

Author

Mahmoud Salama
Telecommunications and Electronics Engineering student
GitHub: Mahmoudsalama1224
