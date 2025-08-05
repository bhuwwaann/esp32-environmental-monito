# Smart Environmental Monitor - Complete Project Guide

## Project Overview
This project demonstrates how to build a complete IoT environmental monitoring system using:
- **ESP32 microcontroller** (Wokwi simulation compatible)
- **DHT22 sensor** for temperature and humidity
- **MQ135 sensor** for air quality monitoring
- **MQTT protocol** for data transmission
- **Node-RED dashboard** for data visualization

## Quick Start
1. **Hardware Setup**: Wire sensors to ESP32 according to connections.csv
2. **Wokwi Simulation**: Create project, add sensors, upload code
3. **MQTT Testing**: Use testing commands to verify data flow
4. **Dashboard**: Set up Node-RED with dashboard nodes
5. **Deploy**: Access dashboard and monitor real-time data

## System Architecture

### Hardware Components
- ESP32 DevKit V1 - Main microcontroller with WiFi
- DHT22 - Digital temperature and humidity sensor
- MQ135 - Analog air quality/gas sensor
- 10kΩ Resistors - Pull-up for DHT22 and load resistor for MQ135
- Breadboard and jumper wires - For connections

### Software Components  
- Arduino IDE - ESP32 programming environment
- Wokwi Simulator - Online ESP32 simulation platform
- MQTT Broker - Message broker (mqtt-dashboard.com)
- Node-RED - Flow-based programming for dashboard
- Raspberry Pi - Optional hardware for Node-RED hosting

## Implementation Steps

### Phase 1: Hardware Setup
1. Wire DHT22 to ESP32:
   - VCC → 3.3V
   - GND → GND
   - DATA → GPIO4 (with 10kΩ pull-up)

2. Wire MQ135 to ESP32:
   - VCC → 5V
   - GND → GND  
   - A0 → GPIO36 (with 10kΩ load resistor)
   - D0 → GPIO2 (optional)

### Phase 2: ESP32 Programming
1. Install required libraries:
   - WiFi.h (ESP32 WiFi)
   - PubSubClient.h (MQTT client)
   - DHT.h (DHT sensor)
   - ArduinoJson.h (JSON formatting)

2. Key features implemented:
   - WiFi connectivity with auto-reconnect
   - MQTT publishing every 10 seconds
   - JSON formatted sensor data
   - Serial monitoring for debugging
   - Wokwi simulator compatibility

### Phase 3: MQTT Data Flow
1. ESP32 publishes to topics:
   - sensors/temperature (°C)
   - sensors/humidity (%)
   - sensors/air_quality (PPM)
   - sensors/all (JSON format)

2. Data structure:
   ```json
   {
     "device_id": "ESP32_EnvMonitor",
     "timestamp": 12345,
     "temperature": 23.5,
     "humidity": 65.2,
     "air_quality_ppm": 150,
     "sensor_status": "OK"
   }
   ```

### Phase 4: Node-RED Dashboard
1. Install Node-RED and dashboard package
2. Create MQTT input nodes for each topic
3. Add dashboard widgets:
   - Temperature gauge (0-50°C)
   - Humidity gauge (0-100%)
   - Air quality gauge (0-1000 PPM)
   - Historical trend charts
   - System status indicators

4. Deploy and access at http://pi-ip:1880/ui

## Testing and Validation

### Wokwi Simulation
1. Create ESP32 project on wokwi.com
2. Add DHT22 and MQ135 sensors
3. Wire according to connection diagram
4. Upload Arduino code
5. Monitor serial output for status
6. Interact with sensors to test readings

### MQTT Testing
1. Use mosquitto_pub to send test data
2. Subscribe to topics with mosquitto_sub
3. Monitor Node-RED debug panel
4. Verify dashboard updates

### Common Issues
1. **WiFi Connection**: Use "Wokwi-GUEST" for simulation
2. **MQTT Errors**: Check broker address and port
3. **Sensor Issues**: Verify wiring and pull-up resistors
4. **Dashboard Problems**: Check topic names and node config

## Performance and Security

### Optimization
- Sensor reading: Every 2 seconds (DHT22 limitation)
- MQTT publishing: Every 10 seconds
- JSON payload optimization
- Connection resilience with auto-reconnect

### Security (Production)
- Private MQTT broker with authentication
- TLS/SSL encryption
- Device certificates
- Dashboard access control
- Network security (WPA2/WPA3)

## Extensions and Scaling

### Additional Sensors
- BME280 (pressure)
- Light sensors (LDR/BH1750)
- Motion detection (PIR)
- Sound level monitoring

### Advanced Features
- Database integration (InfluxDB)
- Machine learning analytics
- Mobile app development
- Cloud platform integration
- Multi-device support

### Cloud Platforms
- AWS IoT Core
- Google Cloud IoT
- Azure IoT Hub
- ThingSpeak
- Blynk

## Cost Analysis
- Hardware: $18-28 (ESP32, sensors, components)
- Software: Free (Arduino IDE, Node-RED)
- Services: $0-30/month (MQTT broker, cloud hosting)

## Educational Value
This project teaches:
- IoT system architecture
- Embedded programming (ESP32)
- Sensor integration (analog/digital)
- Wireless communication (WiFi/MQTT)
- Data visualization (dashboards)
- System integration and debugging

## Troubleshooting Guide

### WiFi Issues
- Check SSID/password
- Verify signal strength
- Use correct channel for Wokwi (6)

### MQTT Problems
- Confirm broker address/port
- Check client ID conflicts
- Monitor connection status
- Verify topic permissions

### Sensor Errors
- Check wiring connections
- Verify power supply voltage
- Test individual sensors
- Monitor serial output

### Dashboard Issues
- Verify Node-RED MQTT config
- Check topic name consistency
- Validate widget settings
- Review debug panel

## File Structure
```
Smart_Environmental_Monitor/
├── esp32_environmental_monitor.ino    # Main Arduino code
├── libraries.txt                      # Wokwi libraries
├── wiring_connections.csv             # Pin connections
├── mqtt_topics.csv                    # MQTT structure
├── node_red_setup_guide.md           # Dashboard setup
├── dashboard_config.json             # Widget configuration
├── mqtt_testing_commands.txt         # Testing commands
└── README.md                         # This guide
```

## Next Steps
1. **Deploy on Real Hardware**: Order components and build physical system
2. **Production Setup**: Configure private MQTT broker and security
3. **Database Integration**: Add InfluxDB for long-term data storage
4. **Mobile App**: Develop companion mobile application
5. **Scale Up**: Add multiple sensors and locations

## Support and Community
- Wokwi Discord: Online simulation help
- Arduino Forums: ESP32 programming support
- Node-RED Community: Dashboard development
- MQTT Community: Protocol and broker help
- GitHub: Code sharing and collaboration

This project provides a solid foundation for learning IoT development while creating a practical environmental monitoring solution suitable for home, office, or educational use.
