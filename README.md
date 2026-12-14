# VoltGuard
### IoT-Based Industrial Equipment Condition Monitoring

VoltGuard is a simulation-based embedded systems prototype designed to monitor industrial equipment conditions, identify abnormal operating parameters, and provide local and remote fault alerts.

## Live Demonstration

- [Live Monitoring Dashboard](https://kaviyaalaguv.github.io/VoltGuard/)
- [Interactive Wokwi Simulation](https://wokwi.com/projects/483365837087863809)

Run the Wokwi simulation to transmit live telemetry to the dashboard.

## Project Demonstration

### Circuit Architecture

![VoltGuard Circuit](circuit.png.png)

### Operating Conditions

| Normal | Warning | Critical |
|---|---|---|
| ![Normal](normal.png.png) | ![Warning](warning.png.png) | ![Critical](critical.png.png) |

### Live Monitoring Dashboard

![VoltGuard Dashboard](dashboard.png.png)


## Key Features

- Temperature and humidity monitoring using DHT22
- Simulated vibration and current monitoring
- NORMAL, WARNING and CRITICAL fault classification
- Hysteresis-based threshold management
- Consecutive-reading fault confirmation
- Invalid sensor data detection
- LED indicators and audible critical alerts
- OLED-based local monitoring
- Critical event counting and recovery detection
- Wi-Fi and MQTT telemetry
- Live web dashboard and temperature trend visualization

## System Architecture

```mermaid
flowchart TD
    A[DHT22 Sensor] --> D[ESP32]
    B[Simulated Vibration Input] --> D
    C[Simulated Current Input] --> D
    D --> E[Fault Detection Logic]
    E --> F[LED and Buzzer Alerts]
    E --> G[OLED Display]
    E --> H[MQTT Broker]
    H --> I[Live Web Dashboard]
```

## Components

| Component | Purpose |
|---|---|
| ESP32 | Processing and wireless communication |
| DHT22 | Temperature and humidity sensing |
| Potentiometer 1 | Simulated vibration input |
| Potentiometer 2 | Simulated current input |
| SSD1306 OLED | Local monitoring interface |
| Green LED | Normal condition |
| Yellow LED | Warning condition |
| Red LED | Critical condition |
| Buzzer | Audible critical alert |
| Resistors | LED current limiting |

## Fault Detection Thresholds

| Parameter | Warning | Critical |
|---|---|---|
| High temperature | >= 50 C | >= 70 C |
| Low temperature | <= 10 C | <= 0 C |
| Simulated vibration | >= 4 mm/s | >= 7 mm/s |
| Simulated current | >= 6 A | >= 10 A |

Hysteresis and consecutive-reading confirmation are used to reduce unnecessary state switching and transient alarms.

## Technologies

- ESP32
- Embedded C++
- Arduino Framework
- ADC and GPIO
- I2C Communication
- Wi-Fi
- MQTT
- JSON
- HTML, CSS and JavaScript
- Wokwi
- GitHub Pages

## Repository Structure

```
VoltGuard/
├── README.md
├── sketch.ino
├── diagram.json
├── libraries.txt
└── index.html
```

## Applications

- Industrial equipment condition monitoring
- Overheating detection
- Electrical overload monitoring
- Equipment maintenance support
- Remote IoT monitoring
- Embedded system functional testing

## Project Limitations

This project is a simulation-based engineering prototype.

Vibration and current measurements are represented using potentiometers rather than physical industrial sensors.

Thresholds are illustrative and require equipment-specific calibration before real-world deployment.

The public MQTT broker is used for demonstration purposes and is not intended for secure industrial communication.

## Future Improvements

- Physical sensor integration
- Historical database storage
- Secure MQTT communication
- Multi-device monitoring
- Automated fault notifications

## Author

Kaviya Alagu V

Electronics and Communication Engineering Graduate

[GitHub Profile](https://github.com/kaviyaalaguv)
