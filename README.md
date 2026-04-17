##Smart Helmet with Safety and Alert System
Overview

This project implements a Smart Helmet system using an ESP32 microcontroller to enhance rider safety. It integrates multiple sensors to detect helmet usage, accidents, environmental hazards, and low-light conditions, and sends alerts via Telegram when critical events occur.

###Features
Helmet wear detection using IR sensor
Accident detection using MPU6050 (accelerometer)
Location tracking using GPS module
Gas/air quality monitoring
Automatic light activation in low light using LDR
Real-time alert notifications via Telegram
Fully integrated embedded system using ESP32
System Architecture

The system continuously monitors sensor data and triggers actions based on predefined thresholds:

If helmet is not worn, the system can restrict operation
If an accident is detected, an alert along with GPS location is sent
If gas levels exceed safe limits, a warning is triggered
If low light is detected, the bulb is turned on automatically
Hardware Components
ESP32 DevKit V1
MPU6050 Accelerometer
GPS Module (NEO-6M / GY-GPS6MV2)
Gas Sensor (MQ series)
IR Sensor
LDR (Light Dependent Resistor)
LED or Bulb
Resistors (1kΩ recommended)
Breadboard and jumper wires
Circuit Connections (Summary)
Component	ESP32 Pin
IR Sensor	GPIO 27
Gas Sensor (Analog)	GPIO 34 / 32
LDR	GPIO 35
LED/Bulb	GPIO 26
MPU6050 SDA	GPIO 21
MPU6050 SCL	GPIO 22
GPS TX	GPIO 16
GPS RX	GPIO 17
Software Requirements
Arduino IDE
ESP32 Board Package

###Libraries required:

WiFi.h
HTTPClient.h
Wire.h
TinyGPS++
Telegram Integration
Create a bot using BotFather
Obtain the Bot Token
Obtain your Chat ID
Add them in the code:
