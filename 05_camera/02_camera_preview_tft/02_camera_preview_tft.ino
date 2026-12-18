/*
  Camera Preview on TFT
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  You will see yourself on the little screen, moving, a fraction of a second behind.

  Upload tip: switch the expansion board OFF before uploading and ON again afterwards,
  otherwise the transfer dies with LIBUSB_ERROR_PIPE.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>

SNE_Ext ext;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("Camera Preview on TFT");

  ext.display.begin(1);                 // landscape 320 x 240

  if (!ext.camera.begin()) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
    ext.display.print("no camera");
    while (true) delay(1000);
  }
  Serial.printf("camera format %d, frame size %d\n",
                (int)ext.camera.format(), (int)ext.camera.frameSize());
}

void loop() {
  camera_fb_t *frame = ext.camera.capture();
  if (!frame) {
    delay(50);
    return;
  }

  ext.display.drawFrame(frame, 0, 0);   // convert or decode, scaled to the panel
  unsigned len = (unsigned)frame->len;
  int fw = frame->width, fh = frame->height;
  ext.camera.release(frame);

  static unsigned long frames = 0, last = 0;
  frames++;
  if (millis() - last > 1000) {
    Serial.printf("%lu fps, frame %u bytes, %dx%d\n", frames, len, fw, fh);
    frames = 0;
    last = millis();
  }
}
