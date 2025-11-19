# Project Components & Roles

This document outlines the components for the "Cymatics Resonance Experiment v2.0" and their intended roles.

## I. Core Controller

-   **Component:** Arduino Nano 33 BLE Sense Rev2
-   **Role:** The "Brain" of the experiment.
    -   **Function Generation:** Creates and controls the precise frequencies sent to the speaker.
    -   **Sensor Hub:** Reads and logs data from all onboard and external sensors.
    -   **LED Control:** Manages the illumination and visual feedback via the RGB LED Ring.
    -   **Data Logging:** Streams all timestamped data (frequency, sensor readings) to a connected computer for analysis.

## II. Vibration & Sound (The "Driver")

-   **Component:** Piezo Speakers & Magnetic Speakers
-   **Role:** To generate the physical vibrations that create the cymatic patterns.
    -   **Piezo:** Can be attached directly to the vibrating surface for precise, localized vibration.
    -   **Magnetic:** Can be used for more power or to vibrate a larger surface.
-   **Component:** Green Round PCB + Speaker
-   **Role:** A self-contained, powered speaker that can serve as the primary sound source, simplifying the electronics.

## III. Power Infrastructure

-   **Component:** HW-373 Li-ion Charge/Boost Board, 18650 Battery Packs, Flat Li-Po Battery
-   **Role:** To provide clean, portable, and self-contained power to the entire experiment, isolating it from potential electrical noise from wall outlets.

## IV. Illumination & Visual Feedback

-   **Component:** RGB LED Ring (WS2812B/NeoPixel type)
-   **Role:**
    -   **Primary Illumination:** Provides bright, even, and shadow-free light for clear video recording of the cymatic patterns.
    -   **Visual Feedback:** Can be programmed to change color or brightness in real-time to reflect the subject's physiological state or other sensor data, creating a feedback loop.

## V. Sensors & Measurement

-   **Component:** Blue Vibration / Knock Sensor Module (SW-420)
-   **Role:**
    -   **Quantitative Measurement:** Provides a direct measurement of the vibration amplitude and stability of the cymatic plate.
    -   **Control:** Helps to ensure that observed changes are not due to external physical disturbances.

-   **Component:** PAJ7620U2 Gesture Sensor Board
-   **Role:** Enables non-contact control of the experiment.
    -   **Interaction:** Allows the user to start/stop the experiment, change frequencies, or signal "encoding" periods with hand gestures, minimizing physical interference.

-   **Component:** HW-477 V0.2 Magnetic Sensor Module & Neodymium Magnets
-   **Role:** Introduces a new dimension for inquiry.
    -   **Experiment Expansion:** Allows for testing the influence of focused intention on a magnetic field, or the influence of a magnetic field on cymatic patterns.

-   **Component:** Arduino Nano 33 BLE Sense Rev2 (Onboard Sensors)
-   **Role:** Provides environmental and contextual data.
    -   **Microphone:** Monitors ambient noise for a controlled environment.
    -   **Temperature/Humidity/Pressure:** Logs environmental conditions.
    -   **Gesture/Proximity/Light:** Can be used for additional control and interaction methods.

-   **Component:** CQRobot Sensor Module
-   **Role:** To be determined. Once the specific sensor is identified, it will be integrated into the data acquisition system.

## VI. Mechanical & Structural

-   **Component:** Breadboard
-   **Role:** Essential for prototyping the electronic circuits, allowing for easy connection and testing of all components without soldering.
-   **Component:** Metal Spiral Pieces
-   **Role:** Can be used as structural elements in the physical setup, such as adjustable feet for the vibrating plate or as decorative/focus elements.
