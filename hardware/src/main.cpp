#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* mqtt_server = "broker.hivemq.com"; // Public broker for demo

WiFiClient espClient;
PubSubClient client(espClient);
Servo doorLock;

const int servoPin = 18;
const int sensorPin = 19; // Magnetic door sensor

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  Serial.println(message);

  if (message == "UNLOCK") {
    doorLock.write(90); // Unlock position
    client.publish("smartdoor/status", "UNLOCKED");
    delay(5000); // Keep unlocked for 5 seconds
    doorLock.write(0); // Lock position
    client.publish("smartdoor/status", "LOCKED");
  } else if (message == "LOCK") {
    doorLock.write(0);
    client.publish("smartdoor/status", "LOCKED");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32SmartDoorClient")) {
      Serial.println("connected");
      client.publish("smartdoor/status", "ONLINE");
      client.subscribe("smartdoor/command");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  doorLock.attach(servoPin);
  doorLock.write(0); // Initially locked
  pinMode(sensorPin, INPUT_PULLUP);
  
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  
  // Read sensor
  static int lastSensorState = -1;
  int sensorState = digitalRead(sensorPin);
  if (sensorState != lastSensorState) {
    if (sensorState == HIGH) {
      client.publish("smartdoor/sensor", "OPEN");
    } else {
      client.publish("smartdoor/sensor", "CLOSED");
    }
    lastSensorState = sensorState;
  }
}
