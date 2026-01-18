## License
This project is licensed under the MIT License.
# ESP32 Smart Solar Inverter with IoT Safety Monitoring

## Overview
This project presents the design and implementation of a PWM-based Smart Solar Inverter System integrated with IoT-enabled environmental safety monitoring. Unlike traditional inverter systems that focus solely on power conversion, this design actively monitors its surroundings and responds intelligently to hazardous conditions such as gas leakage, smoke, flame detection, and overheating.

The system is built around the ESP32 microcontroller, which manages inverter control, sensor data acquisition, automated safety responses, and wireless communication with IoT platforms.

---

## Key Features
- PWM-controlled DC-to-AC inverter (12V DC to 220V AC)
- ESP32-based control and automation
- Real-time monitoring of gas, smoke, flame, temperature, and humidity
- Automatic load disconnection and inverter shutdown during hazardous conditions
- Local alerts via buzzer and OLED display
- Remote monitoring and control via Blynk IoT
- Instant emergency notifications via Telegram
- Built-in fault and error code reporting
- Designed for low-cost, locally available components

---

## Hardware Components
- ESP32 microcontroller
- MOSFET-based H-bridge inverter stage
- MQ-2 gas and smoke sensor
- DHT22 temperature and humidity sensor
- Flame sensor
- Voltage sensing modules (battery input and AC output)
- I2C OLED display (128×64)
- Relay or contactor for load disconnection
- Buzzer or siren for local alerts

---

## System Architecture
The system is divided into three main sections:
1. Power Conversion Stage (PWM inverter)
2. Environmental Sensing and Monitoring
3. Control, Safety Logic, and IoT Communication

A detailed schematic is provided in the repository for reference and implementation.

---

## Software and Firmware
The firmware is written in Arduino C++ and runs on the ESP32 platform. It utilizes:
- ESP32 LEDC PWM hardware
- Blynk IoT platform for dashboards and remote control
- Telegram Bot API for emergency alert messaging
- FreeRTOS tasks for non-blocking operation

---

## Safety Logic
When hazardous conditions are detected:
1. Local audible alarm is activated
2. Emergency alerts are sent via Telegram and Blynk
3. Electrical load is automatically disconnected to eliminate ignition risks

---

## Repository Structure
