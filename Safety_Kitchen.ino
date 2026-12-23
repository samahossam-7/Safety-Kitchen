#define BLYNK_TEMPLATE_ID "TMPL2yBjQuMXy"
#define BLYNK_TEMPLATE_NAME "Safety Kitchen"
#define BLYNK_AUTH_TOKEN "E8pg3yTrz0sh3oBwT1OOJ--BvjHXExbV"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#define WIFI_SSID "Sama"
#define WIFI_PASS "Sama4444"
//=========
//      SAFETY KITCHEN SYSTEM
//=========
// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);
// Pins
#define FLAME_PIN 27
#define MQ2_PIN 34
#define DHT_PIN 4
// التعديل
#define BUZZER_PIN 25
#define LED_PIN 26
// DHT11
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);
#define FLAME_ACTIVE HIGH
const int SMOKE_THRESHOLD = 1500;
const float TEMP_THRESHOLD = 35.0;
unsigned long lastPageChange = 0;
unsigned long lastDHTRead = 0;
unsigned long lastBuzzerChange = 0;
int page = 0;
float temperature = NAN;
float humidity = NAN;
bool buzzerState = false;
bool lastDanger = false;
// [BLYNK] متغيرات الإرسال
unsigned long lastBlynkSend = 0;
unsigned long lastBlynkTry = 0;
float sentTemp = -100, sentHum = -100;
int sentGas = -1000;
bool sentFlame = false, sentDanger = false;
bool firstSend = true;
// [BLYNK] دالة الإرسال
void sendToBlynk(bool flameDetected, int smokeValue, bool smokeDetected,
                 bool tempDetected, bool danger) {
  if (!Blynk.connected()) return;
  if (danger && !sentDanger) {
    String msg;
    if (flameDetected)
      msg = "FIRE ALERT! Flame detected in the kitchen";
    else if (smokeDetected)
      msg = "GAS ALERT! Gas/smoke level: " + String(smokeValue);
    else
      msg = "HIGH TEMPERATURE: " + String(temperature, 1) + " C";
Blynk.logEvent("danger_alert", msg);
  }
  bool tempOk = !isnan(temperature);
  bool humOk = !isnan(humidity);
  bool changed =
      firstSend ||
      danger != sentDanger ||
      flameDetected != sentFlame ||
      abs(smokeValue - sentGas) >= 100 ||
      (tempOk && abs(temperature - sentTemp) >= 1.0) ||
      (humOk && abs(humidity - sentHum) >= 3.0);
  bool heartbeat = (millis() - lastBlynkSend >= 60000);
  if (changed || heartbeat) {
if (tempOk) Blynk.virtualWrite(V0, temperature);
if (humOk) Blynk.virtualWrite(V1, humidity);

Blynk.virtualWrite(V2, smokeValue);
Blynk.virtualWrite(V3, flameDetected ? 1 : 0);
Blynk.virtualWrite(V4, danger ? "DANGER" : "SAFE");

if (tempOk) sentTemp = temperature;
if (humOk) sentHum = humidity;

sentGas = smokeValue;
sentFlame = flameDetected;
sentDanger = danger;

lastBlynkSend = millis();
firstSend = false;
  }
}
void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);
  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  analogReadResolution(12);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Safety Kitchen");
  lcd.setCursor(0,1);
  lcd.print("Initializing");
  delay(2000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Blynk.config(BLYNK_AUTH_TOKEN);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("System Ready");
  lcd.setCursor(0,1);
  lcd.print("Monitoring...");
  delay(1500);
  lcd.clear();
  lastPageChange = millis();
}
void loop() {
    // [BLYNK] الاتصال من غير تعطيل
  if (WiFi.status() == WL_CONNECTED) {
    if (Blynk.connected()) {
      Blynk.run();
    } else if (millis() - lastBlynkTry >= 15000) {
      lastBlynkTry = millis();
      Blynk.connect(2000);
    }
  } else if (millis() - lastBlynkTry >= 15000) {
    lastBlynkTry = millis();
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
  // Read Sensors
  int flameValue = digitalRead(FLAME_PIN);
  int smokeValue = analogRead(MQ2_PIN);
  if (millis() - lastDHTRead >= 2000) {
    lastDHTRead = millis();
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
  }
  bool flameDetected = (flameValue == FLAME_ACTIVE);
  bool smokeDetected = (smokeValue > SMOKE_THRESHOLD);
  bool tempDetected = false;
  if (!isnan(temperature)) {
    tempDetected = (temperature >= TEMP_THRESHOLD);
  }
  bool danger = flameDetected || smokeDetected || tempDetected;
  //=========
  // LED + Buzzer
  //=========
  if (danger) {
// LED يفضل منور طول الخطر
digitalWrite(LED_PIN, HIGH);

// البازر يصفر متقطع
if (millis() - lastBuzzerChange >= 300) {
  lastBuzzerChange = millis();
  buzzerState = !buzzerState;
  digitalWrite(BUZZER_PIN, buzzerState);
}
  } else {
// إطفاء الليد والبازر
digitalWrite(LED_PIN, LOW);
digitalWrite(BUZZER_PIN, LOW);
buzzerState = false;
  }
  // [BLYNK] إرسال البيانات
  sendToBlynk(flameDetected, smokeValue, smokeDetected, tempDetected, danger);
  // Serial Monitor
  Serial.println("========");
  Serial.println("      SAFETY KITCHEN");
  Serial.println("========");
  Serial.print("Flame : ");
  Serial.println(flameDetected ? "DANGER" : "SAFE");
  Serial.print("Gas   : ");
  Serial.print(smokeValue);
  Serial.print(" (");
  Serial.print(smokeDetected ? "DANGER" : "SAFE");
  Serial.println(")");
  Serial.print("Temp  : ");
  if (isnan(temperature)) {
  Serial.println("Waiting...");
} else {
  Serial.print(temperature);
  Serial.print(" C (");
  Serial.print(tempDetected ? "HOT" : "SAFE");
  Serial.println(")");
}
Serial.print("Humidity : ");
if (isnan(humidity)) {
  Serial.println("Waiting...");
} else {
  Serial.print(humidity);
  Serial.println("%");
}
Serial.print("Blynk : ");
Serial.println(Blynk.connected() ? "Connected" : "Offline");
Serial.println("========");
// LCD Display
if (danger) {
  if (!lastDanger) lcd.clear();
  if (flameDetected) {
    lcd.setCursor(0,0);
    lcd.print("FIRE ALERT!    ");
    lcd.setCursor(0,1);
    lcd.print("Status:DANGER ");
  }
  else if (smokeDetected) {
    lcd.setCursor(0,0);
    lcd.print("Gas:");
    lcd.print(smokeValue);
    lcd.print("      ");
    lcd.setCursor(0,1);
    lcd.print("Status:DANGER ");
  }
  else if (tempDetected) {
    lcd.setCursor(0,0);
    lcd.print("Temp:");
    lcd.print(temperature,1);
    lcd.print("C   ");
    lcd.setCursor(0,1);
    lcd.print("Status:HOT    ");
  }
} else {
  if (lastDanger) {
    lcd.clear();
    lastPageChange = millis();
  }
  if (millis() - lastPageChange >= 2000) {
    page = (page + 1) % 3;
    lastPageChange = millis();
    lcd.clear();
  }
  if (page == 0) {
    lcd.setCursor(0,0);
    if (isnan(temperature)) {
      lcd.print("Temp:Waiting  ");
    } else {
      lcd.print("Temp:");
      lcd.print(temperature,1);
      lcd.print("C   ");
    }
    lcd.setCursor(0,1);
    lcd.print(tempDetected ? "Status:HOT    " : "Status:SAFE   ");
  }
  else if (page == 1) {
    lcd.setCursor(0,0);
    if (isnan(humidity)) {
      lcd.print("Humidity:Wait ");
    } else {
      lcd.print("Humidity:");
      lcd.print(humidity,0);
      lcd.print("%   ");
    }
    lcd.setCursor(0,1);
    lcd.print("Status:NORMAL ");
  }
  else if (page == 2) {
    lcd.setCursor(0,0);
    lcd.print("Gas:");
    lcd.print(smokeValue);
    lcd.print("      ");
    lcd.setCursor(0,1);
    lcd.print(smokeDetected ? "Status:DANGER " : "Status:SAFE   ");
  }
}
lastDanger = danger;
delay(100);
}