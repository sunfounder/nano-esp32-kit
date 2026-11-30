/*
  card_setup.h - the TF card, mounted the one way that works on this board
  SunFounder AI & IoT Learning Kit for Arduino Nano ESP32

  The card on the expansion board is wired as SDMMC in 1-bit mode, not as SPI. The pins are
  fixed by the board, so they are written here once:

      CLK = 4 (A3)    CMD = 11 (A4)    D0 = 3 (A2)

  Two things matter and both are learned the hard way:
    - the mount retries at 400 kHz and then 4000 kHz, because a cheap card refuses the fast
      clock on the first attempt;
    - the expansion board switch powers the card. With it off the camera still answers and
      every mount returns ESP_ERR_TIMEOUT.

  Once cardBegin() has returned true, read and write with ordinary C: fopen("/sdcard/x.csv",
  "w"), fprintf, fclose. The mount point is /sdcard, so every path starts there.
*/
#pragma once

#include <SD_MMC.h>
#include <driver/sdmmc_host.h>
#include <esp_vfs_fat.h>
#include <sdmmc_cmd.h>

static const gpio_num_t SD_PIN_CLK = GPIO_NUM_4;    // A3
static const gpio_num_t SD_PIN_CMD = GPIO_NUM_11;   // A4
static const gpio_num_t SD_PIN_D0  = GPIO_NUM_3;    // A2

static bool cardReady = false;
static sdmmc_card_t *ssCard = nullptr;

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

      esp_err_t err = esp_vfs_fat_sdmmc_mount("/sdcard", &host, &slot, &mc, &ssCard);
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
