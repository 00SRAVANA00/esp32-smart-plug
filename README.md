This project implements a smart plug system using ESP32 that allows remote control of an electrical appliance through a web interface.
The ESP32 creates a WiFi hotspot and hosts a local web server, enabling users to control a relay module from any connected device.

FEATURES
Remote ON/OFF control of relay
Web-based control interface
Real-time status display
ESP32 Soft Access Point mode

HARDWARE REQUIREMENTS
ESP32 Development Board
Relay Module
Power Supply

TECHNOLOGIES USED
Arduino IDE
ESP32 WiFi Library
HTML, CSS, JavaScript
HTTP Server

WORKING PRINCIPLE
ESP32 creates a WiFi hotspot
User connects to ESP32 network
Web page opens in browser
User sends ON/OFF commands
ESP32 controls relay based on HTTP requests
