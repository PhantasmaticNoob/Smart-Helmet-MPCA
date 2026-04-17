#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <TinyGPS++.h>
#include <WiFiClientSecure.h>

// -------- WIFI --------
const char* ssid = "1+";
const char* password = "11111111";

// -------- TELEGRAM --------
String botToken = "8771669226:AAHEPlpwawaBcDc-Cekso8hRwyyNWFy6lgU";
String chatID  = "5059978087";

// -------- PINS --------
#define BULB_PIN 26     // D26
#define GAS_PIN 32      // D32
#define LDR_PIN 35      // D35

// -------- GPS --------
HardwareSerial gpsSerial(2);
TinyGPSPlus gps;

// -------- MPU6050 --------
int16_t ax, ay, az;
float acc_magnitude;

// -------- THRESHOLDS --------
int gasThreshold = 875;
int lightThreshold = 500;
float accidentThreshold = 1.5;

// -------- FLAGS --------
bool accidentSent = false;
bool gasSent = false;

String urlEncode(String str) {
  String encodedString = "";
  char c;
  char code0;
  char code1;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (isalnum(c)) {
      encodedString += c;
    } else {
      code1 = (c & 0xf) + '0';
      if ((c & 0xf) > 9) code1 = (c & 0xf) - 10 + 'A';
      c = (c >> 4) & 0xf;
      code0 = c + '0';
      if (c > 9) code0 = c - 10 + 'A';
      encodedString += '%';
      encodedString += code0;
      encodedString += code1;
    }
  }
  return encodedString;
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("STARTING CODE...");

  pinMode(BULB_PIN, OUTPUT);

  Wire.begin();

  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0); // wake up MPU6050
  Wire.endTransmission(true);

  gpsSerial.begin(9600, SERIAL_8N1, 16, 17); // RX2, TX2

  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {

  // 🌫 GAS SENSOR
  static int gasCount = 0;
  int gasValue = analogRead(GAS_PIN);

  Serial.print("Gas: ");
  Serial.println(gasValue);

  if (gasValue > gasThreshold) {
    gasCount++;
  } else {
    gasCount = 0;
  }

  if (gasCount >= 5 && !gasSent) {
    sendTelegram("🌫 Air quality dangerous!");
    gasSent = true;
  }

  if (gasValue < gasThreshold - 300) {
    gasSent = false;
  }

  // 💡 LDR + BULB
  int lightValue = analogRead(LDR_PIN);
  Serial.println(lightValue);

  if (lightValue < lightThreshold) {
    digitalWrite(BULB_PIN, HIGH);
  } else {
    digitalWrite(BULB_PIN, LOW);
  }

  // 📍 GPS UPDATE
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // 🚨 ACCIDENT DETECTION
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();

  acc_magnitude = sqrt(ax * ax + ay * ay + az * az) / 16384.0;

  Serial.println();
  Serial.println(acc_magnitude);

  if (acc_magnitude > 1.3 && !accidentSent) {
    String location = getLocation();
    sendTelegram("🚨 Accident detected!\n📍 " + location);
    accidentSent = true;
  }

  if (acc_magnitude < 1.2) {
    accidentSent = false;
  }

  delay(2000);
}

// -------- GPS LOCATION --------
String getLocation() {
  if (gps.location.isValid()) {
    String lat = String(gps.location.lat(), 6);
    String lon = String(gps.location.lng(), 6);
    return "https://maps.google.com/?q=" + lat + "," + lon;
  } else {
    return "Location not available";
  }
}

// -------- TELEGRAM FUNCTION --------
void sendTelegram(String message) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;

    String url = "https://api.telegram.org/bot" + botToken +
                 "/sendMessage?chat_id=" + chatID +
                 "&text=" + urlEncode(message);

    http.begin(client, url);
    int httpCode = http.GET();

    Serial.print("HTTP Code: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      String payload = http.getString();
      Serial.println(payload);
    } else {
      Serial.print("Error on HTTP request: ");
      Serial.println(http.errorToString(httpCode).c_str());
    }
    http.end();
  }
}