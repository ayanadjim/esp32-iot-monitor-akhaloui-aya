#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT22

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "iotmonitor/akhaloui-aya/temperature";

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHT_PIN, DHT_TYPE);

void connecterWiFi() {
  Serial.print("Connexion Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wi-Fi connecté");
}

void connecterMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connexion MQTT");
    String clientId = "esp32-" + String(random(0, 9999));
    if (mqtt.connect(clientId.c_str())) {
      Serial.println();
      Serial.println("MQTT connecté");
    } else {
      Serial.print(" échec, code : ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  connecterWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqtt.connected()) {
    connecterMQTT();
  }
  mqtt.loop();

  float temperature = dht.readTemperature();

  if (!isnan(temperature)) {
    String message = "{\"temperature\":" + String(temperature) +
                     ",\"unit\":\"C\"}";
    mqtt.publish(MQTT_TOPIC, message.c_str());

    Serial.print("Publié sur ");
    Serial.print(MQTT_TOPIC);
    Serial.print(" : ");
    Serial.println(message);
  } else {
    Serial.println("Erreur de lecture du capteur DHT22");
  }

  delay(2000);
}
