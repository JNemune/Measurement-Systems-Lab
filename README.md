# Measurement Systems Laboratory - University of Tehran

This repository contains all completed lab work for the **Measurement Systems** course (Spring 2024) at the University of Tehran's School of Mechanical Engineering. It serves as a portfolio of my practical skills in microcontroller programming, data acquisition, signal processing, and sensor interfacing.

The projects demonstrate a clear progression, starting from fundamental microcontroller I/O and advancing to complex topics like communication protocols and sensor calibration.

### Core Technologies & Software
* **Hardware:** Arduino Uno (ATmega328P)
* **Programming:** C++ (for Arduino), MATLAB
* **Schematics:** Fritzing

---

## Lab Sessions Overview

This repository is organized into directories for each of the six lab sessions. Each directory contains the source code, schematics, official lab manual, and the final report.

| Lab Session | Title                                       | Key Concepts Demonstrated                                       |
| :---------- | :------------------------------------------ | :-------------------------------------------------------------- |
| **[Lab 1](./Lab1/)** | Introduction to Microcontrollers & I/O      | `Digital I/O`, `Analog Input (ADC)`, `PWM`, `Voltage Dividers`      |
| **[Lab 2](./Lab2/)** | Timers and Interrupts                       | `Hardware Interrupts`, `Timer-Based Interrupts`, `State Machines`, `Encoders` |
| **[Lab 3](./Lab3/)** | Passive Filters                           | `RC Low-Pass Filters`, `Frequency Response`, `Signal Attenuation`     |
| **[Lab 4](./Lab4/)** | Sampling and Aliasing                     | `Nyquist Theorem`, `FFT`, `Signal Sampling`, `Aliasing Effects`   |
| **[Lab 5](./Lab5/)** | Communication Protocols (I²C)               | `I²C Protocol`, `Digital Sensor Interfacing (BMP280)`             |
| **[Lab 6](./Lab6/)** | Temperature Measurement System            | `Thermistors (NTC)`, `Wheatstone Bridge`, `Op-Amps`, `Calibration`    |

---

## Detailed Lab Descriptions

### [Lab 1: Introduction to Microcontrollers & I/O](./Lab1/)
This lab served as an introduction to the Arduino Uno platform.
* **Assignment 1:** Implemented a blinking LED with a user-defined interval, demonstrating control over digital output pins.
* **Assignment 2:** Created a light-controlled LED system using a photoresistor, introducing analog-to-digital conversion (ADC) and pulse-width modulation (PWM) for brightness control.

### [Lab 2: Timers and Interrupts](./Lab2/)
This session focused on event-driven programming to improve efficiency and responsiveness.
* **Assignment 1:** Developed a chronometer using two pushbuttons for start/stop and reset functionality, utilizing hardware interrupts to capture user input without polling.
* **Assignment 2:** Built an incremental encoder with an opto-switch to measure position and speed, using interrupts to detect state changes.

### [Lab 3: Passive Filters](./Lab3/)
This lab explored the theory and application of analog signal filtering.
* **Assignments:** Designed and characterized first-order RC low-pass filters. Generated PWM-based sine waves and analyzed the filter's effect on attenuation and phase shift at various frequencies.

### [Lab 4: Sampling and Aliasing](./Lab4/)
This session demonstrated the critical concepts of digital signal processing.
* **Assignment:** Investigated the aliasing effect by sampling a known 23Hz sine wave at various frequencies. Used MATLAB's Fast Fourier Transform (FFT) to visualize the frequency spectrum and confirm how sampling below the Nyquist rate creates erroneous frequency data.

### [Lab 5: Communication Protocols (I²C)](./Lab5/)
This lab focused on interfacing with a modern digital sensor using a standard communication protocol.
* **Assignment:** Established communication with a BMP280 pressure and temperature sensor using the I²C protocol. Wrote a program to initialize the sensor and successfully read environmental data from its internal registers. Although no formal report was required, this lab demonstrated a practical ability to integrate off-the-shelf digital components.

### [Lab 6: Temperature Measurement System](./Lab6/)
The final lab involved building a complete measurement system from the ground up, including sensor characterization and signal conditioning.
* **Assignment:** Designed and calibrated a temperature measurement system using a 10kΩ NTC thermistor. The circuit utilized a Wheatstone bridge for precise resistance measurement and a differential amplifier (Op-Amp) to condition the signal for the Arduino's ADC. Finally, the system was calibrated in MATLAB to convert voltage readings into accurate temperature values.