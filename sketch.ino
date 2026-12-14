
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi details
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT details
const char* mqtt_server = "broker.hivemq.com";
const char* topic = "aditi/esp32/readings";

// Sensor and button pins
const int sensorPin = 34;
const int buttonPin = 25;

// Network clients
WiFiClient espClient;
PubSubClient client(espClient);

// Offline buffer
struct Reading {
  int value;
  unsigned long id;
};

Reading buffer[20];

int front = 0;
int rear = 0;
int count = 0;

unsigned long readingID = 0;

// Timers
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;
unsigned long lastReading = 0;

const unsigned long readingInterval = 3000;
const unsigned long reconnectInterval = 5000;

// Button test variables
bool simulateOutage = false;
bool lastButtonState = HIGH;

unsigned long outageStart = 0;

// Add reading to buffer
void addToBuffer(int value, unsigned long id) {

  if (count >= 20) {
    Serial.println("Buffer full! New reading dropped.");
    return;
  }

  buffer[rear].value = value;
  buffer[rear].id = id;

  rear = (rear + 1) % 20;
  count++;

  Serial.print("Stored offline. Buffer size: ");
  Serial.println(count);
}

// Send buffered readings
void flushBuffer() {

  while (count > 0 && client.connected()) {

    char message[80];

    snprintf(message, sizeof(message),
      "{\"id\":%lu,\"sensor\":%d}",
      buffer[front].id,
      buffer[front].value);

    if (client.publish(topic, message)) {

      Serial.print("Buffered reading sent: ");
      Serial.println(message);

      front = (front + 1) % 20;
      count--;

    } else {

      Serial.println("Publish failed. Keeping data.");
      break;
    }
  }
}

// Manage WiFi
void manageWiFi() {

  if (WiFi.status() != WL_CONNECTED) {

    if (millis() - lastWiFiAttempt >= reconnectInterval) {

      lastWiFiAttempt = millis();

      Serial.println("WiFi disconnected. Reconnecting...");

      WiFi.reconnect();
    }
  }
}

// Manage MQTT
void manageMQTT() {

  if (WiFi.status() == WL_CONNECTED &&
      !client.connected()) {

    if (millis() - lastMQTTAttempt >= reconnectInterval) {

      lastMQTTAttempt = millis();

      Serial.println("Connecting to MQTT...");

      if (client.connect("ESP32_Aditi_Logger")) {

        Serial.println("MQTT Connected!");

      } else {

        Serial.print("MQTT connection failed: ");
        Serial.println(client.state());
      }
    }
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP);

  WiFi.begin(ssid, password);

  client.setServer(mqtt_server, 1883);

  Serial.println("ESP32 IoT Offline Logger Started");
}

// Main loop
void loop() {

  // Detect button press
  bool buttonState = digitalRead(buttonPin);

  if (buttonState == LOW &&
      lastButtonState == HIGH &&
      !simulateOutage) {

    simulateOutage = true;
    outageStart = millis();

    client.disconnect();

    Serial.println("MQTT DISCONNECTED - TEST STARTED");
  }

  lastButtonState = buttonState;

  // End outage after 15 seconds
  if (simulateOutage &&
      millis() - outageStart >= 15000) {

    simulateOutage = false;

    Serial.println("TEST ENDED - RECONNECTING");
  }

  // Maintain connections
  manageWiFi();

  if (!simulateOutage) {
    manageMQTT();
  }

  // Maintain MQTT and send buffered data
  if (client.connected()) {

    client.loop();

    flushBuffer();
  }

  // Read sensor every 3 seconds
  if (millis() - lastReading >= readingInterval) {

    lastReading = millis();

    int sensorValue = analogRead(sensorPin);

    readingID++;

    char message[80];

    snprintf(message, sizeof(message),
      "{\"id\":%lu,\"sensor\":%d}",
      readingID, sensorValue);

    Serial.print("New Reading: ");
    Serial.println(message);

    if (client.connected()) {

      if (client.publish(topic, message)) {

        Serial.println("Published successfully!");

      } else {

        addToBuffer(sensorValue, readingID);
      }

    } else {

      addToBuffer(sensorValue, readingID);
    }
  }
}
