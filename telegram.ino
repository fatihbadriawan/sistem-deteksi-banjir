void sendTelegram(String message) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient https;
  String url = "https://api.telegram.org/bot" + BOT_TOKEN +
               "/sendMessage?chat_id=" + CHAT_ID +
               "&text=" + message;
  https.begin(client, url);
  int httpCode = https.GET();
  if (httpCode > 0) {
    Serial.println("Telegram terkirim: " + message);
  } else {
    Serial.println("Gagal kirim Telegram");
  }
  https.end();
}
