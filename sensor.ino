#define TINGGI_WADAH 20.0
#define TINGGI_SENSOR 40.0

void sendSensor() {
  long duration;
  float jarak, tinggi_air;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  jarak = (duration * 0.034) / 2.0;  // Jarak dari sensor ke permukaan air

  tinggi_air = TINGGI_SENSOR - jarak;
  if (tinggi_air < 0) tinggi_air = 0;
  if (tinggi_air > TINGGI_WADAH) tinggi_air = TINGGI_WADAH;

  String status;

if (tinggi_air < 5) {
  status = "AMAN"; // Air rendah
} else if (tinggi_air >= 5 && tinggi_air < 15) {
  status = "WASPADA";
} else {
  status = "BANJIR"; // Air mendekati penuh
}


  Blynk.virtualWrite(V0, jarak);        // Jarak dari sensor ke air
  Blynk.virtualWrite(V1, status);       // Status
  Blynk.virtualWrite(V2, tinggi_air);   // Tinggi air dari dasar

  Serial.print("Jarak sensor ke air: ");
  Serial.print(jarak);
  Serial.print(" cm | Tinggi air: ");
  Serial.print(tinggi_air);
  Serial.print(" cm | Status: ");
  Serial.println(status);

  if (status == "BANJIR" && lastStatus != "BANJIR") {
    sendTelegram("🚨 *PERINGATAN BANJIR!* Tinggi air: " + String(tinggi_air, 1) + " cm");
  }

  lastStatus = status;
}
