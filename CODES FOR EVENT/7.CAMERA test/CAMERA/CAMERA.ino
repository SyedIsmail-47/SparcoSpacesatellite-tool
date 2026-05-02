#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"
#include "time.h"

// CAMERA CONFIG FOR AI Thinker Module
void startCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_sscb_sda = 26;
  config.pin_sscb_scl = 27;
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  if(psramFound()) {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed!");
    while (1);
  }
}

// Get timestamp string like 20250801_121255
String getTimestamp() {
  time_t now = millis() / 1000;
  struct tm t;
  gmtime_r(&now, &t);
  char buf[20];
  strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", &t);
  return String(buf);
}

// CAPTURE PHOTO
void capturePhoto() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Photo capture failed");
    return;
  }

  String timestamp = getTimestamp();
  String path = "/photo_" + timestamp + ".jpg";
  File file = SD_MMC.open(path.c_str(), FILE_WRITE);
  if (!file) {
    Serial.println("Failed to save photo");
  } else {
    file.write(fb->buf, fb->len);
    Serial.println("Saved: " + path);
  }
  file.close();
  esp_camera_fb_return(fb);
}

// CAPTURE VIDEO AS MULTIPLE JPEG FRAMES
void captureVideo(int duration_ms, int fps) {
  int frameDelay = 1000 / fps;
  int frameCount = duration_ms / frameDelay;
  String timestamp = getTimestamp();
  String dirPath = "/video_" + timestamp;
  SD_MMC.mkdir(dirPath.c_str());

  for (int i = 0; i < frameCount; i++) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Video frame failed");
      continue;
    }

    char frameFile[40];
    sprintf(frameFile, "%s/frame_%03d.jpg", dirPath.c_str(), i);
    File file = SD_MMC.open(frameFile, FILE_WRITE);
    if (file) {
      file.write(fb->buf, fb->len);
      Serial.println("Saved: " + String(frameFile));
      file.close();
    } else {
      Serial.println("Failed to write frame");
    }

    esp_camera_fb_return(fb);
    delay(frameDelay);
  }
}

// SETUP
void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Initializing camera...");
  startCamera();
  Serial.println("Initializing SD card...");

  if (!SD_MMC.begin()) {
    Serial.println("SD Card Mount Failed");
    while (1);
  }

  if (SD_MMC.cardType() == CARD_NONE) {
    Serial.println("No SD card detected");
    while (1);
  }

  Serial.println("SD Card initialized");
}

// MAIN LOOP
void loop() {
  Serial.println("Taking photo...");
  capturePhoto();
  delay(1000);

  Serial.println("Recording video...");
  captureVideo(10000, 5);  // 10 sec, 5 FPS
  delay(2000);
}
