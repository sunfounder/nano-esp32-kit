/*
  camera_setup.h - camera and card support for the camera chapter

  TARGET: Arduino core 2.0.18 (arduino:esp32) plus the esp_new_jpeg library,
  installed from the Library Manager. See "Nano ESP32 扩展板 例程源码 RA18",
  the final vendor example, which this file follows.

  Two camera modules ship with this kit and they behave differently:

    OV3660   outputs JPEG   -> preview is decoded, a photo is written unchanged
    GC2145   outputs YUV422 -> preview is converted to RGB565, a photo is encoded
                               to JPEG with esp_jpeg_enc

  cameraBegin() works out which one is fitted and remembers it. Three calls are
  enough for a lesson:

    cameraBegin()                 -> true when a camera answered
    cameraGrab(&frame)            -> borrow a frame; always pair with fb_return
    cameraShow(frame)             -> paint it on the panel, filling 320 x 240
    cameraSaveJpeg(frame, path)   -> write a real JPEG file, whatever the sensor

  The card is mounted separately with cardBegin(), and it must be mounted BEFORE
  the camera starts on this board.

  This file is copied into each chapter 5 sketch folder instead of being installed
  as a library, so a lesson folder always compiles on its own. When you change it,
  run tools\sync_camera_header.ps1.
*/

#pragma once

#include "esp_camera.h"
#include "esp_jpeg_dec.h"
#include "esp_jpeg_enc.h"
#include "esp_vfs_fat.h"
#include "driver/sdmmc_host.h"
#include "driver/gpio.h"
#include "sdmmc_cmd.h"

// Camera pins, hardware GPIO numbers (see hardware/README.md for silkscreen names).
#define CAM_PIN_PWDN   -1
#define CAM_PIN_RESET  -1
#define CAM_PIN_XCLK   10
#define CAM_PIN_SIOD    5
#define CAM_PIN_SIOC    6
#define CAM_PIN_D7      9
#define CAM_PIN_D6     17
#define CAM_PIN_D5     18
#define CAM_PIN_D4     38
#define CAM_PIN_D3     14
#define CAM_PIN_D2     12
#define CAM_PIN_D1     13
#define CAM_PIN_D0     47
#define CAM_PIN_VSYNC   7
#define CAM_PIN_HREF    8
#define CAM_PIN_PCLK   21

// The card is SDMMC in 1-bit mode: CLK = A3, CMD = A4, D0 = A2.
#define SD_PIN_CLK  GPIO_NUM_4
#define SD_PIN_CMD  GPIO_NUM_11
#define SD_PIN_D0   GPIO_NUM_3

#define CAM_JPEG_QUALITY 12          // 0 best .. 63 worst, for the OV3660
#define CAM_ENC_QUALITY  60          // esp_jpeg_enc scale, for the GC2145
#define CAM_XCLK_HZ      20000000

// The preview is always drawn at this size, whatever the sensor gives.
#define CAM_VIEW_W 320
#define CAM_VIEW_H 240

// ------------------------------------------------------------------ the card
static bool cardReady = false;
static sdmmc_card_t *card = nullptr;

inline bool cardBegin() {
  const uint32_t rates[] = { 400, 4000 };          // kHz, slow first
  for (uint8_t round = 0; round < 3; round++) {
    for (uint8_t i = 0; i < 2; i++) {
      sdmmc_host_t host = SDMMC_HOST_DEFAULT();
      host.max_freq_khz = rates[i];
      host.flags = SDMMC_HOST_FLAG_1BIT;

      sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
      slot.clk = SD_PIN_CLK;
      slot.cmd = SD_PIN_CMD;
      slot.d0  = SD_PIN_D0;
      slot.width = 1;
      slot.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;

      esp_vfs_fat_sdmmc_mount_config_t mc = {};
      mc.format_if_mount_failed = false;
      mc.max_files = 4;
      mc.allocation_unit_size = 16 * 1024;

      esp_err_t err = esp_vfs_fat_sdmmc_mount("/sdcard", &host, &slot, &mc, &card);
      if (err == ESP_OK) {
        Serial.printf("card mounted at %u kHz\n", (unsigned)rates[i]);
        cardReady = true;
        return true;
      }
      Serial.printf("  card, round %u at %u kHz: %s\n", (unsigned)round + 1,
                    (unsigned)rates[i], esp_err_to_name(err));
      sdmmc_host_deinit();
      delay(100);
    }
    delay(400);
  }
  Serial.println("card not mounted - FAT32? seated? expansion board switched on?");
  cardReady = false;
  return false;
}

// ---------------------------------------------------------------- the camera
static bool cameraIsJpeg = false;    // true = OV3660, false = GC2145 (YUV422)
static uint16_t *camRgb = nullptr;   // 320 x 240 RGB565 workspace

inline camera_config_t cameraConfig() {
  camera_config_t c = {};
  c.ledc_channel = LEDC_CHANNEL_0;
  c.ledc_timer   = LEDC_TIMER_0;

  c.pin_d0 = CAM_PIN_D0; c.pin_d1 = CAM_PIN_D1; c.pin_d2 = CAM_PIN_D2;
  c.pin_d3 = CAM_PIN_D3; c.pin_d4 = CAM_PIN_D4; c.pin_d5 = CAM_PIN_D5;
  c.pin_d6 = CAM_PIN_D6; c.pin_d7 = CAM_PIN_D7;
  c.pin_xclk = CAM_PIN_XCLK; c.pin_pclk = CAM_PIN_PCLK;
  c.pin_vsync = CAM_PIN_VSYNC; c.pin_href = CAM_PIN_HREF;
  c.pin_sccb_sda = CAM_PIN_SIOD; c.pin_sccb_scl = CAM_PIN_SIOC;
  c.pin_pwdn = CAM_PIN_PWDN; c.pin_reset = CAM_PIN_RESET;

  c.xclk_freq_hz = CAM_XCLK_HZ;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size   = FRAMESIZE_QVGA;
  c.jpeg_quality = CAM_JPEG_QUALITY;
  c.fb_count     = 2;
  c.grab_mode    = CAMERA_GRAB_LATEST;
  c.fb_location  = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  return c;
}

// JPEG first: an OV3660 answers. If it is refused, ask for YUV422 at VGA, which
// is what a GC2145 accepts.
inline bool cameraBegin() {
  camera_config_t cfg = cameraConfig();
  esp_err_t err = esp_camera_init(&cfg);
  cameraIsJpeg = (err == ESP_OK);

  if (err != ESP_OK) {
    Serial.printf("JPEG refused (%s), trying YUV422\n", esp_err_to_name(err));
    esp_camera_deinit();
    delay(100);
    camera_config_t c2 = cameraConfig();
    c2.frame_size   = FRAMESIZE_VGA;
    c2.pixel_format = PIXFORMAT_YUV422;
    c2.fb_count     = 2;
    err = esp_camera_init(&c2);
  }
  if (err != ESP_OK) {
    Serial.printf("camera init failed: %s\n", esp_err_to_name(err));
    return false;
  }

  sensor_t *s = esp_camera_sensor_get();
  if (s) {
    Serial.printf("sensor id  : 0x%04x\n", s->id.PID);
    s->set_contrast(s, 1);
    s->set_saturation(s, 1);
  }
  Serial.printf("camera mode: %s\n", cameraIsJpeg ? "JPEG (OV3660)" : "YUV422 (GC2145)");

  camRgb = (uint16_t *)ps_malloc(CAM_VIEW_W * CAM_VIEW_H * 2);
  if (camRgb == nullptr) {
    camRgb = (uint16_t *)malloc(CAM_VIEW_W * CAM_VIEW_H * 2);
  }
  if (camRgb == nullptr) {
    Serial.println("no memory for the preview buffer");
    return false;
  }
  return true;
}

inline bool cameraGivesJpeg() { return cameraIsJpeg; }

inline bool cameraGrab(camera_fb_t **out) {
  *out = esp_camera_fb_get();
  if (*out == nullptr) {
    Serial.println("the camera did not return a frame");
    return false;
  }
  return true;
}

// YUV422 -> RGB565, scaled to CAM_VIEW_W x CAM_VIEW_H and flipped vertically,
// because the camera sits upside down on this board. This is the conversion the
// vendor example uses for the GC2145.
inline void cameraYuvToRgb(const camera_fb_t *fb) {
  const int sw = fb->width, sh = fb->height;
  const uint8_t *src = fb->buf;
  for (int y = 0; y < CAM_VIEW_H; y++) {
    int sy = (int)((long)y * sh / CAM_VIEW_H);
    const uint8_t *row = src + (size_t)sy * sw * 2;
    uint16_t *dst = camRgb + (size_t)(CAM_VIEW_H - 1 - y) * CAM_VIEW_W;
    for (int x = 0; x < CAM_VIEW_W; x++) {
      int sx = (int)((long)x * sw / CAM_VIEW_W);
      const uint8_t *p4 = row + (sx / 2) * 4;
      int Y = (sx & 1) ? p4[2] : p4[0];
      int U = p4[1] - 128, V = p4[3] - 128;
      int r = Y + ((1436 * V) >> 10);
      int g = Y - ((352 * U + 731 * V) >> 10);
      int b = Y + ((1814 * U) >> 10);
      if (r < 0) r = 0; if (r > 255) r = 255;
      if (g < 0) g = 0; if (g > 255) g = 255;
      if (b < 0) b = 0; if (b > 255) b = 255;
      dst[x] = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
    }
  }
}

// Decode a JPEG frame into the preview buffer and flip it. Returns the size that
// was actually filled, through w and h.
inline bool cameraJpegToRgb(const camera_fb_t *fb, int *w, int *h) {
  jpeg_dec_config_t dc = DEFAULT_JPEG_DEC_CONFIG();
  dc.output_type = JPEG_PIXEL_FORMAT_RGB565_LE;
  jpeg_dec_handle_t dec = NULL;
  if (jpeg_dec_open(&dc, &dec) != JPEG_ERR_OK) return false;

  jpeg_dec_io_t io = {};
  jpeg_dec_header_info_t info = {};
  io.inbuf = (uint8_t *)fb->buf;
  io.inbuf_len = fb->len;
  bool ok = false;
  if (jpeg_dec_parse_header(dec, &io, &info) == JPEG_ERR_OK) {
    io.outbuf = (uint8_t *)camRgb;
    if (jpeg_dec_process(dec, &io) == JPEG_ERR_OK) {
      for (int y = 0; y < info.height / 2; y++) {
        uint16_t *a = camRgb + (size_t)y * info.width;
        uint16_t *b = camRgb + (size_t)(info.height - 1 - y) * info.width;
        for (int x = 0; x < info.width; x++) { uint16_t t = a[x]; a[x] = b[x]; b[x] = t; }
      }
      *w = info.width;
      *h = info.height;
      ok = true;
    }
  }
  jpeg_dec_close(dec);
  return ok;
}

// Paint the frame on the panel. The caller supplies the draw function so this
// header does not depend on the display library.
template <typename Draw>
inline bool cameraShow(const camera_fb_t *fb, Draw draw) {
  if (camRgb == nullptr) return false;
  if (fb->format == PIXFORMAT_JPEG) {
    int w = 0, h = 0;
    if (!cameraJpegToRgb(fb, &w, &h)) return false;
    return draw(camRgb, w, h);
  }
  cameraYuvToRgb(fb);
  return draw(camRgb, CAM_VIEW_W, CAM_VIEW_H);
}

// Write the frame as a JPEG file. A JPEG frame is copied unchanged; a YUV422 frame
// is converted to RGB565 and encoded with esp_jpeg_enc, which is why the esp_new_jpeg
// library has to be installed.
inline bool cameraSaveJpeg(const camera_fb_t *fb, const char *path) {
  uint8_t *output = nullptr;
  size_t outLen = 0;
  bool borrowed = false;

  if (fb->format == PIXFORMAT_JPEG) {
    output = (uint8_t *)fb->buf;
    outLen = fb->len;
    borrowed = true;
  } else {
    if (camRgb == nullptr) return false;
    // Convert to RGB565 big endian straight into a working buffer, then encode.
    static uint8_t *encIn = nullptr;
    static uint8_t *encOut = nullptr;
    const size_t inBytes = (size_t)CAM_VIEW_W * CAM_VIEW_H * 2;
    if (encIn == nullptr) encIn = (uint8_t *)malloc(inBytes);
    if (encOut == nullptr) encOut = (uint8_t *)malloc(200 * 1024);
    if (encIn == nullptr || encOut == nullptr) return false;

    cameraYuvToRgb(fb);
    // The converter above wrote little endian; the encoder wants big endian.
    for (size_t i = 0; i < (size_t)CAM_VIEW_W * CAM_VIEW_H; i++) {
      encIn[i * 2]     = (uint8_t)(camRgb[i] >> 8);
      encIn[i * 2 + 1] = (uint8_t)(camRgb[i] & 0xFF);
    }

    jpeg_enc_config_t ec = DEFAULT_JPEG_ENC_CONFIG();
    ec.width = CAM_VIEW_W;
    ec.height = CAM_VIEW_H;
    ec.src_type = JPEG_PIXEL_FORMAT_RGB565_BE;
    ec.subsampling = JPEG_SUBSAMPLE_420;
    ec.quality = CAM_ENC_QUALITY;

    jpeg_enc_handle_t eh = NULL;
    int outSize = 0;
    if (jpeg_enc_open(&ec, &eh) != JPEG_ERR_OK) {
      Serial.println("the JPEG encoder could not start");
      return false;
    }
    jpeg_error_t je = jpeg_enc_process(eh, encIn, inBytes, encOut, 200 * 1024, &outSize);
    jpeg_enc_close(eh);
    if (je != JPEG_ERR_OK || outSize <= 0) {
      Serial.println("the frame could not be encoded");
      return false;
    }
    output = encOut;
    outLen = (size_t)outSize;
  }

  FILE *file = fopen(path, "wb");
  if (file == nullptr) {
    Serial.printf("could not create %s\n", path);
    return false;
  }
  size_t written = fwrite(output, 1, outLen, file);
  fclose(file);

  if (written != outLen) {
    remove(path);
    Serial.printf("%s: short write (%u of %u), file removed\n",
                  path, (unsigned)written, (unsigned)outLen);
    return false;
  }
  Serial.printf("%s  %u bytes\n", path, (unsigned)written);
  return true;
}
