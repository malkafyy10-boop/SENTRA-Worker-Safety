SENTRA – Hardware Components

1. ESP32 Microcontroller

The main processing unit of SENTRA. It collects sensor readings, processes data, controls the vibration motor, and communicates with Adafruit IO through Wi-Fi.

2. LM35 Temperature Sensors

Two LM35 analog temperature sensors are used:

- Skin Temperature Sensor: Measures skin surface temperature.
- Environmental Temperature Sensor: Measures the surrounding air temperature.

These measurements help identify potentially unsafe heat exposure conditions.

3. ADXL335 Accelerometer

An analog three-axis accelerometer that measures movement and acceleration along the X, Y, and Z axes.

It provides movement data to the ESP32 for monitoring unusual motion events.

4. Vibration Motor

Provides physical vibration alerts when the programmed warning conditions are detected.

The motor is controlled through GPIO 21 using an appropriate driver circuit.

5. Supporting Components

- Resistors
- Connecting wires
- Transistor for motor control
- Protection diode
- Power supply and battery components

6. Software and Platforms

- Arduino IDE
- ESP32 development platform
- Adafruit IO
- Embedded C/C++

7. System Integration

The components work together to collect temperature and movement data, process measurements, and provide vibration alerts when configured warning conditions are met.

---

SENTRA – Smart Worker Safety Wearable