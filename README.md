# Industrial Electric Motor Monitoring System

An Industrial Internet of Things (IIoT) based condition monitoring
and fault detection system for industrial electric motors.

## Project Objectives

- Monitor motor surface temperature.
- Detect abnormal vibration activity.
- Provide real-time condition monitoring.
- Generate threshold-based warning alerts.
- Support preventive maintenance.
- Maintain historical sensor data.

## Hardware Components

| Component | Specification | ESP32 Pin |
| ----------- | --------------- | ----------- |
| Microcontroller | ESP32 DevKit V1 | - |
| Temperature Sensor | NTC 10K B3950 | GPIO34 |
| Fixed Resistor | 10 kOhm | Voltage Divider |
| Vibration Sensor | SW-420 | GPIO19 |
| LCD Display | 1602 I2C | GPIO21, GPIO22 |

## Software Technologies

- Arduino C++
- Python
- Tkinter
- SQLite
- Wi-Fi
- HTTP REST API
- JSON

## Planned Features

- Real-time temperature monitoring
- Vibration event counting
- LCD display
- Wi-Fi connectivity
- Fault detection
- Warning notifications
- Historical data visualization

## Development Roadmap

- [ ] V0.1.0 - Temperature monitoring
- [ ] V0.2.0 - Vibration monitoring
- [ ] V0.3.0 - Sensor integration
- [ ] V0.4.0 - LCD integration
- [ ] V0.5.0 - Wi-Fi communication
- [ ] V0.6.0 - Fault detection
- [ ] V0.7.0 - Desktop application
- [ ] V0.8.0 - Database integration
- [ ] V0.9.0 - Testing and calibration
- [ ] V1.0.0 - Final release

## Future Improvements

- Motor current monitoring
- Predictive maintenance analytics

## Author

Sahan Kaushalya

## Circuit Diagram

The following circuit illustrates the hardware architecture
of the Industrial Electric Motor Monitoring System.

![Motor Monitoring Circuit](hardware/diagrams/MotorWiring.png)

### Circuit Diagram Downloads

- [High Resolution PNG](hardware/diagrams/MotorWiring.png)
- [Editable SVG Diagram](hardware/schematics/MotorWiring.svg)
- [Download PDF](docs/MotorWiring.pdf)

## Hardware Pin Configuration

| Component | ESP32 Pin |
| ----------- | ----------- |
| NTC Temperature Sensor | GPIO34 |
| SW-420 Vibration Sensor | GPIO19 |
| LCD SDA | GPIO21 |
| LCD SCL | GPIO22 |
| INA219 SDA (Planned) | GPIO32 |
| INA219 SCL (Planned) | GPIO33 |
