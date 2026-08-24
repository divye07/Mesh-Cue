#include <WiFi.h>
#include "esp_wifi.h"
#include <WiFiUdp.h>

// =========================
// Wi-Fi
// =========================
const char* ssid = "Devang";
const char* password = "devang@123";

// =========================
// Raspberry Pi UDP
// =========================
WiFiUDP udp;

const char* pi_ip = "10.253.198.69";
const int pi_port = 5005;

// =========================
// CSI variables
// =========================
volatile uint32_t csi_count = 0;
volatile int last_csi_len = 0;
volatile int last_rssi = 0;

// =========================
// CSI CALLBACK
// =========================
void wifi_csi_rx_cb(void *ctx, wifi_csi_info_t *info)
{
  if (info == NULL || info->buf == NULL) {
    return;
  }

  csi_count++;

  last_csi_len = info->len;
  last_rssi = info->rx_ctrl.rssi;

  // Send every 10th CSI frame
  if (csi_count % 10 != 0) {
    return;
  }

  // UDP packet buffer
  char packet[1200];

  int pos = 0;

  // Header:
  // CSI,frame,RSSI,length,
  pos += snprintf(
    packet + pos,
    sizeof(packet) - pos,
    "CSI,%lu,%d,%d,",
    csi_count,
    info->rx_ctrl.rssi,
    info->len
  );

  // Add raw CSI bytes
  for (int i = 0;
       i < info->len && pos < (int)sizeof(packet) - 10;
       i++)
  {
    pos += snprintf(
      packet + pos,
      sizeof(packet) - pos,
      "%d",
      (int)info->buf[i]
    );

    if (i < info->len - 1) {
      pos += snprintf(
        packet + pos,
        sizeof(packet) - pos,
        ","
      );
    }
  }

  // =========================
  // Send UDP packet to Pi
  // =========================
  udp.beginPacket(pi_ip, pi_port);
  udp.write((uint8_t*)packet, pos);
  udp.endPacket();

  // =========================
  // Local Serial debug
  // =========================
  Serial.print("UDP CSI sent | Frame: ");
  Serial.print(csi_count);

  Serial.print(" | RSSI: ");
  Serial.print(info->rx_ctrl.rssi);

  Serial.print(" | Length: ");
  Serial.println(info->len);
}


// =========================
// SETUP
// =========================
void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println(" MESH-CUE NODE 2");
  Serial.println(" CSI RECEIVER");
  Serial.println("================================");

  // =========================
  // Connect Wi-Fi
  // =========================

  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");

  Serial.print("Node 2 IP: ");
  Serial.println(WiFi.localIP());

  // =========================
  // UDP
  // =========================

  udp.begin(5006);

  Serial.println("UDP CSI streaming ENABLED");

  Serial.print("Sending CSI to Pi: ");
  Serial.print(pi_ip);
  Serial.print(":");
  Serial.println(pi_port);

  // =========================
  // CSI callback
  // =========================

  esp_wifi_set_csi_rx_cb(
    wifi_csi_rx_cb,
    NULL
  );

  // =========================
  // CSI configuration
  // =========================

  wifi_csi_config_t csi_config = {};

  csi_config.lltf_en = true;

  csi_config.htltf_en = true;

  csi_config.stbc_htltf2_en = true;

  csi_config.ltf_merge_en = true;

  csi_config.channel_filter_en = true;

  csi_config.manu_scale = false;

  esp_wifi_set_csi_config(
    &csi_config
  );

  // =========================
  // Enable CSI
  // =========================

  esp_wifi_set_csi(true);

  Serial.println("CSI capture ENABLED");

  Serial.println("Waiting for CSI frames...");
}


// =========================
// LOOP
// =========================
void loop()
{
  delay(1000);

  Serial.print("CSI frames: ");
  Serial.print(csi_count);

  Serial.print(" | CSI length: ");
  Serial.print(last_csi_len);

  Serial.print(" | RSSI: ");
  Serial.println(last_rssi);
}