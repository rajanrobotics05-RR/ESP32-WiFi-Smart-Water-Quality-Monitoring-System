ESP32 Wi-Fi Smart Water Quality Monitoring System

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an educational water quality monitoring prototype using an ESP32 DevKit V1, analog TDS sensor, analog pH sensor and DS18B20 waterproof temperature sensor.

The ESP32 reads the sensor signals and displays:

- Estimated Total Dissolved Solids (TDS) in ppm
- Calibrated pH value
- Water temperature in °C
- Experimental warning status

The ESP32 creates its own Wi-Fi access point and hosts a smartphone-friendly web dashboard. No internet connection is required.

Features

- TDS monitoring
- pH monitoring
- Water temperature measurement
- Live smartphone web dashboard
- Automatic sensor data refresh
- Configurable warning limits in the firmware
- Wi-Fi Access Point operation
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
Analog TDS sensor kit| 1
Analog pH sensor kit| 1
DS18B20 waterproof temperature sensor| 1
4.7kΩ resistor| 1
10kΩ resistors| 2
10kΩ resistors for signal conditioning| As required
Breadboard and jumper wires| As required

Circuit Connections

ESP32 sensor connections

Sensor| Signal| ESP32
TDS module| Analog output through divider| GPIO34
pH module| Analog output through divider| GPIO35
DS18B20| DATA| GPIO4
DS18B20| VCC| 3.3V
DS18B20| GND| GND

Analog voltage dividers

For each analog sensor output, use a 10kΩ resistor from the sensor AO terminal to the ESP32 ADC input, and another 10kΩ resistor from the ADC input to GND.

This divides the sensor output voltage approximately by two.

The example sketch reconstructs the sensor output voltage using a divider ratio of 2.0.

Important: This wiring is suitable only if the sensor output does not exceed the voltage-divider design limit. Verify the actual maximum output voltage of your particular sensor board and confirm that the ESP32 ADC pin remains within its permitted range. If the module has a different output range, redesign the signal conditioning and update the divider ratio in the code.

DS18B20 connection

- DATA → GPIO4
- VCC → 3.3V
- GND → GND
- 4.7kΩ pull-up resistor between DATA and 3.3V

Ground connections

Connect the grounds of the sensor modules and ESP32 together, following the sensor manufacturers' isolation and wiring requirements.

Keep the pH probe electronics and BNC connector dry. Only the intended sensing end of the probe should be immersed.

Software Requirements

- Arduino IDE
- ESP32 board package
- OneWire library
- DallasTemperature library

The Wire library and Wi-Fi/WebServer libraries are included with the ESP32 Arduino core.

Install OneWire and DallasTemperature through Arduino IDE Library Manager.

Wi-Fi Configuration

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1
Controller| ESP32 DevKit V1

How to Use

1. Connect the TDS sensor analog output through its voltage divider to GPIO34.
2. Connect the pH sensor analog output through its voltage divider to GPIO35.
3. Connect the DS18B20 data wire to GPIO4.
4. Install the OneWire and DallasTemperature libraries.
5. Upload the Arduino sketch.
6. Open Serial Monitor at 115200 baud.
7. Calibrate the pH sensor using suitable standard buffer solutions.
8. Calibrate the TDS sensor using an appropriate standard solution.
9. Connect your smartphone to Rajan_Robotics.
10. Enter password RR123456.
11. Open http://192.168.4.1.
12. Observe the live sensor readings and warning status.

Working Principle

1. The TDS sensor responds to the electrical conductivity of the water sample.
2. The pH probe and interface board generate a voltage corresponding to the sample's pH.
3. The DS18B20 measures water temperature.
4. ESP32 reads the analog signals through ADC1 pins GPIO34 and GPIO35.
5. ESP32 reads the DS18B20 temperature through a digital one-wire interface.
6. The firmware applies configured calibration parameters and temperature compensation.
7. ESP32 hosts a local Wi-Fi dashboard.
8. The smartphone displays the latest measurements.

Parameters Displayed

Parameter| Unit| Description
TDS| ppm| Estimated dissolved-solids reading
pH| pH units| Calibrated acidity/alkalinity reading
Temperature| °C| Water temperature
Status| Text| Experimental threshold indication

Calibration

pH calibration

Use fresh, appropriate pH buffer solutions, typically pH 7.00 and pH 4.00, following the probe manufacturer's procedure.

Record the measured sensor output voltage at each buffer and enter those values in the sketch.

The example voltage constants are placeholders and must not be treated as universal calibration values.

TDS calibration

Use a suitable TDS or conductivity standard and follow the sensor manufacturer's calibration procedure. The TDS conversion in the example is an approximation and may need adjustment for the sensor board and probe.

Temperature

The TDS calculation uses temperature compensation based on the DS18B20 reading. If the temperature sensor is disconnected or returns an invalid reading, the code uses a nominal fallback temperature and indicates that the temperature sensor is unavailable.

Applications

- Educational water-monitoring projects
- Environmental sensor demonstrations
- Embedded systems laboratory experiments
- IoT monitoring prototypes
- Water-quality parameter demonstrations

Learning Outcomes

- Analog TDS sensor interfacing
- pH probe and interface module calibration
- ESP32 ADC measurement
- Analog voltage-divider design
- DS18B20 digital temperature sensing
- Temperature compensation concepts
- Wi-Fi Access Point configuration
- Web server development
- Sensor calibration and data interpretation

Troubleshooting

TDS or pH readings are unstable

- Check sensor connections and common ground.
- Use suitable sensor power supplies.
- Keep analog wires away from noisy power wiring.
- Allow probes and modules to stabilize.
- Verify the signal-conditioning circuit.

pH reading is incorrect

- Calibrate with fresh buffer solutions.
- Check the pH probe and interface board.
- Verify the two calibration voltages in the sketch.

Temperature is unavailable

- Check the DS18B20 DATA connection.
- Verify the 4.7kΩ pull-up resistor.
- Check the sensor wiring and library installation.

Dashboard does not open

- Connect to Rajan_Robotics.
- Open http://192.168.4.1.
- Check the Serial Monitor for the access-point IP.

Safety and Limitations

- This is an educational prototype, not a certified drinking-water testing instrument.
- TDS does not identify all contaminants or establish microbiological safety.
- pH alone cannot establish whether water is safe to drink.
- Sensor calibration and maintenance are essential for meaningful readings.
- Use only suitable low-voltage, water-resistant sensor probes.
- Keep ESP32, USB connections, power supplies and exposed electronics away from water.
- Do not use this project to certify drinking water or make health decisions.

Project Information

Project Number: 27
Project Name: ESP32 Wi-Fi Smart Water Quality Monitoring System
Controller: ESP32 DevKit V1
Sensors: TDS, pH and DS18B20
TDS ADC: GPIO34
pH ADC: GPIO35
Temperature Data: GPIO4
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32 Wi-Fi Smart Water Quality Monitoring System - Rajan Robotics](ESP32_WiFi_Smart_Water_Quality_Monitoring_System.png)
---

Rajan Robotics – Vision to Reality
