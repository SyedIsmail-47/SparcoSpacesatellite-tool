#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Important: Start WiFi in station mode before getting MAC address
  WiFi.mode(WIFI_STA);

  // Wait a little for WiFi hardware to be ready
  delay(100);

  // Get MAC address
  String mac = WiFi.macAddress();

  Serial.print("ESP32 MAC Address: ");
  Serial.println(mac);
}

void loop() {
  // nothing
}
