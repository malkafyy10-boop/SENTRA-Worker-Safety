SENTRA – Hardware Wiring Guide

1. Microcontroller

Main controller: ESP32

The ESP32 reads sensor data, processes measurements, and controls the vibration alert.

2. LM35 Temperature Sensors

Skin Temperature Sensor

- VCC → 3.3V
- GND → GND
- OUT → GPIO 39

Environmental Temperature Sensor

- VCC → 3.3V
- GND → GND
- OUT → GPIO 36

Both sensors measure analog voltage corresponding to temperature.

3. ADXL335 Accelerometer

Connect the analog output pins as follows:

ADXL335 Pin| ESP32 Pin
X| GPIO 35
Y| GPIO 32
Z| GPIO 33
GND| GND
VCC| Appropriate module supply

4. Vibration Motor

- Control signal → GPIO 21
- Motor power → External power circuit
- Use a suitable transistor driver.
- Use a protection diode where appropriate.

The ESP32 GPIO controls the motor driver, not the motor directly.

5. Important Notes

- All components must share a common ground.
- Verify the sensor voltage requirements before powering the circuit.
- Do not exceed the ESP32 input voltage limits.
- Check wiring and polarity before powering the system.

6. Pin Summary

Component| ESP32 GPIO
Skin LM35| 39
Environment LM35| 36
ADXL335 X| 35
ADXL335 Y| 32
ADXL335 Z| 33
Vibration Motor Control| 21

SENTRA – Smart Worker Safety Wearable