#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <WiFiManager.h>

#if defined(FRIGUS_PROFILE_CAMERA)
#include <DHT.h>
#elif defined(FRIGUS_PROFILE_OUTDOOR)
#include <Adafruit_BMP085.h>
#include <Wire.h>
#else
#error "Select a Frigus profile in platformio.ini."
#endif

#include "secrets.h"

namespace {
constexpr uint32_t kReconnectIntervalMs = 5'000;
constexpr uint32_t kCameraIntervalMs = 30'000;
constexpr uint32_t kOutdoorIntervalMs = 60'000;
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
uint32_t lastReconnectAttempt = 0;
uint32_t lastPublish = 0;

#if defined(FRIGUS_PROFILE_CAMERA)
constexpr uint8_t kDhtPin = D4;
constexpr uint16_t kSeriesResistorOhm = 12'000;
DHT dht(kDhtPin, DHT11);
#endif

#if defined(FRIGUS_PROFILE_OUTDOOR)
Adafruit_BMP085 bmp;
#endif

String topic(const char* metric) {
  return String("frigus/") + FRIGUS_SITE_ID + "/" + FRIGUS_DEVICE_ID + "/" + metric;
}

bool publish(const char* metric, const char* payload) {
  const String destination = topic(metric);
  return mqtt.connected() && mqtt.publish(destination.c_str(), payload, true);
}

void connectMqtt() {
  if (mqtt.connected() || millis() - lastReconnectAttempt < kReconnectIntervalMs) return;
  lastReconnectAttempt = millis();
  const String availability = topic("availability");
  if (mqtt.connect(FRIGUS_DEVICE_ID, FRIGUS_MQTT_USERNAME, FRIGUS_MQTT_PASSWORD,
                   availability.c_str(), 1, true, "offline")) {
    mqtt.publish(availability.c_str(), "online", true);
    Serial.println("MQTT connected");
  } else {
    Serial.printf("MQTT failed: %d\n", mqtt.state());
  }
}

void setupOta() {
  ArduinoOTA.setHostname(FRIGUS_DEVICE_ID);
  if (String(FRIGUS_OTA_PASSWORD).length() > 0) ArduinoOTA.setPassword(FRIGUS_OTA_PASSWORD);
  ArduinoOTA.onStart([] { Serial.println("OTA started"); });
  ArduinoOTA.onEnd([] { Serial.println("OTA complete"); });
  ArduinoOTA.onError([](ota_error_t error) { Serial.printf("OTA error: %u\n", error); });
  ArduinoOTA.begin();
}

#if defined(FRIGUS_PROFILE_CAMERA)
void publishCamera() {
  char payload[128];
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();
  if (!isnan(humidity) && !isnan(temperature)) {
    snprintf(payload, sizeof(payload),
             "{\"temperature_c\":%.2f,\"humidity_percent\":%.2f}", temperature, humidity);
    publish("air", payload);
  }

  const uint16_t raw = analogRead(A0);
  if (raw > 0 && raw < 1023) {
    const float resistance = kSeriesResistorOhm * ((1023.0F / raw) - 1.0F);
    const float logarithm = log(resistance);
    const float temperatureC = (1.0F / (0.001129148F + 0.000234125F * logarithm +
                              0.0000000876741F * logarithm * logarithm * logarithm)) - 273.15F;
    snprintf(payload, sizeof(payload),
             "{\"temperature_c\":%.2f,\"resistance_ohm\":%.0f}", temperatureC, resistance);
    publish("thermistor", payload);
  }
}
#endif

#if defined(FRIGUS_PROFILE_OUTDOOR)
void publishOutdoor() {
  char payload[128];
  const float temperature = bmp.readTemperature();
  const int32_t pressure = bmp.readPressure();
  if (!isnan(temperature) && pressure > 0) {
    snprintf(payload, sizeof(payload),
             "{\"temperature_c\":%.2f,\"pressure_hpa\":%.2f}", temperature, pressure / 100.0F);
    publish("weather", payload);
  }
  const uint16_t raw = analogRead(A0);
  const long wetness = constrain(map(raw, 0, 1023, 100, 0), 0, 100);
  snprintf(payload, sizeof(payload), "{\"raw\":%u,\"wetness_percent\":%ld}", raw, wetness);
  publish("rain", payload);
}
#endif

void publishTelemetry() {
#if defined(FRIGUS_PROFILE_CAMERA)
  publishCamera();
#else
  publishOutdoor();
#endif
  char status[96];
  snprintf(status, sizeof(status), "{\"uptime_seconds\":%lu,\"wifi_rssi_dbm\":%d}",
           millis() / 1000UL, WiFi.RSSI());
  publish("status", status);
}

uint32_t interval() {
#if defined(FRIGUS_PROFILE_CAMERA)
  return kCameraIntervalMs;
#else
  return kOutdoorIntervalMs;
#endif
}
}  // namespace

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFiManager manager;
  if (!manager.autoConnect(FRIGUS_PROVISIONING_AP)) ESP.restart();
  mqtt.setServer(FRIGUS_MQTT_HOST, FRIGUS_MQTT_PORT);
#if defined(FRIGUS_PROFILE_CAMERA)
  dht.begin();
#else
  Wire.begin(D2, D1);
  if (!bmp.begin()) Serial.println("BMP180/BMP085 not found");
#endif
  setupOta();
}

void loop() {
  ArduinoOTA.handle();
  connectMqtt();
  mqtt.loop();
  if (mqtt.connected() && millis() - lastPublish >= interval()) {
    lastPublish = millis();
    publishTelemetry();
  }
}
