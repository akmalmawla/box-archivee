
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// ==========================================
// 1. WIFI CONFIGURATION
// ==========================================

const char* ssid = "Kost Merah";
const char* wifi_password = "plastik1kiloan";

// ==========================================
// 2. MQTT SERVER CONFIGURATION
// ==========================================

// Gunakan domain yang terdaftar pada sertifikat TLS.
const char* mqtt_server = "mysuka.web.id/archive";
const int mqtt_port = 8883;

// Akun yang dibuat melalui setup-users.sh
const char* mqtt_user = "esp32";
const char* mqtt_password = "PASSWORD_MQTT_ESP32";

// ==========================================
// 3. DEVICE CONFIGURATION
// ==========================================

const char* device_id = "ESP32_001";

// MQTT Topics - harus sesuai ACL Mosquitto
const char* topic_command = "esp32/ESP32_001/command";
const char* topic_status  = "esp32/ESP32_001/status";
const char* topic_ack     = "esp32/ESP32_001/ack";

// ==========================================
// 4. RELAY CONFIGURATION
// ==========================================

const int relayLampu = 25;
const int relayAC = 26;

// Relay aktif LOW
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// ==========================================
// 5. TLS CERTIFICATE
// ==========================================

// Tempelkan Root CA certificate yang dipercaya
// dan sesuai dengan rantai sertifikat domain MQTT.
// Jangan menggunakan private key server di sini.

static const char* root_ca = R"EOF(
-----BEGIN CERTIFICATE-----
TEMPELKAN_ROOT_CA_CERTIFICATE_DI_SINI
-----END CERTIFICATE-----
)EOF";

// ==========================================
// 6. MQTT CLIENT
// ==========================================

WiFiClientSecure espClient;
PubSubClient client(espClient);

// ==========================================
// 7. PUBLISH STATUS
// ==========================================

void publishStatus(const char* message) {

  if (client.connected()) {
    client.publish(topic_status, message, true);
  }

}

// ==========================================
// 8. PUBLISH ACKNOWLEDGEMENT
// ==========================================

void publishAck(const char* message) {

  if (client.connected()) {
    client.publish(topic_ack, message);
  }

}

// ==========================================
// 9. MQTT CALLBACK
// ==========================================

void callback(char* topic, byte* payload, unsigned int length) {

  String receivedTopic = String(topic);
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();

  Serial.println();
  Serial.println("========== MQTT MESSAGE ==========");
  Serial.print("Topic   : ");
  Serial.println(receivedTopic);
  Serial.print("Payload : ");
  Serial.println(message);

  if (receivedTopic != topic_command) {
    return;
  }

  // ==================================
  // KONTROL LAMPU
  // ==================================

  if (message == "LAMPU_ON") {

    digitalWrite(relayLampu, RELAY_ON);

    publishStatus("LAMPU_ON");

    publishAck("ESP32_001: LAMPU_ON diterima");

    Serial.println("Lampu MENYALA");

  }

  else if (message == "LAMPU_OFF") {

    digitalWrite(relayLampu, RELAY_OFF);

    publishStatus("LAMPU_OFF");

    publishAck("ESP32_001: LAMPU_OFF diterima");

    Serial.println("Lampu MATI");

  }

  // ==================================
  // KONTROL AC
  // ==================================

  else if (message == "AC_ON") {

    digitalWrite(relayAC, RELAY_ON);

    publishStatus("AC_ON");

    publishAck("ESP32_001: AC_ON diterima");

    Serial.println("AC MENYALA");

  }

  else if (message == "AC_OFF") {

    digitalWrite(relayAC, RELAY_OFF);

    publishStatus("AC_OFF");

    publishAck("ESP32_001: AC_OFF diterima");

    Serial.println("AC MATI");

  }

  else {

    publishAck("ESP32_001: COMMAND_TIDAK_DIKENAL");

    Serial.println("Command tidak dikenali!");

  }

}

// ==========================================
// 10. WIFI CONNECTION
// ==========================================

void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, wifi_password);

  Serial.print("Menghubungkan WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");

  }

  Serial.println();
  Serial.println("WiFi berhasil terhubung!");

  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());

}

// ==========================================
// 11. MQTT RECONNECT
// ==========================================

void reconnectMQTT() {

  while (!client.connected()) {

    Serial.println("Menghubungkan ke MQTT Broker...");

    String clientId =
      "ESP32Controller-" +
      String(random(0xffff), HEX);

    if (client.connect(
          clientId.c_str(),
          mqtt_user,
          mqtt_password
        )) {

      Serial.println("MQTT berhasil terhubung!");

      // Subscribe command
      if (client.subscribe(topic_command)) {

        Serial.println("Subscribe command berhasil!");

      }

      // Kirim status awal
      publishStatus("ESP32_ONLINE");

      publishAck("ESP32_001: DEVICE_CONNECTED");

    }

    else {

      Serial.print("MQTT gagal. State: ");
      Serial.println(client.state());

      delay(5000);

    }

  }

}

// ==========================================
// 12. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Inisialisasi relay
  pinMode(relayLampu, OUTPUT);
  pinMode(relayAC, OUTPUT);

  // Kondisi awal relay OFF
  digitalWrite(relayLampu, RELAY_OFF);
  digitalWrite(relayAC, RELAY_OFF);

  // Koneksi WiFi
  connectWiFi();

  // Konfigurasi TLS
  espClient.setCACert(root_ca);

  // Konfigurasi MQTT
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  // Waktu tunggu jaringan
  client.setKeepAlive(30);
  client.setSocketTimeout(10);

}

// ==========================================
// 13. MAIN LOOP
// ==========================================

void loop() {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi terputus!");

    connectWiFi();

  }

  if (!client.connected()) {

    reconnectMQTT();

  }

  client.loop();

}
