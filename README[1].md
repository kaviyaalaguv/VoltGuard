# VoltGuard

### IoT-Based Industrial Equipment Condition Monitoring and Fault Detection System

## Overview

VoltGuard is an ESP32-based industrial equipment
condition monitoring prototype developed using
embedded systems and IoT communication.

The system monitors temperature, humidity,
simulated vibration and simulated electrical
current to identify abnormal operating conditions.

It provides local visual and audible alerts,
an OLED monitoring interface and a remote
browser-based dashboard through MQTT communication.

## Key Features

- Multi-parameter condition monitoring
- Normal, Warning and Critical classifications
- Hysteresis-based fault detection
- Consecutive-reading fault confirmation
- Invalid sensor data detection
- LED and buzzer alerts
- OLED monitoring interface
- Critical event counting
- Wi-Fi and MQTT communication
- JSON telemetry transmission
- Live web dashboard
- Temperature trend visualization
- Session event history
- Stale telemetry detection

## Components

- ESP32 development board
- DHT22 temperature and humidity sensor
- Two potentiometers
- SSD1306 OLED display
- Green, yellow and red LEDs
- Current-limiting resistors
- Piezoelectric buzzer

## Technologies

- Embedded C/C++
- Arduino Framework
- ESP32
- Wokwi Simulation
- GPIO and ADC
- I2C Communication
- Wi-Fi
- MQTT
- JSON
- HTML, CSS and JavaScript
- HiveMQ Public Broker

## System Operation

1. Acquire sensor readings.
2. Process analog and digital inputs.
3. Classify operating conditions.
4. Apply hysteresis and fault confirmation.
5. Activate local alerts.
6. Update the OLED display.
7. Publish telemetry through MQTT.
8. Visualize readings on the web dashboard.

## Live Simulation

https://wokwi.com/projects/483365837087863809

## Running the Project

1. Open the Wokwi simulation.
2. Start the ESP32 simulation.
3. Open VoltGuard_Dashboard.html in a browser.
4. Wait for the MQTT connection.
5. Adjust the simulated sensor inputs.
6. Observe the equipment status and telemetry.

## Screenshots

### Circuit Simulation

![Circuit](screenshots/circuit.png)

### Monitoring Dashboard

![Dashboard](screenshots/dashboard.png)

### Critical Fault Detection

![Critical Alert](screenshots/critical-alert.png)

## Applications

- Industrial equipment condition monitoring
- Motor health monitoring prototypes
- Equipment overheating detection
- Electrical load monitoring prototypes
- Maintenance monitoring systems

## Limitations

This project is an educational simulation.

Vibration and current values are generated using
potentiometers rather than physical industrial
sensors.

The operating thresholds are demonstration values.
Physical hardware validation and formal industrial
safety testing have not been performed.

MQTT communication uses a public broker and is
not intended for production or confidential data.

## Future Enhancements

- Physical sensor integration
- Secure MQTT communication
- Persistent database storage
- Historical fault analytics
- Automated validation testing
- Predictive maintenance algorithms

## Developer

Kaviya Alagu V
B.E. Electronics and Communication Engineering
