SENTRA – Testing and Validation

1. Testing Overview

SENTRA requires hardware and software testing to evaluate sensor readings, data processing, and warning system behavior.

2. Temperature Sensor Testing

Two LM35 sensors are used to monitor:

- Skin surface temperature.
- Environmental temperature.

Testing should verify that both sensors provide stable and reasonable readings under different temperature conditions.

3. Accelerometer Testing

The ADXL335 is used to measure acceleration along three axes:

- X-axis
- Y-axis
- Z-axis

Testing should evaluate sensor stability, calibration, and response to movement.

4. Vibration Alert Testing

The vibration motor is controlled by the ESP32.

Testing should verify:

- Motor activation under programmed warning conditions.
- Correct vibration duration.
- Proper motor shutdown.
- Alert response consistency.

5. Connectivity Testing

Adafruit IO is used to receive sensor data through Wi-Fi.

Testing should verify successful connection and data transmission.

6. Validation Status

Testing and calibration are ongoing.

Actual measurements and test results will be documented here as they become available.

7. Future Testing

- Sensor calibration.
- Temperature response testing.
- Movement detection testing.
- Warning system reliability.
- Extended operating tests.

SENTRA – Smart Worker Safety Wearable