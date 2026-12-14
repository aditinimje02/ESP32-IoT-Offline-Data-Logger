# ESP32 IoT Data Logger with Offline Buffering

## Project Overview
This project is an ESP32-based IoT Data Logger that collects sensor readings and publishes them to an MQTT broker using Wi-Fi.

The system includes automatic MQTT reconnection and offline data buffering to prevent readings from being lost during temporary network interruptions.

## Features
- ESP32-based sensor data collection
- Wi-Fi connectivity
- MQTT communication using PubSubClient
- Automatic MQTT reconnection
- Offline data storage using a circular buffer
- Automatic delivery of buffered readings after reconnection

## Components Used
- ESP32
- Potentiometer (simulated sensor)
- Push Button
- Wokwi Simulator

## Technologies Used
- Embedded C++
- ESP32
- Wi-Fi
- MQTT Protocol
- PubSubClient Library
- HiveMQ MQTT Broker
- Wokwi Simulator

## How It Works
1. ESP32 reads analog values from the potentiometer.
2. Sensor readings are published to the MQTT broker.
3. When MQTT connectivity is interrupted, readings are stored in a 20-entry RAM buffer.
4. The ESP32 attempts to reconnect automatically.
5. After reconnection, buffered readings are published to the broker.

## Testing
The project was simulated using Wokwi.

MQTT disconnection was simulated using a push button. Offline readings were stored and successfully delivered after MQTT reconnection.

Messages were verified using the HiveMQ WebSocket Client.

## Limitations
- The buffer stores data in RAM, so readings are lost after a restart or power failure.
- The current sensor input uses a simulated potentiometer.
- The buffer has a maximum capacity of 20 readings.

## Future Improvements
- Add a real temperature or environmental sensor.
- Implement persistent storage using non-volatile memory.
- Improve network failure testing.
- Add a real-time IoT monitoring dashboard.

## Simulation
Built and tested using Wokwi Simulator.
