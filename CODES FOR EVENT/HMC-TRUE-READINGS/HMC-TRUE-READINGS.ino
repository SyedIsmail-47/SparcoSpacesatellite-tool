#include <Wire.h>
#include <QMC5883LCompass.h>

QMC5883LCompass compass;

// ---- Calibration values (from your test) ----
int16_t Xmin = -505, Xmax = 1117;
int16_t Ymin = -758, Ymax = 1475;
int16_t Zmin = -3778, Zmax = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  compass.init();

  Serial.println("QMC5883L Compass with Calibration (µT output)");
}

void loop() {
  compass.read();

  // Raw values from sensor
  int x = compass.getX();
  int y = compass.getY();
  int z = compass.getZ();

  // Apply calibration (normalize to -1 … +1)
  float x_norm = ((float)x - (Xmin + Xmax) / 2.0) / ((Xmax - Xmin) / 2.0);
  float y_norm = ((float)y - (Ymin + Ymax) / 2.0) / ((Ymax - Ymin) / 2.0);
  float z_norm = ((float)z - (Zmin + Zmax) / 2.0) / ((Zmax - Zmin) / 2.0);

  // Scale to Earth magnetic field (~48 µT in Lahore)
  float earthField = 48.0; // µT
  float x_uT = x_norm * earthField;
  float y_uT = y_norm * earthField;
  float z_uT = z_norm * earthField;

  // Compute heading in degrees (using calibrated X,Y)
  float heading = atan2(y_norm, x_norm) * 180.0 / PI;
  if (heading < 0) heading += 360.0;

  // Convert heading to cardinal direction
  String direction;
  if (heading >= 337.5 || heading < 22.5)  direction = "N";
  else if (heading >= 22.5 && heading < 67.5)  direction = "NE";
  else if (heading >= 67.5 && heading < 112.5) direction = "E";
  else if (heading >= 112.5 && heading < 157.5) direction = "SE";
  else if (heading >= 157.5 && heading < 202.5) direction = "S";
  else if (heading >= 202.5 && heading < 247.5) direction = "SW";
  else if (heading >= 247.5 && heading < 292.5) direction = "W";
  else if (heading >= 292.5 && heading < 337.5) direction = "NW";

  // Print results
  Serial.print("X: "); Serial.print(x_uT, 2); Serial.print(" µT, ");
  Serial.print("Y: "); Serial.print(y_uT, 2); Serial.print(" µT, ");
  Serial.print("Z: "); Serial.print(z_uT, 2); Serial.print(" µT  |  ");
  Serial.print("Heading: "); Serial.print(heading, 1);
  Serial.print("°  Direction: "); Serial.println(direction);

  delay(500);
}
