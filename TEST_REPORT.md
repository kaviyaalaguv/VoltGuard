# VoltGuard — Functional Validation Report

## 1. Test Objective

Evaluate the functionality of the ESP32-based
equipment condition monitoring prototype,
including sensor acquisition, fault detection,
local alerts and remote telemetry.

## 2. Test Environment

- Platform: Wokwi ESP32 Simulation
- Firmware: VoltGuard V5.0
- Communication: Wi-Fi and MQTT
- Dashboard: GitHub Pages
- Sensor sampling interval: 2000 ms
- Fault confirmation: 3 consecutive readings

## 3. Functional Test Cases

| ID | Test Scenario | Expected Result | Result |
|---|---|---|---|
| TC01 | Normal operating conditions | Green LED and NORMAL status | Observed |
| TC02 | Temperature at 60°C | Yellow LED and WARNING status | Pending |
| TC03 | Temperature at 80°C | Red LED and CRITICAL status | Observed |
| TC04 | Simulated vibration above 7 mm/s | Critical vibration alert | Pending |
| TC05 | Simulated current above 10 A | Critical current alert | Pending |
| TC06 | Multiple abnormal parameters | MULTIPLE fault indication | Pending |
| TC07 | Return to normal conditions | Recovery after confirmation | Pending |
| TC08 | Temperature below 0°C | Critical low-temperature alert | Pending |
| TC09 | Temperature reduced from 75°C to 68°C | Critical state retained | Pending |
| TC10 | Temperature reduced below 65°C | Transition to warning after confirmation | Pending |
| TC11 | Wi-Fi and MQTT connectivity | Successful broker connection | Observed |
| TC12 | JSON telemetry transmission | Sensor readings published | Observed |
| TC13 | Remote dashboard integration | Live sensor values displayed | Observed |
| TC14 | Simulation stopped | Stale telemetry indication | Pending |
| TC15 | Invalid DHT22 sensor readings | Critical sensor error alert | Pending |

## 4. Fault Confirmation

The firmware requires three consecutive
readings before confirming ordinary state
transitions.

This introduces an intentional confirmation
delay to reduce transient false alarms.

Actual wall-clock response time may vary
depending on simulation speed and network
communication overhead.

## 5. Hysteresis Validation

Separate activation and recovery thresholds
are implemented to reduce repeated switching
between operating states.

| Parameter | Critical Activation | Critical Clearance |
|---|---|---|
| High temperature | >= 70°C | <= 65°C |
| Low temperature | <= 0°C | >= 3°C |
| Simulated vibration | >= 7 mm/s | <= 6 mm/s |
| Simulated current | >= 10 A | <= 9 A |

## 6. Validation Evidence

Refer to the project screenshots and live
simulation linked in README.md.

## 7. Current Validation Status

Basic monitoring, critical temperature
detection, MQTT communication and live
dashboard integration have been demonstrated.

Remaining test cases require systematic
execution and documentation.

## 8. Limitations

- Simulation-based validation only
- No physical hardware testing
- Illustrative operating thresholds
- Public MQTT broker dependency
- Simulated vibration and current inputs
- Fault history is not permanently stored

## 9. Conclusion

VoltGuard demonstrates the integration of
embedded programming, sensor monitoring,
fault classification, IoT communication
and remote visualization.

Further validation is required before any
real-world industrial implementation.

## Developer

Kaviya Alagu V
Electronics and Communication Engineering
