# Node-RED Dashboard Setup Guide for Environmental Monitor

## Prerequisites
- Raspberry Pi with Node-RED installed
- Node-RED Dashboard installed (node-red-dashboard)
- ESP32 running the environmental monitor code

## Step 1: Install Node-RED Dashboard
1. Open Node-RED in browser: http://your-pi-ip:1880
2. Go to Menu (☰) → Manage Palette
3. Click "Install" tab
4. Search for "node-red-dashboard"
5. Install the package

## Step 2: Create MQTT Input Nodes
1. Drag "mqtt in" node from palette
2. Configure MQTT broker:
   - Server: mqtt-dashboard.com
   - Port: 1883
   - Client ID: NodeRED_Dashboard
3. Create separate MQTT nodes for each topic:
   - sensors/temperature
   - sensors/humidity  
   - sensors/air_quality
   - sensors/all

## Step 3: Create Dashboard Widgets

### Temperature Gauge
1. Drag "gauge" node from dashboard palette
2. Configure:
   - Group: Create new group "Environmental Sensors"
   - Title: "Temperature"
   - Unit: "°C"
   - Range: 0 to 50
   - Color segments: Green (0-25), Yellow (25-35), Red (35-50)

### Humidity Gauge  
1. Drag another "gauge" node
2. Configure:
   - Group: "Environmental Sensors"
   - Title: "Humidity" 
   - Unit: "%"
   - Range: 0 to 100
   - Color segments: Red (0-30), Yellow (30-60), Green (60-100)

### Air Quality Gauge
1. Drag another "gauge" node
2. Configure:
   - Group: "Environmental Sensors"
   - Title: "Air Quality"
   - Unit: "PPM"
   - Range: 0 to 1000
   - Color segments: Green (0-100), Yellow (100-300), Red (300-1000)

### Historical Chart
1. Drag "chart" node from dashboard palette
2. Configure:
   - Group: "Environmental Sensors"
   - Title: "Sensor Trends"
   - Type: Line chart
   - X-axis: Last 1 hour
   - Y-axis: Auto

## Step 4: Add Function Nodes for Data Processing
1. For JSON data parsing:
   ```javascript
   // Parse JSON from sensors/all topic
   var data = JSON.parse(msg.payload);

   // Create separate outputs
   return [
       {payload: data.temperature, topic: "temperature"},
       {payload: data.humidity, topic: "humidity"}, 
       {payload: data.air_quality_ppm, topic: "air_quality"}
   ];
   ```

## Step 5: Connect and Deploy
1. Connect MQTT nodes to dashboard widgets
2. Add function nodes between MQTT and widgets if needed
3. Click "Deploy" button
4. Access dashboard: http://your-pi-ip:1880/ui

## Step 6: Additional Features

### Status Indicator
1. Add "ui_led" node for connection status
2. Connect to sensors/status topic

### Data Table
1. Add "ui_table" node to show latest readings
2. Use function node to format data

### Control Buttons (Optional)
1. Add "ui_button" nodes for system control
2. Connect to MQTT out nodes for sending commands

## Troubleshooting
- Check MQTT broker connection
- Verify ESP32 is publishing data
- Check Node-RED debug panel for errors
- Ensure all nodes are properly configured and deployed
