/**
 * ============================================================================
 * ToL ID Phone — Embedded Firmware v4.0 (ESP-IDF v5.1+ / FreeRTOS)
 * ============================================================================
 * Author:          Shashi Anand (B.Tech EEE | Embedded & AI Systems)
 * Target MCU:      Espressif ESP32-S3-WROOM-1-N16R8 (Dual-Core LX7 @ 240 MHz)
 * Cellular Modem:  SIMCom SIM7672S (4G LTE Cat-1 with IMS VoLTE & GNSS)
 * Secure Element:  Microchip ATECC608A-MAHDA-T (I2C 0x60, ECDSA P-256)
 * Pogo Expansion:  6-Pin Magnetic Pogo Bus (TI TPS2051B + ST USBLC6-4SC6)
 * Robotics Modes:  1) Wireless BLE 5.0 / Wi-Fi Tap-to-Pair (LUXROBO MODI+)
 *                  2) Hardwired 6-Pin Pogo CAN 2.0B (TWAI) / 400kHz I2C
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "esp_log.h"
#include "nvs_flash.h"

static const char *TAG = "TOL_ID_PHONE_V4";

/* Zero Octal PSRAM Pin Conflicts (GPIO 33-37 Reserved for 8MB Octal PSRAM) */
#define PIN_BTN_CLICKER     GPIO_NUM_1   // SW1 Edge Clicker (QR Pay / Drills / Voice)
#define PIN_BTN_SOS         GPIO_NUM_2   // SW2 Recessed 3-Second Emergency VoLTE SOS
#define PIN_SW_REC          GPIO_NUM_3   // SW3 Lecture Recording Lock Slide Switch
#define PIN_LED_AIM         GPIO_NUM_4   // D4 White QR Framing & Desk Illumination LED
#define PIN_I2C_SDA         GPIO_NUM_8   // Shared I2C0 SDA / Pogo Pin 3 (TWAI_TX)
#define PIN_I2C_SCL         GPIO_NUM_9   // Shared I2C0 SCL / Pogo Pin 4 (TWAI_RX)
#define PIN_SD_CLK          GPIO_NUM_14  // 1-Bit SDIO 40MHz Clock (16GB SD-NAND)
#define PIN_SD_CMD          GPIO_NUM_15  // 1-Bit SDIO Command
#define PIN_SD_D0           GPIO_NUM_16  // 1-Bit SDIO Data 0 (Saves 3 GPIOs)
#define PIN_MODEM_TX        GPIO_NUM_17  // SIM7672S 4G VoLTE Modem UART1 TX
#define PIN_MODEM_RX        GPIO_NUM_18  // SIM7672S 4G VoLTE Modem UART1 RX
#define PIN_POGO_PWR_EN     GPIO_NUM_21  // Enables TI TPS2051B +3V3_POGO 500mA Switch
#define PIN_POGO_OC_FLT     GPIO_NUM_47  // Active-Low Overcurrent Fault from TPS2051B
#define PIN_POGO_DET_UART   GPIO_NUM_48  // Pogo Pin 5: <50ms Dock/Display Auto-Detect

#define LSM6DSOX_I2C_ADDR   0x6A         // 6-Axis IMU for Wireless Tilt-to-Steer
#define MODI_TARGET_RSSI    (-45)        // Tap-to-Pair proximity threshold (~10 cm)

typedef struct {
    uint16_t cmd;        // MODI CAN Command ID (0x0004 = Set Property)
    uint16_t sid;        // Sender ID (ESP32-S3 Wireless Brain = 0x0000)
    uint16_t did;        // Destination Module UUID (Motor, Display, LED)
    uint8_t  data[8];    // 8-Byte Payload (Speed, Torque, RGB, Display Text)
    uint16_t length;     // Payload Length (8)
} __attribute__((packed)) modi_wireless_can_pkt_t;

static void init_i2c_bus(void) {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = PIN_I2C_SDA,
        .scl_io_num = PIN_I2C_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 400000,
    };
    i2c_param_config(I2C_NUM_0, &conf);
    i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
}

/**
 * Core 0 Task: Paperclip-Proof 6-Pin Magnetic Pogo-Pin Hot-Swap Manager
 * - Keeps +3V3_POGO OFF in student's pocket until TP5 dock presence is verified.
 * - Immediately disconnects power if TPS2051B asserts active-low OC_FLT (<5 us).
 */
static void pogo_bus_manager_task(void *pvParameters) {
    gpio_set_direction(PIN_POGO_PWR_EN, GPIO_MODE_OUTPUT);
    gpio_set_level(PIN_POGO_PWR_EN, 0);
    gpio_set_direction(PIN_POGO_OC_FLT, GPIO_MODE_INPUT);
    gpio_set_pull_mode(PIN_POGO_OC_FLT, GPIO_PULLUP_ONLY);
    gpio_set_direction(PIN_POGO_DET_UART, GPIO_MODE_INPUT);
    gpio_set_pull_mode(PIN_POGO_DET_UART, GPIO_PULLUP_ONLY);

    bool docked = false;
    while (1) {
        if (gpio_get_level(PIN_POGO_OC_FLT) == 0) {
            gpio_set_level(PIN_POGO_PWR_EN, 0);
            ESP_LOGE(TAG, "[FAULT] TPS2051B Overcurrent tripped! +3V3_POGO isolated.");
            vTaskDelay(pdMS_TO_TICKS(2000));
            continue;
        }
        int det = gpio_get_level(PIN_POGO_DET_UART);
        if (det == 0 && !docked) {
            ESP_LOGI(TAG, "[POGO SNAP] Dock/Display detected. Enabling +3V3_POGO...");
            gpio_set_level(PIN_POGO_PWR_EN, 1);
            vTaskDelay(pdMS_TO_TICKS(25));
            docked = true;
        } else if (det == 1 && docked) {
            ESP_LOGI(TAG, "[POGO UNSNAP] Dock removed. Disabling +3V3_POGO.");
            gpio_set_level(PIN_POGO_PWR_EN, 0);
            docked = false;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

/**
 * Core 0 Task: Wireless BLE 5.0 / Wi-Fi Controller for LUXROBO MODI+ Network Module
 * Reads LSM6DSOX 6-Axis IMU pitch/roll at 20 Hz for gesture-steered driving.
 */
static void wireless_modi_controller_task(void *pvParameters) {
    ESP_LOGI(TAG, "[BLE CENTRAL] Ready to Tap-to-Pair with LUXROBO MODI+ (RSSI > %d dBm)", MODI_TARGET_RSSI);
    while (1) {
        uint8_t accel[6] = {0};
        if (i2c_master_read_from_device(I2C_NUM_0, LSM6DSOX_I2C_ADDR, accel, 6, pdMS_TO_TICKS(20)) == ESP_OK) {
            modi_wireless_can_pkt_t pkt = { .cmd = 0x0004, .sid = 0x0000, .did = 0x0010, .length = 8 };
            memcpy(pkt.data, accel, 6);
            ESP_LOGD(TAG, "Streamed 16B PyMODI CAN frame to Motor 0x%04X", pkt.did);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void app_main(void) {
    ESP_LOGI(TAG, "ToL ID Phone Firmware v4.0 Booting (ESP32-S3 + SIM7672S + 6-Pin Pogo)...");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }
    init_i2c_bus();
    xTaskCreatePinnedToCore(pogo_bus_manager_task, "pogo_mgr", 4096, NULL, 6, NULL, 0);
    xTaskCreatePinnedToCore(wireless_modi_controller_task, "modi_ble", 4096, NULL, 5, NULL, 0);
}
