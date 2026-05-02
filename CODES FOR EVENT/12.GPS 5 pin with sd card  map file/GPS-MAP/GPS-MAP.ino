#include <NMEAGPS.h>
#include <HardwareSerial.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>

// GPS setup
NMEAGPS gps;
gps_fix fix;
HardwareSerial gpsSerial(2);  // RX=16, TX=17

// SD card chip select (use correct pin for your module)
#define SD_CS 5

File kmlFile;

unsigned long lastSaveTime = 0;
int fileIndex = 0;   // counter for filenames

// Function to start a new file
void startNewKML() {
  if (kmlFile) {
    // close previous file with footer
    kmlFile.println("</coordinates>");
    kmlFile.println("</LineString>");
    kmlFile.println("</Placemark>");
    kmlFile.println("</Document>");
    kmlFile.println("</kml>");
    kmlFile.flush();
    kmlFile.close();
  }

  // create a new file with unique name
  String filename = "/gps_" + String(fileIndex++) + ".kml";
  kmlFile = SD.open(filename.c_str(), FILE_WRITE);

  if (kmlFile) {
    Serial.print("📂 New file created: ");
    Serial.println(filename);

    // Write KML header
    kmlFile.println("<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
    kmlFile.println("<kml xmlns=\"http://www.opengis.net/kml/2.2\">");
    kmlFile.println("<Document>");
    kmlFile.println("<name>GPS Path</name>");
    kmlFile.println("<Placemark>");
    kmlFile.println("<LineString>");
    kmlFile.println("<tessellate>1</tessellate>");
    kmlFile.println("<coordinates>");
    kmlFile.flush();
  } else {
    Serial.println("❌ Failed to create new KML file!");
  }
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("📡 NEO-6M GPS with timed KML logging");

  if (!SD.begin(SD_CS)) {
    Serial.println("❌ SD Card Mount Failed!");
    return;
  }
  Serial.println("✅ SD Card initialized.");

  // start first file immediately
  startNewKML();
  lastSaveTime = millis();
}

void loop() {
  while (gps.available(gpsSerial)) {
    fix = gps.read();

    if (fix.valid.location) {
      Serial.println("====== GPS Data ======");
      Serial.print("Latitude : "); Serial.println(fix.latitude(), 6);
      Serial.print("Longitude: "); Serial.println(fix.longitude(), 6);

      // Satellites check
      if (fix.valid.satellites) {
        Serial.print("Satellites: ");
        Serial.println(fix.satellites);
      } else {
        Serial.println("Satellites: (not available yet)");
      }

      if (kmlFile) {
        // Save coordinates: longitude,latitude,altitude
        kmlFile.print(fix.longitude(), 6);
        kmlFile.print(",");
        kmlFile.print(fix.latitude(), 6);
        kmlFile.print(",");
        if (fix.valid.altitude) kmlFile.println(fix.altitude());
        else kmlFile.println("0");
        kmlFile.flush();
      }

      Serial.println("======================\n");
    }
  }

  // check every loop if 2 minutes passed
  if (millis() - lastSaveTime >= 120000) { // 120000 ms = 2 minutes
    startNewKML();
    lastSaveTime = millis();
  }
}
