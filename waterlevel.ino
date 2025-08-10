#define BLYNK_TEMPLATE_ID "TMPL6wSq3s629"
#define BLYNK_TEMPLATE_NAME "pemantauan banjir"
#define BLYNK_AUTH_TOKEN "-3OruQyh6Z_WLSlPx9JJccwXFgMucCDN"
#define TRIG_PIN 14
#define ECHO_PIN 12

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <BlynkSimpleEsp32.h>
#include <HTTPClient.h>

// Inisialisasi fungsi
void sendSensor();
void sendTelegram(String message);

//definisi wifi
char ssid[] = "F";
char pass[] = "12345678";

// Telegram
String BOT_TOKEN = "7631992301:AAG-TlnjR_KmUhgbG6vVIaXpCAVcONE_TiA";
String CHAT_ID = "-4910502348";

//Blynk
BlynkTimer timer;
String lastStatus = "";

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  
  timer.setInterval(60000L, sendSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}