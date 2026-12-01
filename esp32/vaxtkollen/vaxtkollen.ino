// Växtkollen: skickar jordfukt med MQTT
// Kort: ESP32 Dev Module
// Sensor: Capacitive Soil Moisture Sensor v2.0
// Koppling: AOUT -> D34, GND -> GND, VCC -> VIN
#include <WiFi.h>
#include <PubSubClient.h>

// Wifi (fyll i ditt eget, men ladda aldrig upp ditt riktiga lösenord till GitHub)
const char* wifiNamn = "DITT_WIFI_NAMN";
const char* wifiLosen = "DITT_LOSENORD";

// MQTT
const char* broker = "test.mosquitto.org";
const char* topic = "mdu/vaxtkollen/jordfukt";

// Sensorn
int sensorPin = 34;
int torr = 2900;   // värdet i luft
int blot = 1080;   // värdet i vatten

WiFiClient wifiKlient;
PubSubClient mqtt(wifiKlient);

void kopplaWifi() {
  Serial.print("Kopplar till wifi");
  WiFi.begin(wifiNamn, wifiLosen);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" klart!");
}

void kopplaMqtt() {
  while (!mqtt.connected()) {
    Serial.print("Kopplar till MQTT...");
    String id = "vaxtkollen-" + String(random(10000));
    if (mqtt.connect(id.c_str())) {
      Serial.println(" klart!");
    } else {
      Serial.println(" misslyckades, försöker igen");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  kopplaWifi();
  mqtt.setServer(broker, 1883);
}

void loop() {
  if (!mqtt.connected()) {
    kopplaMqtt();
  }
  mqtt.loop();

  int varde = analogRead(sensorPin);
  int procent = map(varde, torr, blot, 0, 100);
  procent = constrain(procent, 0, 100);

  mqtt.publish(topic, String(procent).c_str());   // skickar t.ex. "45"
  Serial.print("Skickade: ");
  Serial.print(procent);
  Serial.println(" %");

  delay(5000);   // skicka var 5:e sekund
}
