# Smart Environmental Monitor

## 🌡️ Overview
A complete IoT environmental monitoring system using ESP32, sensors, MQTT, and web dashboard - all compatible with Wokwi simulator.

## 🚀 Features
- **Real-time monitoring**: Temperature, humidity, and air quality
- **Wokwi compatible**: Test without physical hardware
- **MQTT integration**: Wireless data transmission
- **Professional dashboard**: Node-RED and web interface
- **Responsive design**: Works on desktop and mobile

## 📦 What's Included
- `esp32_environmental_monitor.ino` - Main Arduino code
- `libraries.txt` - Wokwi dependencies
- `*.csv` - Wiring guides and configurations
- `node_red_setup_guide.md` - Dashboard setup instructions
- `index.html` - Web dashboard
- `Smart_Environmental_Monitor_Guide.md` - Complete documentation

## 🔧 Quick Start

### 1. Wokwi Simulation
1. Go to [wokwi.com](https://wokwi.com)
2. Create new ESP32 project
3. Add DHT22 and MQ135 sensors
4. Wire according to `esp32_environmental_monitoring_connections.csv`
5. Copy Arduino code and libraries.txt
6. Start simulation

### 2. Hardware Setup (Optional)
- ESP32 DevKit ($8-12)
- DHT22 sensor ($5-8)
- MQ135 sensor ($3-5)
- Resistors and breadboard ($2-3)

### 3. Dashboard
- **Web**: Open `index.html` for instant dashboard
- **Node-RED**: Follow setup guide for full features

## 📊 Data Flow
```
ESP32 → WiFi → MQTT Broker → Dashboard
  ↓         ↓        ↓           ↓
Sensors   JSON   Real-time   Visualization
```

## 🔗 MQTT Topics
- `sensors/temperature` - Temperature (°C)
- `sensors/humidity` - Humidity (%)  
- `sensors/air_quality` - Air quality (PPM)
- `sensors/all` - Combined JSON data

## 🛠️ Testing
```bash
# Subscribe to all sensor data
mosquitto_sub -h mqtt-dashboard.com -t "sensors/#"

# Publish test data
mosquitto_pub -h mqtt-dashboard.com -t "sensors/temperature" -m "25.5"
```

## 📱 Screenshots
- System Architecture Diagram ✅
- Wokwi Simulation ✅
- Node-RED Dashboard ✅
- Web Interface ✅

## 🔧 Troubleshooting
- **WiFi Issues**: Use "Wokwi-GUEST" for simulation
- **MQTT Problems**: Check broker address (mqtt-dashboard.com:1883)
- **Sensor Errors**: Verify wiring and pull-up resistors
- **Dashboard Issues**: Check topic names and configuration

## 🚀 Extensions
- Add more sensors (pressure, light, motion)
- Database integration (InfluxDB)
- Mobile app development
- Cloud platform integration
- Machine learning analytics

## 📚 Documentation
See `Smart_Environmental_Monitor_Guide.md` for complete documentation including:
- Detailed implementation steps
- Performance optimization
- Security considerations
- Scaling strategies
- Educational resources

## 💡 Use Cases
- Home automation
- Office environment monitoring
- Educational IoT projects
- Industrial prototyping
- Smart city applications

## 🤝 Contributing
1. Fork the repository
2. Create feature branch
3. Commit changes
4. Push to branch
5. Create Pull Request

## 📄 License
MIT License - see LICENSE file for details

## 🔗 Resources
- [Wokwi ESP32 Simulator](https://wokwi.com)
- [Node-RED Documentation](https://nodered.org/docs/)
- [MQTT Protocol Guide](https://mqtt.org/)
- [ESP32 Documentation](https://docs.espressif.com/)

---
**Built with ❤️ for the IoT community**
