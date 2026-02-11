#include <Arduino.h>
#include "mqtt_manager.h"
#include "WiFiNINA.h"
#include "arduino_secrets.h"
#include "ArduinoLowPower.h"

//function prototypes
void printWiFiStatus();
static bool connectWiFiBurst();
static void wifiDisconnect();
void goToSleepSeconds(uint32_t s);
int readHumidity();

char ssid[] = SECRET_SSID;  
char pass[] = SECRET_PASS; 

// Topics MQTT
const char* TOPIC_STATUS   = "devices/irrigation-system/status";
const char* TOPIC_HUMIDITY = "devices/irrigation-system/humidity";
// commands topic to receive commands
const char* TOPIC_CMD      = "devices/irrigation-system/commands"; 


const int HUMIDITY_THRESHOLD = 840; // Define a threshold for humidity
const uint32_t SLEEP_SECONDS = 1; // Sleep duration in seconds

int SensorPin = A0; //Analog humidity sensor pin
int PIN_PUMP_GATE = 12u; //Mosfet Pin
int PIN_PUMP_STATUS = LED_BUILTIN; //LED to indicate pump status

const char broker [] = "192.168.1.109";
int port = 1883;

MqttManager *mqttManager;

void setup() {
  Serial.begin(9600);
  unsigned long serialStart = millis();
  const unsigned long SERIAL_TIMEOUT_MS = 2000; // tiempo límite en ms

  // espera hasta que Serial esté listo o se agote el timeout
  while (!Serial && (millis() - serialStart) < SERIAL_TIMEOUT_MS) {
    delay(5000);
  }
  Serial.println("Automatic Irrigation System");
  pinMode(SensorPin, INPUT);
  pinMode(PIN_PUMP_GATE, OUTPUT);
  pinMode(PIN_PUMP_STATUS, OUTPUT);
  digitalWrite(PIN_PUMP_GATE, LOW);
  digitalWrite(PIN_PUMP_STATUS, LOW);
  mqttManager = new MqttManager(broker, port);

}

void loop() {

  int humidity = readHumidity();
  //mqttManager->publish("devices/irrigation-system/humidity", String(humidity).c_str());
  // Control an LED based on the humidity value
  if(humidity>=HUMIDITY_THRESHOLD)
  {
    Serial.println("Activating pump");
    Serial.print("Humidity: ");
    Serial.println(humidity);
    digitalWrite(PIN_PUMP_GATE,HIGH);
    while(humidity = readHumidity()>=HUMIDITY_THRESHOLD)
    {
      delay(500);
    }
    digitalWrite(PIN_PUMP_GATE,LOW);
    Serial.println("Activating pump");
    Serial.print("Humidity: ");
    Serial.println(humidity);
    Serial.println("Deactivating pump");
  }
  else
  {
    Serial.println("Deactivating pump");
    Serial.print("Humidity: ");
    Serial.println(humidity);
    digitalWrite(PIN_PUMP_GATE,LOW);
  }
  if(connectWiFiBurst()) {
    mqttManager->burstPublish("devices/irrigation-system/humidity", String(humidity).c_str());
  }
  wifiDisconnect();
  digitalWrite(PIN_PUMP_STATUS, HIGH); // Update pump status LED
  delay(1000); // Short delay to ensure the pump status LED is updated before sleeping
  digitalWrite(PIN_PUMP_STATUS, LOW); // Turn off pump status LED before sleeping
  
  goToSleepSeconds(SLEEP_SECONDS);
}

// put function definitions here:
void printWiFiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("Signal strength (RSSI): ");
  Serial.print(rssi);
  Serial.println(" dBm");
}

//---------------------------------------------------
// WiFi connection function
//---------------------------------------------------
static bool connectWiFiBurst() {

  unsigned long t0 = millis();
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < 8000) { // 8 s
    delay(200);
  }
  return (WiFi.status() == WL_CONNECTED);
}

static void wifiDisconnect() {
  WiFi.end();
  delay(100);
}

void goToSleepSeconds(uint32_t s)  {

  //Disable unused peripherals
  LowPower.deepSleep(s*1000);


}

int readHumidity() {

  return analogRead(SensorPin);
}
