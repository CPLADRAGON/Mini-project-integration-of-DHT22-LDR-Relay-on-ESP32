Build Your Circuit with ESP32-S3

Project Overview

This project demonstrates how to use the ESP32-S3 devkit along with various sensors and modules to monitor environmental conditions and control outputs. Using the components provided, the ESP32-S3 is programmed to:

*   Read data from DHT22 (humidity and temperature sensor), a light sensor, and a relay module.
*   Display sensor readings in the serial port terminal.
*   Control LEDs based on room illumination.
*   Respond to temperature data requests via the serial port.

Components Used

*   ESP32-S3 Devkit
*   DHT22 (Temperature & Humidity sensor)
*   Light sensor
*   Relay module
*   Red LED (built-in or external)
*   Jumper wires, breadboard, and other circuit-building tools

Project Goals

Humidity and Temperature Monitoring

*   ESP32-S3 updates humidity and temperature data in the serial port terminal every 5 seconds.

Room Illumination Detection

*   The Red LED turns on or off depending on the room illumination.
    *   Strong illumination can be simulated using a phone torch.

Temperature Display on Demand

*   Users can request temperature data through the serial port, and ESP32-S3 responds by displaying the requested value.

Circuit Setup

*   Connect DHT22 sensor to ESP32-S3 (data pin to GPIO, power, ground).
*   Connect light sensor to ESP32-S3 analog input.
*   Connect relay module to ESP32-S3 digital output.
*   Connect Red LED to a GPIO pin (with resistor if needed).
*   Ensure all components share a common ground with the ESP32-S3.

⚠️ Make sure to double-check wiring to prevent damage to sensors or the ESP32-S3.

Programming Instructions

*   Use Arduino IDE or PlatformIO for programming the ESP32-S3.
*   Include libraries for DHT22 and serial communication.
*   Implement the following functionality in your code:
    *   Update humidity and temperature every 5 seconds.
    *   Check the light sensor value and turn the Red LED on/off accordingly.
    *   Listen for temperature requests through the serial port and display the temperature on demand.

Serial Monitor Output

Example output in the serial terminal:

```
Humidity: 45%  Temperature: 23°C
Room illumination: LOW → Red LED OFF
Room illumination: HIGH → Red LED ON
> Temp request received
Current Temperature: 23°C
```

Optional Improvements

*   Add data logging to an SD card or cloud service.
*   Visualize temperature and humidity using an OLED or TFT display.
*   Control multiple LEDs or actuators based on sensor thresholds.

License

This project is released under the MIT License.