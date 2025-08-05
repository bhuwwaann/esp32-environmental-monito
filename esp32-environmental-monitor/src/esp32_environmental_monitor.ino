/*
 * Smart Environmental Monitor - ESP32 with DHT22, MQ135, and MQTT
 * Compatible with Wokwi Simulator
 * 
 * Hardware:
 * - ESP32 DevKit
 * - DHT22 (Temperature & Humidity sensor) - GPIO4
 * - MQ135 (Air Quality sensor) - GPIO36 (A0) for analog, GPIO2 for digital
 * 
 * Features:
 * - WiFi connectivity
 * - MQTT data publishing
 * - JSON formatted sensor data
 * - Error handling and reconnection
 * - Compatible with Wokwi simulator
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

// WiFi Configuration
const char* ssid = "Wokwi-GUEST";          // For Wokwi simulator
const char* password = "";                  // No password for Wokwi-GUEST

// MQTT Configuration  
const char* mqtt_server = "mqtt-dashboard.com";  // Public MQTT broker
const int mqtt_port = 1883;
const char* mqtt_client_id = "ESP32_EnvMonitor";

// MQTT Topics
const char* topic_temperature = "sensors/temperature";
const char* topic_humidity = "sensors/humidity"; 
const char* topic_air_quality = "sensors/air_quality";
const char* topic_status = "sensors/status";
const char* topic_all = "sensors/all";

// Sensor Configuration
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define MQ135_ANALOG_PIN 36  // A0
#define MQ135_DIGITAL_PIN 2

// Initialize sensors
DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient mqtt_client(espClient);

// Global variables
float temperature = 0.0;
float humidity = 0.0;
int air_quality_raw = 0;
int air_quality_ppm = 0;
bool sensor_status = true;

// Timing variables
unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
const long sensorInterval = 2000;    // Read sensors every 2 seconds
const long publishInterval = 10000;  // Publish to MQTT every 10 seconds

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== ESP32 Environmental Monitor Starting ===");

  // Initialize sensors
  dht.begin();
  pinMode(MQ135_DIGITAL_PIN, INPUT);

  // Initialize WiFi
  setupWiFi();

  // Initialize MQTT
  mqtt_client.setServer(mqtt_server, mqtt_port);
  mqtt_client.setCallback(mqttCallback);

  Serial.println("Setup completed successfully!");
  Serial.println("Sensor reading interval: 2 seconds");
  Serial.println("MQTT publish interval: 10 seconds");
  Serial.println("=====================================\n");
}

void loop() {
  // Maintain MQTT connection
  if (!mqtt_client.connected()) {
    reconnectMQTT();
  }
  mqtt_client.loop();

  // Read sensors periodically
  if (millis() - lastSensorRead >= sensorInterval) {
    readSensors();
    lastSensorRead = millis();
  }

  // Publish data periodically
  if (millis() - lastMqttPublish >= publishInterval) {
    publishSensorData();
    lastMqttPublish = millis();
  }

  delay(100); // Small delay for stability
}

void setupWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password, 6); // Channel 6 for Wokwi

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength (RSSI): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\nFailed to connect to WiFi!");
  }
}

void reconnectMQTT() {
  while (!mqtt_client.connected()) {
    Serial.print("Attempting MQTT connection to ");
    Serial.print(mqtt_server);
    Serial.print(":");
    Serial.print(mqtt_port);
    Serial.print("...");

    if (mqtt_client.connect(mqtt_client_id)) {
      Serial.println(" Connected!");

      // Publish connection status
      mqtt_client.publish(topic_status, "ESP32 Environmental Monitor Online");

      // Subscribe to control topics (optional)
      // mqtt_client.subscribe("sensors/control");

    } else {
      Serial.print(" Failed, rc=");
      Serial.print(mqtt_client.state());
      Serial.println(" Retrying in 5 seconds...");
      delay(5000);
    }
  }
}

void readSensors() {
  // Read DHT22 sensor
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Read MQ135 sensor
  air_quality_raw = analogRead(MQ135_ANALOG_PIN);

  // Convert analog reading to approximate PPM (basic conversion)
  // Note: This is a simplified conversion. For accurate readings, 
  // proper calibration is required based on the specific gas
  air_quality_ppm = map(air_quality_raw, 0, 4095, 10, 1000);

  // Check if DHT readings are valid
  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT sensor!");
    sensor_status = false;
  } else {
    temperature = temp;
    humidity = hum;
    sensor_status = true;

    // Print sensor readings to serial monitor
    Serial.println("--- Sensor Readings ---");
    Serial.printf("Temperature: %.2f°C\n", temperature);
    Serial.printf("Humidity: %.2f%%\n", humidity);
    Serial.printf("Air Quality: %d PPM (Raw: %d)\n", air_quality_ppm, air_quality_raw);
    Serial.printf("Sensor Status: %s\n", sensor_status ? "OK" : "ERROR");
    Serial.println("----------------------");
  }
}

void publishSensorData() {
  if (!mqtt_client.connected()) {
    Serial.println("MQTT not connected, skipping publish");
    return;
  }

  Serial.println("\n>>> Publishing sensor data to MQTT <<<");

  // Publish individual sensor readings
  char tempStr[10], humStr[10], aqStr[10];

  dtostrf(temperature, 6, 2, tempStr);
  dtostrf(humidity, 6, 2, humStr);
  sprintf(aqStr, "%d", air_quality_ppm);

  mqtt_client.publish(topic_temperature, tempStr);
  mqtt_client.publish(topic_humidity, humStr);
  mqtt_client.publish(topic_air_quality, aqStr);

  // Create and publish JSON payload
  DynamicJsonDocument doc(256);
  doc["device_id"] = mqtt_client_id;
  doc["timestamp"] = millis();
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  doc["air_quality_ppm"] = air_quality_ppm;
  doc["air_quality_raw"] = air_quality_raw;
  doc["sensor_status"] = sensor_status ? "OK" : "ERROR";
  doc["wifi_rssi"] = WiFi.RSSI();

  char jsonBuffer[512];
  serializeJson(doc, jsonBuffer);

  mqtt_client.publish(topic_all, jsonBuffer);

  Serial.printf("Published to %s: %.2f°C\n", topic_temperature, temperature);
  Serial.printf("Published to %s: %.2f%%\n", topic_humidity, humidity);
  Serial.printf("Published to %s: %d PPM\n", topic_air_quality, air_quality_ppm);
  Serial.printf("Published JSON to %s\n", topic_all);
  Serial.println(">>> MQTT publish completed <<<\n");
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived on topic: ");
  Serial.print(topic);
  Serial.print(". Message: ");

  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // Handle incoming MQTT messages (optional)
  // You can add control logic here
}

// Utility function to get air quality description  
String getAirQualityDescription(int ppm) {
  if (ppm < 50) return "Excellent";
  else if (ppm < 100) return "Good";
  else if (ppm < 200) return "Moderate";
  else if (ppm < 300) return "Poor";
  else return "Very Poor";
}
