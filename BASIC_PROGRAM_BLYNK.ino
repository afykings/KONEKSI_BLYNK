/* ============================================
   Blynk + ESP8266 NodeMCU
   V0 = SENSOR SUHU (Double, 0–300)
   V1 = LED (Integer, 0–1)
   ============================================ */

#define BLYNK_TEMPLATE_ID   "TMPLxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "Proyek IoT Suhu"
#define BLYNK_AUTH_TOKEN    "YourAuthTokenDisini"
#define BLYNK_PRINT         Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

// ---- Konfigurasi WiFi ----
char ssid[] = "NamaWiFi";
char pass[] = "PasswordWiFi";

// ---- Pin DHT & LED ----
#define DHTPIN  D2
#define DHTTYPE DHT11
#define LED_PIN D5

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ---- Kirim suhu ke V0 setiap 2 detik ----
void kirimSuhu() {
  float suhu = dht.readTemperature();

  if (isnan(suhu)) {
    Serial.println("Gagal baca sensor!");
    return;
  }

  Blynk.virtualWrite(V0, suhu);
  Serial.print("Suhu: ");
  Serial.println(suhu);
}

// ---- Terima perintah LED dari V1 (dashboard Blynk) ----
BLYNK_WRITE(V1) {
  int nilaiLED = param.asInt();
  digitalWrite(LED_PIN, nilaiLED);

  Serial.print("LED: ");
  Serial.println(nilaiLED == 1 ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Kirim suhu setiap 2000 ms
  timer.setInterval(2000L, kirimSuhu);
}

void loop() {
  Blynk.run();
  timer.run();
}