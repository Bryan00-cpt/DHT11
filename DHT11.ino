#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

const char* ssid = "uwase";
const char* password = "1234567890";
const char* servername = "http://192.168.137.1/DHT/insert.php";
#define DHTPIN D5
#define DHTTYPE DHT11
#define redpin D2
#define greenpin D6
#define bluepin D7
DHT dht(DHTPIN, DHTTYPE);
void setup() {
  Serial.begin(115200);

  dht.begin();
  pinMode(bluepin, OUTPUT);
  pinMode(redpin, OUTPUT);
  pinMode(greenpin, OUTPUT);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}
void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;
    http.begin(client, servername);
    http.addHeader("Content-Type", "application/json");
    StaticJsonDocument<200> uwase;
    uwase["Humudity_level"] = humidity;
    uwase["Temperature_level"] = temperature;
    String jsonDoc;
    serializeJson(uwase, jsonDoc);
    int responseCode = http.POST(jsonDoc);
    Serial.print("Response Code: ");
    Serial.println(responseCode);
    if (responseCode > 0) {
      Serial.println("Data inserted successfully!");
    } else {
      Serial.println("Server failed");
    }
    http.end();
  } else {
    Serial.println("Failed to connect to WiFi");
  }
  if (temperature >=0 && temperature <=30) {
    digitalWrite(bluepin, LOW);
    digitalWrite(redpin, HIGH);
    digitalWrite(greenpin, LOW);
  }
  else if (temperature >= 31 && temperature <= 50) {
    digitalWrite(redpin, LOW);
    digitalWrite(greenpin, HIGH);
    digitalWrite(bluepin, LOW);
  }
  else if (temperature >=51 && temperature <= 90 ){
    digitalWrite(bluepin, HIGH);
    digitalWrite(redpin, LOW);
    digitalWrite(greenpin, LOW);
  }
  else{
    Serial.print("No temperature");
  }
   delay(2000);
  }
