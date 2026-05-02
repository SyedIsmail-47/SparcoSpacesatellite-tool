#include <esp_now.h>
#include <WiFi.h>

// Struct for RF Data
typedef struct struct_message {
  float Temperature;
  float Altitude;
  float Pressure;
  float Heading;
  float Xacc;
  float Yacc;
  float Zacc;
  float Angaccx;
  float Angaccy;
  float Angaccz;
  float Magx;
  float Magy;
  float Magz;
  float Sat;
  float Lat;
  float Long;
  float GPSAlt;
} struct_message;

// Create a struct_message called myData
struct_message myData;

// New ESP-NOW receive callback
void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));

  // Get MAC address from recv_info
  char macStr[18];
  snprintf(macStr, sizeof(macStr),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           recv_info->src_addr[0], recv_info->src_addr[1], recv_info->src_addr[2],
           recv_info->src_addr[3], recv_info->src_addr[4], recv_info->src_addr[5]);

  Serial.print("From MAC: ");
  Serial.println(macStr);

  Serial.print("/*");
  Serial.print(myData.Temperature); Serial.print(",");
  Serial.print(myData.Altitude);    Serial.print(",");
  Serial.print(myData.Pressure);    Serial.print(",");
  Serial.print(myData.Heading);     Serial.print(",");
  Serial.print(myData.Xacc);        Serial.print(",");
  Serial.print(myData.Yacc);        Serial.print(",");
  Serial.print(myData.Zacc);        Serial.print(",");
  Serial.print(myData.Angaccx);     Serial.print(",");
  Serial.print(myData.Angaccy);     Serial.print(",");
  Serial.print(myData.Angaccz);     Serial.print(",");
  Serial.print(myData.Magx);        Serial.print(",");
  Serial.print(myData.Magy);        Serial.print(",");
  Serial.print(myData.Magz);        Serial.print(",");
  Serial.print(myData.Sat);         Serial.print(",");
  Serial.print(myData.Lat);         Serial.print(",");
  Serial.print(myData.Long);        Serial.print(",");
  Serial.print(myData.GPSAlt);
  Serial.print("*/\n");
}

void setup() {
  Serial.begin(115200);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register receive callback
  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("Receiver ready...");
}

void loop() {
  // Nothing here - ESP-NOW handles reception via callback
}
