#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "Devang";
const char* password = "devang@123";

IPAddress node2IP(10, 253, 198, 230);
const uint16_t node2Port = 5005;

WiFiUDP udp;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println(" MESH-CUE NODE 1");
  Serial.println(" CSI TRANSMITTER");
  Serial.println("================================");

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

  Serial.print("Node 1 IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Node 2 IP: ");
  Serial.println(node2IP);

  udp.begin(5006);

  Serial.println("Transmitter ready.");
}

void loop()
{
  static uint32_t packetCount = 0;

  const char message[] = "MESH-CUE CSI TEST";

  udp.beginPacket(node2IP, node2Port);
  udp.write((const uint8_t*)message, sizeof(message));
  udp.endPacket();

  packetCount++;

  Serial.print("Packets sent: ");
  Serial.println(packetCount);

  delay(50);
}