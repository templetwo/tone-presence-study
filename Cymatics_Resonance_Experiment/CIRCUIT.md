# Circuit Diagram & Connections

This document outlines the wiring connections for the "Cymatics Resonance Experiment v2.0," using the Arduino Nano 33 BLE Sense Rev2 as the central controller.

## 1. Power Distribution

-   **Arduino Power:** The Arduino Nano itself will be powered via its micro-USB port from a computer or a USB power bank.
-   **Component Power:** The Arduino will provide power to the other components. Use the breadboard's power rails to distribute power and ground.
    -   Connect the Arduino's `3.3V` pin to one power rail (e.g., the red line) on the breadboard.
    -   Connect the Arduino's `GND` pin to the ground rail (e.g., the blue line) on the breadboard.
-   **Note:** The LED ring requires 5V. The Arduino Nano 33 BLE Sense runs at 3.3V logic, but it has a `VUSB` pin that provides 5V when powered by USB. We will use this for the LED ring.

## 2. Speaker Connection (The "Driver")

The Arduino will generate a frequency using a digital pin. Since the Arduino's pins cannot provide much current, we will use a simple transistor amplifier to drive the speaker.

-   **Components:**
    -   Piezo Speaker
    -   NPN Transistor (e.g., 2N2222 or BC547)
    -   1kΩ Resistor

-   **Connections:**
    1.  Connect the Arduino's `D9` pin to the 1kΩ resistor.
    2.  Connect the other end of the resistor to the **Base** pin of the transistor.
    3.  Connect the **Emitter** pin of the transistor to the Arduino's `GND`.
    4.  Connect one lead of the **Piezo Speaker** to the Arduino's `3.3V` pin.
    5.  Connect the other lead of the **Piezo Speaker** to the **Collector** pin of the transistor.

## 3. LED Ring Connection

The NeoPixel-type LED ring requires 5V power.

-   **Connections:**
    1.  Connect the LED Ring's `GND` wire to the `GND` rail on the breadboard.
    2.  Connect the LED Ring's `5V` (or `VCC`) wire to the `VUSB` pin on the Arduino.
    3.  Connect the LED Ring's `Data In` (`DIN`) wire to the Arduino's `D6` pin.
-   **Best Practice:** It is recommended to place a 300-500 Ohm resistor between the Arduino's `D6` pin and the LED ring's `DIN` pin to protect the first LED. Also, a large capacitor (e.g., 1000µF) across the 5V and GND lines of the ring is recommended to smooth out power spikes.

## 4. Sensor Connections

All sensors should be powered from the `3.3V` rail on the breadboard.

-   **Vibration Sensor (SW-420):**
    -   `VCC` → `3.3V` rail
    -   `GND` → `GND` rail
    -   `DO` (Digital Out) → Arduino `D2`

-   **Gesture Sensor (PAJ7620U2 - I²C):**
    -   `VCC` → `3.3V` rail
    -   `GND` → `GND` rail
    -   `SCL` (Serial Clock) → Arduino `SCL` pin (A5)
    -   `SDA` (Serial Data) → Arduino `SDA` pin (A4)
    -   `INT` (Interrupt) → Arduino `D3` (Optional, for more advanced use)

-   **Magnetic Sensor (HW-477):**
    -   `VCC` → `3.3V` rail
    -   `GND` → `GND` rail
    -   `S` (Signal) → Arduino `D4`

## 5. Onboard Sensors

The Arduino Nano 33 BLE Sense Rev2 has many built-in sensors that are internally wired. We will access them directly through the code using their specific libraries (e.g., `Arduino_HTS221`, `Arduino_LPS22HB`, `Arduino_APDS9960`). No external wiring is needed for these.

## Pinout Summary Table

| Component              | Arduino Pin | Connection Details                               |
| ---------------------- | ----------- | ------------------------------------------------ |
| **Power**              | `3.3V`      | → Breadboard 3.3V Rail                           |
|                        | `GND`       | → Breadboard GND Rail                            |
|                        | `VUSB`      | → LED Ring 5V Power                              |
| **Speaker (Piezo)**    | `D9`        | → 1kΩ Resistor → Transistor Base                 |
| **LED Ring**           | `D6`        | → (Optional 470Ω Resistor) → LED Ring DIN        |
| **Vibration Sensor**   | `D2`        | → SW-420 DO Pin                                  |
| **Gesture Sensor**     | `SCL` (A5)  | → PAJ7620U2 SCL Pin                              |
|                        | `SDA` (A4)  | → PAJ7620U2 SDA Pin                              |
|                        | `D3`        | → PAJ7620U2 INT Pin (Optional)                   |
| **Magnetic Sensor**    | `D4`        | → HW-477 S Pin                                   |
