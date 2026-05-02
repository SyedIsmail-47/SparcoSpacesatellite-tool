#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_HMC5883_U.h>
#include <NMEAGPS.h>
#include <HardwareSerial.h>

// ------------------ Sensor Objects ------------------
Adafruit_BMP085 bmp;
Adafruit_MPU6050 mpu;
Adafruit_HMC5883_Unified mag = Adafruit_HMC5883_Unified(12345);

// ------------------ GPS Objects ------------------
NMEAGPS gps;
gps_fix fix;
HardwareSerial gpsSerial(2);  // UART2: RX=16, TX=17

// ESP32 Onboard LED
#define LED_PIN 2  

void displaySensorDetails(void) {
  sensor_t sensor;
  mag.getSensor(&sensor);
  Serial.println("------------------------------------");
  Serial.print("Sensor:       "); Serial.println(sensor.name);
  Serial.print("Driver Ver:   "); Serial.println(sensor.version);
  Serial.print("Unique ID:    "); Serial.println(sensor.sensor_id);
  Serial.print("Max Value:    "); Serial.print(sensor.max_value); Serial.println(" uT");
  Serial.print("Min Value:    "); Serial.print(sensor.min_value); Serial.println(" uT");
  Serial.print("Resolution:   "); Serial.print(sensor.resolution); Serial.println(" uT");  
  Serial.println("------------------------------------\n");
  delay(500);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22, 100000);  // I2C for ESP32-WROOM
  
  pinMode(LED_PIN, OUTPUT);

  // Initialize BMP085
  if (!bmp.begin()) {
    Serial.println("Could not find a valid BMP085 sensor, check wiring!");
    while (1) {}
  }

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) { delay(10); }
  }
  Serial.println("MPU6050 Found!");
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Initialize HMC5883L
  if (!mag.begin()) {
    Serial.println("Ooops, no HMC5883 detected ... Check your wiring!");
    while (1);
  }
  displaySensorDetails();

  // Initialize GPS UART
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("📡 NEO-6M GPS + Sensors Ready");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);

  // ------------------ BMP085 ------------------
  Serial.print("Temperature = "); Serial.print(bmp.readTemperature()); Serial.println(" *C");
  Serial.print("Pressure = "); Serial.print(bmp.readPressure()); Serial.println(" Pa");
  Serial.print("Altitude = "); Serial.print(bmp.readAltitude()); Serial.println(" meters");
  Serial.print("Pressure at sealevel (calculated) = "); Serial.print(bmp.readSealevelPressure()); Serial.println(" Pa");
  Serial.print("Real altitude = "); Serial.print(bmp.readAltitude(101500)); Serial.println(" meters\n");

  // ------------------ MPU6050 ------------------
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  Serial.print("Acceleration X: "); Serial.print(a.acceleration.x);
  Serial.print(", Y: "); Serial.print(a.acceleration.y);
  Serial.print(", Z: "); Serial.print(a.acceleration.z); Serial.println(" m/s^2");
  Serial.print("Rotation X: "); Serial.print(g.gyro.x);
  Serial.print(", Y: "); Serial.print(g.gyro.y);
  Serial.print(", Z: "); Serial.print(g.gyro.z); Serial.println(" rad/s");
  Serial.print("Temperature (MPU): "); Serial.print(temp.temperature); Serial.println(" degC\n");

  // ------------------ HMC5883L ------------------
  sensors_event_t event; 
  mag.getEvent(&event);
  Serial.print("Mag X: "); Serial.print(event.magnetic.x);
  Serial.print("  Y: "); Serial.print(event.magnetic.y);
  Serial.print("  Z: "); Serial.print(event.magnetic.z); Serial.println(" uT");
  float heading = atan2(event.magnetic.y, event.magnetic.x);
  float declinationAngle = 0.22; // Adjust for your location
  heading += declinationAngle;
  if (heading < 0) heading += 2 * PI;
  if (heading > 2 * PI) heading -= 2 * PI;
  float headingDegrees = heading * 180 / M_PI;
  Serial.print("Heading (degrees): "); Serial.println(headingDegrees);

  // ------------------ GPS ------------------
  bool gpsDataPrinted = false;
  while (gps.available(gpsSerial)) {
    fix = gps.read();
    Serial.println("====== GPS Data ======");
    if (fix.valid.location) {
      Serial.print("Latitude : "); Serial.println(fix.latitude(), 6);
      Serial.print("Longitude: "); Serial.println(fix.longitude(), 6);
    } else {
      Serial.println("GPS not connected yet");
      Serial.println("Latitude : 0.000000");
      Serial.println("Longitude: 0.000000");
    }

    if (fix.valid.altitude) {
      Serial.print("Altitude : "); Serial.print(fix.altitude()); Serial.println(" m");
    }

    if (fix.valid.date && fix.valid.time) {
      Serial.print("Date     : ");
      Serial.print(fix.dateTime.day); Serial.print("/");
      Serial.print(fix.dateTime.month); Serial.print("/");
      Serial.println(fix.dateTime.year);
      Serial.print("Time     : ");
      Serial.print(fix.dateTime.hours); Serial.print(":");
      Serial.print(fix.dateTime.minutes); Serial.print(":");
      Serial.println(fix.dateTime.seconds);
    }

    Serial.print("Satellites: "); Serial.println(fix.satellites);
    Serial.println("======================\n");
    gpsDataPrinted = true;
  }

  if (!gpsDataPrinted) {
    Serial.println("GPS not connected yet");
    Serial.println("Latitude : 0.000000");
    Serial.println("Longitude: 0.000000\n");
  }

  digitalWrite(LED_PIN, LOW);
  delay(5000);
}
