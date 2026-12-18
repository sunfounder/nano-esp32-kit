/*
  Wi-Fi Camera
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
    - a 2.4 GHz Wi-Fi network (the board cannot see 5 GHz networks)

  What this lesson teaches
    - a live stream is not a video file: it is one JPEG after another, separated by
      a boundary string, sent while the browser keeps the connection open
    - the response never ends, so server.send() is not enough - the sketch writes
      to the socket itself
    - every JPEG buffer has to be freed before the next one, or memory runs out

  Before you upload : put your own network into the two lines below.
  Library : SunFounder Nano ESP32 Extension (Library Manager - it brings
            Adafruit GFX Library, Adafruit ST7735/ST7789 and esp_new_jpeg
            with it)
  Board   : Arduino Nano ESP32 (package arduino:esp32 2.0.18)
  Serial  : 115200 baud
*/

#include <SunFounder_NanoESP32_Extension.h>
#include <WiFi.h>
#include <WebServer.h>

SNE_Ext ext;

#define WIFI_SSID "your-network"
#define WIFI_PASS "your-password"

WebServer server(80);

const char PAGE[] = R"HTML(
<!DOCTYPE html><html><head><meta charset="utf-8"><title>Nano ESP32 camera</title>
<style>body{font-family:sans-serif;margin:1em;background:#111;color:#eee}
img{width:100%;max-width:640px;border:1px solid #444}</style></head>
<body><h1>Live from the Nano ESP32</h1>
<img src="/stream" alt="stream">
<p>Close the tab to stop; the board keeps serving.</p></body></html>
)HTML";

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

// The browser keeps this request open and shows each JPEG as it arrives.
void handleStream() {
  WiFiClient client = server.client();
  client.print("HTTP/1.1 200 OK\r\n");
  client.print("Content-Type: multipart/x-mixed-replace; boundary=frame\r\n");
  client.print("Cache-Control: no-cache\r\n\r\n");

  while (client.connected()) {
    size_t len = 0;
    uint8_t *jpg = ext.camera.captureJpeg(&len, 60);
    if (!jpg) {
      delay(20);
      continue;
    }
    client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                  (unsigned)len);
    client.write(jpg, len);
    client.print("\r\n");
    free(jpg);                        // the buffer is malloc'd: free it before the next frame
  }
  Serial.println("viewer left");
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Wi-Fi Camera");

  if (!ext.camera.begin(PIXFORMAT_YUV422, FRAMESIZE_QVGA, 2)) {
    Serial.printf("camera init failed: %d\n", ext.camera.lastError());
    Serial.println("no camera - nothing to stream");
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("connecting to Wi-Fi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(300);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no Wi-Fi - check the name, the password, the 2.4 GHz band");
    return;
  }

  Serial.printf("connected, open http://%s in a browser\n",
                WiFi.localIP().toString().c_str());

  server.on("/", handleRoot);
  server.on("/stream", handleStream);
  server.begin();
  Serial.println("server started");
}

void loop() {
  server.handleClient();     // must run often, or the viewer waits forever
  delay(2);
}
