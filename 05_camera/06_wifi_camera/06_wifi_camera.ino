/*
  Wi-Fi Camera
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  Components
    - Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
    - a 2.4 GHz Wi-Fi network (the board cannot see 5 GHz networks)

  What this lesson teaches
    - a live stream is not a video file: it is one JPEG after another, separated by
      a boundary string, sent while the browser keeps the connection open
    - the response never ends, so server.send() is not enough - the sketch writes
      to the socket itself
    - every frame has to be given back before the next one, or memory runs out

  Before you upload : put your own network into the two constants below.

  Library : esp32-camera
  Serial  : 115200 baud
*/

#include "camera_setup.h"
#include <WiFi.h>
#include <WebServer.h>

const char *WIFI_SSID     = "your-network";
const char *WIFI_PASSWORD = "your-password";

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
    camera_fb_t *frame = nullptr;
    if (!cameraGrab(&frame)) {
      break;
    }
    client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                  frame->len);
    client.write(frame->buf, frame->len);
    client.print("\r\n");
    esp_camera_fb_return(frame);      // give it back before the next one
  }
  Serial.println("viewer left");
}

void setup() {
  Serial.begin(115200);
  delay(3000);           // let the USB serial re-enumerate: setup() prints at once
  Serial.println("Wi-Fi Camera");

  if (!cameraBegin()) {
    Serial.println("no camera - nothing to stream");
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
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
