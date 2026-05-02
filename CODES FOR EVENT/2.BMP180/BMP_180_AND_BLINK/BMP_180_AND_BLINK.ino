#include <Wire.h>
#include <Adafruit_BMP085.h>

// Create BMP180 object
Adafruit_BMP085 bmp;

// Define LED pin (GPIO 2 is common on ESP32-WROOM)
#define LED_PIN 2

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pinMode(LED_PIN, OUTPUT);

  // Initialize BMP180 sensor
  if (!bmp.begin()) {
    Serial.println("Could not find BMP180 sensor. Check wiring!");
    while (1); // Stop execution
  }

  Serial.println("BMP180 sensor initialized.");
}

void loop() {
  // Blink LED
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);

  // Read and print temperature and pressure
  float temperature = bmp.readTemperature();
  int32_t pressure = bmp.readPressure();

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" Pa");

  Serial.println("------------------------");

  delay(1000); // Wait before next reading
}
