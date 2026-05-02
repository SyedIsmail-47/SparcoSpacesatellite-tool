#include <NMEAGPS.h>
#include <HardwareSerial.h>

// Create GPS object and serial port
NMEAGPS gps;
gps_fix fix;
HardwareSerial gpsSerial(2);  // UART2: RX=16, TX=17

void setup() {
  Serial.begin(115200);       // For Serial Monitor
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17); // For GPS Module

  Serial.println("📡 NEO-6M GPS test with NeoGPS");
}

void loop() {
  while (gps.available(gpsSerial)) {
    fix = gps.read();  // Read the latest GPS fix

    Serial.println("====== GPS Data ======");

    if (fix.valid.location) {
      Serial.print("Latitude : ");
      Serial.println(fix.latitude(), 6);

      Serial.print("Longitude: ");
      Serial.println(fix.longitude(), 6);
    } else {
      Serial.println("Location: Invalid");
    }

    if (fix.valid.altitude) {
      Serial.print("Altitude : ");
      Serial.print(fix.altitude());
      Serial.println(" m");
    }

    if (fix.valid.date && fix.valid.time) {
      Serial.print("Date     : ");
      Serial.print(fix.dateTime.day);
      Serial.print("/");
      Serial.print(fix.dateTime.month);
      Serial.print("/");
      Serial.println(fix.dateTime.year);

      Serial.print("Time     : ");
      Serial.print(fix.dateTime.hours);
      Serial.print(":");
      Serial.print(fix.dateTime.minutes);
      Serial.print(":");
      Serial.println(fix.dateTime.seconds);
    }

    Serial.print("Satellites: ");
    Serial.println(fix.satellites);

    Serial.println("======================\n");

    delay(1000);  // Optional
  }
}
