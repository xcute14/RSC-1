/*
 ============================================================================
  โปรเจกต์: POC LINK BOX VERSION 2 (ESP32-S3 Standalone Radio Gateway)
  เป้าหมายวิทยุ: ICOM IC-2300 (Optical S-Meter & 7-Segment OCR Console)
  บอร์ดประมวลผล: ESP32-S3-DevKitC-1 N16R8 (Dual-Core 240MHz, 16MB Flash, 8MB PSRAM)
 ============================================================================
  
  การตั้งค่าในโปรแกรม Arduino IDE:
  - Board: "ESP32S3 Dev Module"
  - USB Mode: "Hardware CDC and JTAG"  <--- **สำคัญมากสำหรับกล้อง USB OTG (ห้ามเลือก TinyUSB)**
  - USB CDC On Boot: "Disabled"        <--- **สำคัญมากสำหรับกล้อง USB OTG**
  - Flash Size: "16MB (128Mb)"
  - Partition Scheme: "16M Flash (3MB APP/9.9MB FATFS)" หรือ Default 4MB
  - PSRAM: "OPI PSRAM"
  - Upload Speed: "921600"
  
  ไลบรารีที่ต้องติดตั้งผ่าน Arduino Library Manager:
  1. ArduinoJson (โดย Benoit Blanchon) - แนะนำเวอร์ชัน 7.x
  2. ESPAsyncWebServer (https://github.com/me-no-dev/ESPAsyncWebServer)
  3. AsyncTCP (https://github.com/me-no-dev/AsyncTCP)
  4. ESP32_USB_STREAM (USB_STREAM.h สำหรับกล้อง UVC USB OTG)
 ============================================================================
*/

#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <driver/i2s.h>
#include <driver/adc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/ringbuf.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include <map>
#include <vector>
#include <Update.h>
#include <Preferences.h>
#include <DNSServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "USB_STREAM.h"
#include "esp_jpeg_dec.h"
#include "esp_jpeg_enc.h"

// ฟังก์ชันปลดปล่อย USB PHY หากเฟิร์มแวร์เดิมจับจองไว้ เพื่อให้ USB OTG Host ทำงานได้ 100%
extern "C" esp_err_t __attribute__((weak)) deinit_usb_hal(void);

// ฝังหน้าเว็บ ICOM IC-2300 UI และ หน้าตั้งค่ากล่องลิ้ง AP ลง Flash (PROGMEM)
#include "index_html.h"
#include "setup_html.h"
#include <set>

// ============================================================================
// 1. PINOUT CONFIGURATION (ESP32-S3-DevKitC-1 N16R8)
// ============================================================================
#define AUDIO_SAMPLE_RATE     16000
#define AUDIO_DMA_BUF_COUNT   8
#define AUDIO_DMA_BUF_LEN     256

#if CONFIG_IDF_TARGET_ESP32S3
  #define PIN_I2S_BCLK        4    // I2S Bit Clock (BCK) ไปยัง PCM5102A
  #define PIN_I2S_DOUT        5    // I2S Data Out (DIN) ไปยัง PCM5102A
  #define PIN_I2S_WS          6    // I2S Word Select (LCK) ไปยัง PCM5102A
  #define PIN_PTT_OUT         2    // ขาสั่งกดคีย์วิทยุผ่าน Optocoupler PC817 (HIGH = ส่ง)
#endif

// กำหนดขาสำหรับโมดูล PCM1808 (24-bit 96kHz I2S ADC รับเสียงวิทยุผ่าน I2S_NUM_1)
#define PIN_PCM1808_SCK       8    // System Master Clock (MCLK 4.096 MHz จาก ESP32-S3)
#define PIN_PCM1808_BCK       9    // Audio Bit Clock (BCK 1.024 MHz จาก ESP32-S3)
#define PIN_PCM1808_WS        17   // Left/Right Word Select (LRCK 16 kHz จาก ESP32-S3)
#define PIN_PCM1808_DIN       18   // Serial Audio Data In (รับ DOUT จาก PCM1808 เข้า ESP32-S3)

#define PIN_TUNE_UP           41   // ขาสั่งกดปุ่ม UP ไมค์วิทยุ (เลื่อนช่อง Memory ขึ้นผ่าน PC817)
#define PIN_TUNE_DN           42   // ขาสั่งกดปุ่ม DOWN ไมค์วิทยุ (เลื่อนช่อง Memory ลงผ่าน PC817)
#define PIN_READY_LED         40   // ไฟ LED แสดงสถานะระบบ ESP32 บูตพร้อมใช้งาน (Active HIGH ผ่าน R 470Ω - 1kΩ)
#define PIN_CAM_POWER_EN      14   // ขาควบคุมการจ่ายไฟกล้อง (MOSFET / Power Enable: HIGH=เปิดกล้อง, LOW=ตัดไฟกล้อง)
#define PIN_USB_DN            19   // Native USB OTG D- (ต่อกล้อง USB Type-C UVC)
#define PIN_USB_DP            20   // Native USB OTG D+ (ต่อกล้อง USB Type-C UVC)
#define PIN_RGB_LED           48   // ไฟสถานะบนบอร์ด ESP32-S3
#define PIN_WIFI_BTN          38   // ปุ่มสวิทช์กดตั้งค่า Wi-Fi (Active LOW / ช็อตลง GND ค้าง 10 วินาที)
#define PIN_WIFI_LED          39   // ไฟ LED แสดงสถานะโหมดตั้งค่า Wi-Fi AP (Active HIGH ผ่าน R 470Ω - 1kΩ)

// ============================================================================
// 1.5 ตัวแปรและ PSRAM Buffer สำหรับกล้อง USB UVC
// ============================================================================
#define MAX_FRAME_BUFFER_SIZE (200 * 1024) // 200 KB ต่อเฟรมใน PSRAM

static USB_STREAM *usb = nullptr;
static uint8_t *_uvcFrameBuffer = nullptr;
static uint8_t *latestFrameBuffer = nullptr;
static uint8_t *serveFrameBufferA = nullptr;
static uint8_t *serveFrameBufferB = nullptr;
static volatile uint8_t serveBufSelect = 0;
static uint8_t *_xferBufferA = nullptr;
static uint8_t *_xferBufferB = nullptr;
static uint8_t *rawUvcFrameBuffer = nullptr;
static uint8_t *workInJpegBuffer = nullptr;
static uint8_t *rotRgbBuffer = nullptr;
static uint8_t *rotJpegBuffer = nullptr;

static volatile size_t latestFrameSize = 0;
static volatile size_t serveFrameSize = 0;
static volatile size_t rawUvcFrameSize = 0;
static volatile uint32_t rawUvcWidth = 480;
static volatile uint32_t rawUvcHeight = 320;
static volatile uint32_t rawUvcFrameSeq = 0;
static volatile uint32_t currentCamWidth = 0;
static volatile uint32_t currentCamHeight = 0;
static volatile uint32_t camFrameCount = 0;
static volatile bool usbRunning = false;
static volatile bool usbDeviceAttached = false;
static volatile bool uvcCamSuspended = false;
static volatile bool cameraPoweredOn = false;
static volatile unsigned long camSwitchBlankUntilMs = 0;
const unsigned long CAM_SWITCH_NOISE_BLANK_MS = 650;
inline void blankVoxForMs(unsigned long ms) {
  unsigned long target = millis() + ms;
  if (camSwitchBlankUntilMs == 0 || (long)(target - camSwitchBlankUntilMs) > 0) {
    camSwitchBlankUntilMs = target;
  }
}
static SemaphoreHandle_t frameMutex = nullptr;
static SemaphoreHandle_t rawFrameMutex = nullptr;

static void onUsbStateCallback(usb_stream_state_t state, void *arg) {
  if (state == STREAM_CONNECTED) {
    usbDeviceAttached = true;
    uvcCamSuspended = true; // เริ่มต้นในโหมด Suspend จาก FLAG_UVC_SUSPEND_AFTER_START
    Serial.println(">>> [USB-OTG] UVC CAMERA CONNECTED (Standby Cool Mode)! <<<");
  } else {
    usbDeviceAttached = false;
    uvcCamSuspended = true;
    rawUvcFrameSize = 0;
    latestFrameSize = 0;
    Serial.println("!!! [USB-OTG] UVC CAMERA DISCONNECTED !!!");
  }
}

static void cameraFrameCallback(uvc_frame *frame, void *user_ptr) {
  if (!cameraPoweredOn) return;
  if (!frame || !frame->data || frame->data_bytes == 0) return;

  if (rawFrameMutex && xSemaphoreTake(rawFrameMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
    if (frame->data_bytes <= MAX_FRAME_BUFFER_SIZE && rawUvcFrameBuffer != nullptr) {
      memcpy(rawUvcFrameBuffer, frame->data, frame->data_bytes);
      rawUvcFrameSize = frame->data_bytes;
      rawUvcWidth = frame->width;
      rawUvcHeight = frame->height;
      rawUvcFrameSeq++;
    }
    xSemaphoreGive(rawFrameMutex);
  }
}

void uvcInitTask(void *pvParameters) {
  vTaskDelay(pdMS_TO_TICKS(1500));
  Serial.println("[UVC] Initializing USB Host Stack for UVC Camera (GPIO 19/20)...");

  if (frameMutex == nullptr) frameMutex = xSemaphoreCreateMutex();
  if (rawFrameMutex == nullptr) rawFrameMutex = xSemaphoreCreateMutex();

  if (deinit_usb_hal != nullptr) {
    deinit_usb_hal();
  }

  usb = new USB_STREAM();
  usb->registerState(&onUsbStateCallback, NULL);
  usb->uvcConfiguration(
    480,
    320,
    FRAME_INTERVAL_FPS_15,
    MAX_FRAME_BUFFER_SIZE,
    _xferBufferA,
    _xferBufferB,
    MAX_FRAME_BUFFER_SIZE,
    _uvcFrameBuffer
  );
  usb->uvcCamRegisterCb(&cameraFrameCallback, NULL);
  uvcCamSuspended = true;
  usb->start();
  usbRunning = true;
  Serial.println("[UVC] USB Host started in Low-Power Suspend mode (180-deg Hardware Rotation Active).");

  uint32_t processedSeq = 0;

  while (true) {
    if (usb != nullptr && usbRunning && usbDeviceAttached) {
      if (cameraPoweredOn && uvcCamSuspended) {
        uvcCamSuspended = false;
        usb->uvcCamResume(NULL);
        unsigned long targetBlank = millis() + CAM_SWITCH_NOISE_BLANK_MS;
        if ((long)(targetBlank - camSwitchBlankUntilMs) > 0) camSwitchBlankUntilMs = targetBlank;
        Serial.println("[CAM-POWER] USB UVC Camera RESUMED (Active for Real Screen View)");
      } else if (!cameraPoweredOn && !uvcCamSuspended) {
        uvcCamSuspended = true;
        usb->uvcCamSuspend(NULL);
        unsigned long targetBlank = millis() + CAM_SWITCH_NOISE_BLANK_MS;
        if ((long)(targetBlank - camSwitchBlankUntilMs) > 0) camSwitchBlankUntilMs = targetBlank;
        Serial.println("[CAM-POWER] USB UVC Camera SUSPENDED (Power Saving / Cool Mode)");
      }
    }

    if (cameraPoweredOn && rawUvcFrameSeq != processedSeq) {
      size_t inLen = 0;
      uint32_t w = 480, h = 320;
      if (rawFrameMutex && xSemaphoreTake(rawFrameMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (rawUvcFrameSize > 0 && rawUvcFrameSize <= MAX_FRAME_BUFFER_SIZE && workInJpegBuffer != nullptr) {
          memcpy(workInJpegBuffer, rawUvcFrameBuffer, rawUvcFrameSize);
          inLen = rawUvcFrameSize;
          w = rawUvcWidth;
          h = rawUvcHeight;
          processedSeq = rawUvcFrameSeq;
        }
        xSemaphoreGive(rawFrameMutex);
      }

      if (inLen > 0) {
        bool rotatedOk = false;
        int outJpegLen = 0;
        if (rotRgbBuffer != nullptr && rotJpegBuffer != nullptr) {
          jpeg_dec_config_t decCfg = DEFAULT_JPEG_DEC_CONFIG();
          decCfg.output_type = JPEG_PIXEL_FORMAT_RGB888;
          jpeg_dec_handle_t jpegDec = NULL;
          if (jpeg_dec_open(&decCfg, &jpegDec) == JPEG_ERR_OK && jpegDec != NULL) {
            jpeg_dec_io_t decIo;
            memset(&decIo, 0, sizeof(decIo));
            decIo.inbuf = workInJpegBuffer;
            decIo.inbuf_len = (int)inLen;
            jpeg_dec_header_info_t outInfo;
            memset(&outInfo, 0, sizeof(outInfo));
            if (jpeg_dec_parse_header(jpegDec, &decIo, &outInfo) == JPEG_ERR_OK &&
                outInfo.width > 0 && outInfo.height > 0 &&
                ((int)outInfo.width * (int)outInfo.height * 3) <= (480 * 320 * 3)) {
              decIo.outbuf = rotRgbBuffer;
              if (jpeg_dec_process(jpegDec, &decIo) == JPEG_ERR_OK) {
                const int totalPx = (int)outInfo.width * (int)outInfo.height;
                for (int i = 0, j = totalPx - 1; i < j; i++, j--) {
                  uint8_t *p1 = rotRgbBuffer + (i * 3);
                  uint8_t *p2 = rotRgbBuffer + (j * 3);
                  uint8_t r = p1[0], g = p1[1], b = p1[2];
                  p1[0] = p2[0]; p1[1] = p2[1]; p1[2] = p2[2];
                  p2[0] = r;     p2[1] = g;     p2[2] = b;
                }
                jpeg_enc_config_t encCfg = DEFAULT_JPEG_ENC_CONFIG();
                encCfg.width = outInfo.width;
                encCfg.height = outInfo.height;
                encCfg.src_type = JPEG_PIXEL_FORMAT_RGB888;
                encCfg.subsampling = JPEG_SUBSAMPLE_420;
                encCfg.quality = 82;
                encCfg.rotate = JPEG_ROTATE_0D;
                jpeg_enc_handle_t jpegEnc = NULL;
                if (jpeg_enc_open(&encCfg, &jpegEnc) == JPEG_ERR_OK && jpegEnc != NULL) {
                  if (jpeg_enc_process(jpegEnc, rotRgbBuffer, totalPx * 3, rotJpegBuffer, MAX_FRAME_BUFFER_SIZE, &outJpegLen) == JPEG_ERR_OK && outJpegLen > 0) {
                    rotatedOk = true;
                    w = outInfo.width;
                    h = outInfo.height;
                  }
                  jpeg_enc_close(jpegEnc);
                }
              }
            }
            jpeg_dec_close(jpegDec);
          }
        }

        if (frameMutex && xSemaphoreTake(frameMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
          if (rotatedOk && (size_t)outJpegLen <= MAX_FRAME_BUFFER_SIZE) {
            memcpy(latestFrameBuffer, rotJpegBuffer, (size_t)outJpegLen);
            latestFrameSize = (size_t)outJpegLen;
          } else {
            memcpy(latestFrameBuffer, workInJpegBuffer, inLen);
            latestFrameSize = inLen;
          }
          currentCamWidth = w;
          currentCamHeight = h;
          camFrameCount++;
          if (camFrameCount == 1) {
            Serial.printf("*** [UVC] FIRST 180-ROTATED FRAME READY! Res: %ux%u, Size: %u bytes (rot=%d) ***\n",
                          (unsigned)w, (unsigned)h, (unsigned)latestFrameSize, rotatedOk ? 1 : 0);
          }
          xSemaphoreGive(frameMutex);
        }
      }
      vTaskDelay(pdMS_TO_TICKS(2));
    } else {
      vTaskDelay(pdMS_TO_TICKS(10));
    }
  }
}

// พารามิเตอร์เกณฑ์การตรวจจับเสียง (VOX)
static uint16_t voxThreshold  = 120;  // ค่าความดังขั้นต่ำที่จะตัดเสียงซ่า (Squelch)
static uint16_t voxHangTimeMs = 600;  // ระยะเวลาหน่วงท้ายคีย์ (ms) - 600ms กำจัดเสียงขาดช่วงระหว่างคำ
#define VOX_ATTACK_TIME_MS    20      // ระยะเวลาเสียงดังต่อเนื่องก่อนเริ่มดึงคีย์รับ (ms)

// Jitter RingBuffer สำหรับ PCM5102A I2S DAC
static RingbufHandle_t dacRingBuf = NULL;

// 1.4 Audio 3-Band Slider Equalizer Settings (dB: -10 to +10)
// RX EQ (วิทยุสื่อสาร -> ลำโพงแอป)
static int8_t rxBassDb = -4;    // <350 Hz (Low cut/boost)
static int8_t rxMidDb  = 2;     // 350Hz - 3kHz (Vocal core)
static int8_t rxTrebleDb = 4;   // >3 kHz (Clarity/De-hiss)
static String rxPreset = "crisp";

// TX EQ (ไมค์แอป -> วิทยุสื่อสาร)
static int8_t txBassDb = -5;    // <350 Hz (Breath/Plosive cut)
static int8_t txMidDb  = 3;     // 350Hz - 3kHz (Radio Punch)
static int8_t txTrebleDb = 4;   // >3 kHz (Consonant clarity)
static bool txLimiterEnabled = true; // Anti-clipping limiter
static String txPreset = "punchy";

// Precalculated linear gains
static float rxGainL = 0.63f, rxGainM = 1.26f, rxGainH = 1.58f;
static float txGainL = 0.56f, txGainM = 1.41f, txGainH = 1.58f;

void updateEqGains() {
  rxGainL = powf(10.0f, (float)rxBassDb / 20.0f);
  rxGainM = powf(10.0f, (float)rxMidDb / 20.0f);
  rxGainH = powf(10.0f, (float)rxTrebleDb / 20.0f);

  txGainL = powf(10.0f, (float)txBassDb / 20.0f);
  txGainM = powf(10.0f, (float)txMidDb / 20.0f);
  txGainH = powf(10.0f, (float)txTrebleDb / 20.0f);
}

void loadAudioToneConfig();
void saveAudioToneConfig();

// ============================================================================
// 2. Wi-Fi AP & SETUP MODE
// ============================================================================
const char* AP_SSID = "KCLINK RSC-1";
const char* AP_PASS = "";
static bool isWifiSetupMode = false;
static DNSServer dnsServer;
static unsigned long btnPressStartMs = 0;
static unsigned long lastLedBlinkMs = 0;
static bool ledBlinkState = false;

// ============================================================================
// 2.1 Wi-Fi & NVS SETTINGS
// ============================================================================
Preferences prefs;
String staSsid = "";
String staPass = "";
bool useStaticIP = true;
String staticIPStr = "192.168.1.245";
String gatewayStr = "192.168.1.1";
String subnetStr = "255.255.255.0";
String dnsStr = "8.8.8.8";
static uint16_t pttTotSeconds = 120; // Default 2 minutes (0 = disabled)
static unsigned long activeTxStartMs = 0;
String securityCode = "";

String sanitizeSecurityCode(const String& raw) {
  String out = "";
  out.reserve(raw.length());
  for (size_t i = 0; i < raw.length(); i++) {
    char c = raw[i];
    if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
      out += c;
    }
  }
  return out;
}

void startWifiSetupMode() {
  isWifiSetupMode = true;
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID); // Open AP (no password)
  dnsServer.start(53, "*", WiFi.softAPIP());
  digitalWrite(PIN_WIFI_LED, HIGH);
  Serial.println("[WIFI] Entered Setup Mode (AP: KCLINK RSC-1, Open/No Password)");
}

void loadNetworkConfig() {
  prefs.begin("kclink", false);
  staSsid = prefs.getString("wifi_ssid", "");
  staPass = prefs.getString("wifi_pass", "");
  useStaticIP = prefs.getBool("use_static", true);
  staticIPStr = prefs.getString("static_ip", "192.168.1.245");
  gatewayStr = prefs.getString("gateway", "192.168.1.1");
  subnetStr = prefs.getString("subnet", "255.255.255.0");
  dnsStr = prefs.getString("dns", "8.8.8.8");
  voxThreshold = prefs.getUShort("vox_thresh", 120);
  voxHangTimeMs = prefs.getUShort("vox_hang", 600);
  if (voxHangTimeMs < 400) voxHangTimeMs = 600;
  pttTotSeconds = prefs.getUShort("ptt_tot_sec", 120);
  securityCode = sanitizeSecurityCode(prefs.getString("sec_code", ""));
  prefs.end();
  Serial.printf("[CONFIG] Network Loaded: SSID='%s' | FixIP=%s (%s)\n",
                staSsid.c_str(), useStaticIP ? "ON" : "OFF (DHCP)", staticIPStr.c_str());
}

void loadAudioToneConfig() {
  // 3-Band EQ ย้ายไปประมวลผลเฉพาะเครื่อง/User แล้ว จึงตั้งค่ากลางบน ESP32-S3 เป็น Flat (0 dB) ไม่ทับเสียงแต่ละเครื่อง
  rxBassDb = 0;
  rxMidDb  = 0;
  rxTrebleDb = 0;
  rxPreset = "flat";

  txBassDb = 0;
  txMidDb  = 0;
  txTrebleDb = 0;
  txLimiterEnabled = true;
  txPreset = "flat";

  updateEqGains();
  Serial.println("[AUDIO-3EQ] Central ESP32-S3 EQ set to Flat (0 dB); per-device EQ handled on clients.");
}

void saveAudioToneConfig() {
  blankVoxForMs(600);
  prefs.begin("kclink_tone", false);
  prefs.putChar("rx_bass", rxBassDb);
  prefs.putChar("rx_mid", rxMidDb);
  prefs.putChar("rx_treble", rxTrebleDb);
  prefs.putString("rx_preset", rxPreset);

  prefs.putChar("tx_bass", txBassDb);
  prefs.putChar("tx_mid", txMidDb);
  prefs.putChar("tx_treble", txTrebleDb);
  prefs.putBool("tx_limiter", txLimiterEnabled);
  prefs.putString("tx_preset", txPreset);
  prefs.end();

  updateEqGains();
  Serial.println("[AUDIO-3EQ] 3-Band EQ saved to NVS and gains updated.");
}

void saveNetworkConfig(const String& ssid, const String& pass, bool useStatic, 
                       const String& ip, const String& gw, const String& sn, const String& dns) {
  prefs.begin("kclink", false);
  prefs.putString("wifi_ssid", ssid);
  if (pass.length() > 0) {
    prefs.putString("wifi_pass", pass);
  }
  prefs.putBool("use_static", useStatic);
  prefs.putString("static_ip", ip);
  prefs.putString("gateway", gw);
  prefs.putString("subnet", sn);
  prefs.putString("dns", dns);
  prefs.end();
  Serial.println("[CONFIG] Network configuration saved to NVS!");
}

// ============================================================================
// 3. DYNAMIC DNS (DDNS: NO-IP / DUCKDNS - INDEPENDENT PROFILES)
// ============================================================================
static String ddnsProvider = "noip";
static String noipHost = "";
static String noipUser = "";
static String noipPass = "";
static bool noipEnabled = false;
static String noipStatus = "disabled";
static String noipLastIp = "";
static bool noipForce = false;

static String duckHost = "";
static String duckToken = "";
static bool duckEnabled = false;
static String duckStatus = "disabled";
static String duckLastIp = "";
static bool duckForce = false;

static String cleanDdnsHost(String h) {
  h.trim();
  h.replace("https://", "");
  h.replace("http://", "");
  int slashIdx = h.indexOf('/');
  if (slashIdx > 0) h = h.substring(0, slashIdx);
  return h;
}

void loadDdnsConfig() {
  prefs.begin("kclink_ddns", true);
  ddnsProvider = prefs.getString("provider", "noip");
  String legacyHost = prefs.getString("host", "");
  String legacyUser = prefs.getString("user", "");
  String legacyPass = prefs.getString("pass", "");
  bool legacyEnabled = prefs.getBool("enabled", false);
  String legacyLastIp = prefs.getString("last_ip", "");

  noipHost = prefs.getString("noip_host", (!legacyHost.endsWith(".duckdns.org")) ? legacyHost : "");
  noipUser = prefs.getString("noip_user", (!legacyHost.endsWith(".duckdns.org")) ? legacyUser : "");
  noipPass = prefs.getString("noip_pass", (!legacyHost.endsWith(".duckdns.org")) ? legacyPass : "");
  noipEnabled = prefs.getBool("noip_en", (!legacyHost.endsWith(".duckdns.org")) ? legacyEnabled : false);
  noipLastIp = prefs.getString("noip_ip", (!legacyHost.endsWith(".duckdns.org")) ? legacyLastIp : "");

  duckHost = prefs.getString("duck_host", (legacyHost.endsWith(".duckdns.org")) ? legacyHost : "");
  duckToken = prefs.getString("duck_tok", "");
  duckEnabled = prefs.getBool("duck_en", (legacyHost.endsWith(".duckdns.org")) ? legacyEnabled : false);
  duckLastIp = prefs.getString("duck_ip", (legacyHost.endsWith(".duckdns.org")) ? legacyLastIp : "");
  prefs.end();

  noipStatus = noipEnabled ? "waiting" : "disabled";
  duckStatus = duckEnabled ? "waiting" : "disabled";
}

void saveDdnsConfig(const String& provider, const String& host, const String& userOrToken, const String& pass, bool enabled) {
  String cleanHost = cleanDdnsHost(host);
  String prov = provider;
  prov.trim();
  prov.toLowerCase();
  if (prov != "duckdns" && prov != "noip") prov = "noip";

  prefs.begin("kclink_ddns", false);
  prefs.putString("provider", prov);
  ddnsProvider = prov;
  if (prov == "duckdns") {
    duckHost = cleanHost;
    duckToken = userOrToken;
    duckToken.trim();
    duckEnabled = enabled;
    duckStatus = enabled ? "waiting" : "disabled";
    duckForce = true;
    prefs.putString("duck_host", duckHost);
    prefs.putString("duck_tok", duckToken);
    prefs.putBool("duck_en", duckEnabled);
  } else {
    noipHost = cleanHost;
    noipUser = userOrToken;
    noipUser.trim();
    if (pass.length() > 0) noipPass = pass;
    noipEnabled = enabled;
    noipStatus = enabled ? "waiting" : "disabled";
    noipForce = true;
    prefs.putString("noip_host", noipHost);
    prefs.putString("noip_user", noipUser);
    if (pass.length() > 0) prefs.putString("noip_pass", noipPass);
    prefs.putBool("noip_en", noipEnabled);
  }
  prefs.end();
}

bool isRadioSystemIdle();

void ddnsTask(void *pv) {
  unsigned long lastNoipCheck = 0, lastNoipUpdate = 0;
  unsigned long lastDuckCheck = 0, lastDuckUpdate = 0;
  while (true) {
    unsigned long now = millis();
    if (noipEnabled && (noipHost.length() == 0 || noipUser.length() == 0)) {
      noipStatus = "error: กรอก Hostname/Username ไม่ครบ";
    }
    if (duckEnabled && (duckHost.length() == 0 || duckToken.length() == 0)) {
      duckStatus = "error: กรอก Domain/Token ไม่ครบ";
    }

    bool noipDue = noipEnabled && (noipForce || lastNoipCheck == 0 || (now - lastNoipCheck > 3600000UL)) && noipHost.length() && noipUser.length();
    bool duckDue = duckEnabled && (duckForce || lastDuckCheck == 0 || (now - lastDuckCheck > 3600000UL)) && duckHost.length() && duckToken.length();

    if ((noipDue || duckDue) && WiFi.status() == WL_CONNECTED && (isRadioSystemIdle() || noipForce || duckForce)) {
      String ip;
      {
        WiFiClient c; HTTPClient h;
        h.setTimeout(4500);
        if (h.begin(c, "http://api.ipify.org") && h.GET() == 200) { ip = h.getString(); ip.trim(); }
        h.end();
      }
      if (ip.length() == 0) {
        if (noipDue) { noipForce = false; lastNoipCheck = now; noipStatus = "error: cannot get public IP"; }
        if (duckDue) { duckForce = false; lastDuckCheck = now; duckStatus = "error: cannot get public IP"; }
      } else {
        if (noipDue) {
          noipForce = false; lastNoipCheck = now;
          if (ip != noipLastIp || lastNoipUpdate == 0 || (now - lastNoipUpdate > 7UL * 86400000UL)) {
            WiFiClientSecure sc; sc.setInsecure();
            HTTPClient h; h.setTimeout(10000);
            String url = "https://dynupdate.no-ip.com/nic/update?hostname=" + noipHost + "&myip=" + ip;
            if (h.begin(sc, url)) {
              h.setAuthorization(noipUser.c_str(), noipPass.c_str());
              h.addHeader("User-Agent", "KCLINK-RSC1/2.0 esp32@kclink");
              int code = h.GET();
              String body = h.getString(); body.trim();
              h.end();
              if (code == 200 && (body.startsWith("good") || body.startsWith("nochg"))) {
                noipLastIp = ip; lastNoipUpdate = now;
                noipStatus = "OK " + body;
              } else {
                noipStatus = "error " + String(code) + " " + body;
              }
            } else {
              noipStatus = "error: connect failed";
            }
            Serial.printf("[DDNS-NoIP] %s (IP %s)\n", noipStatus.c_str(), ip.c_str());
          } else {
            noipStatus = "OK (IP unchanged " + ip + ")";
          }
        }
        if (duckDue) {
          duckForce = false; lastDuckCheck = now;
          if (ip != duckLastIp || lastDuckUpdate == 0 || (now - lastDuckUpdate > 7UL * 86400000UL)) {
            WiFiClientSecure sc; sc.setInsecure();
            HTTPClient h; h.setTimeout(10000);
            String dom = duckHost;
            dom.toLowerCase();
            dom.replace(".duckdns.org", "");
            String url = "https://www.duckdns.org/update?domains=" + dom + "&token=" + duckToken + "&ip=" + ip;
            if (h.begin(sc, url)) {
              int code = h.GET();
              String body = h.getString(); body.trim();
              h.end();
              if (code == 200 && body == "OK") {
                duckLastIp = ip; lastDuckUpdate = now;
                duckStatus = "OK (DuckDNS)";
              } else {
                duckStatus = "error " + String(code) + " " + body;
              }
            } else {
              duckStatus = "error: connect failed";
            }
            Serial.printf("[DDNS-DuckDNS] %s (IP %s)\n", duckStatus.c_str(), ip.c_str());
          } else {
            duckStatus = "OK (IP unchanged " + ip + ")";
          }
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

// ============================================================================
// 3.6 MEMORY CHANNELS CONFIGURATION & ACTIVE STATE (NVS PERSISTENT STORAGE)
// ============================================================================
static String memChannelsJson = "";
static int activeMemIdx = 0;
static String activeMemCh = "1";
static String activeMemFreq = "145.000";
static String activeMemPower = "HIGH";

void loadMemChannelsConfig() {
  prefs.begin("kclink_memch", true);
  memChannelsJson = prefs.getString("channels", "");
  activeMemIdx = prefs.getInt("act_idx", 0);
  activeMemCh = prefs.getString("act_ch", "");
  activeMemFreq = prefs.getString("act_freq", "");
  activeMemPower = prefs.getString("act_pwr", "");
  prefs.end();
  if (memChannelsJson.length() == 0) {
    memChannelsJson = R"([{"ch":"1","freq":"145.000","power":"HIGH"},{"ch":"2","freq":"144.900","power":"HIGH"},{"ch":"3","freq":"145.675","power":"HIGH"},{"ch":"4","freq":"144.925","power":"HIGH"},{"ch":"5","freq":"145.500","power":"HIGH"}])";
  }
  if (activeMemCh.length() == 0) {
    activeMemCh = "1";
    activeMemFreq = "145.000";
    activeMemPower = "HIGH";
  }
}

void saveMemChannelsConfig(const String& jsonStr) {
  if (jsonStr.length() > 0) {
    prefs.begin("kclink_memch", false);
    prefs.putString("channels", jsonStr);
    prefs.end();
    memChannelsJson = jsonStr;
    Serial.printf("[MEM_CH] Saved %d bytes to NVS\n", (int)jsonStr.length());
  }
}

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

// ============================================================================
// 3.7 ACTIVE CHANNEL BROADCAST & SAVE
// ============================================================================
void broadcastActiveChannel(AsyncWebSocketClient *targetClient = nullptr) {
  JsonDocument doc;
  doc["type"] = "ACTIVE_CHANNEL_UPDATED";
  doc["idx"] = activeMemIdx;
  doc["ch"] = activeMemCh;
  doc["freq"] = activeMemFreq;
  doc["power"] = activeMemPower;

  String out;
  serializeJson(doc, out);
  if (targetClient) {
    targetClient->text(out);
  } else {
    ws.textAll(out);
  }
}

void saveActiveChannelState(int idx, const String& ch, const String& freq, const String& power, bool broadcast = true) {
  activeMemIdx = idx;
  if (ch.length() > 0) activeMemCh = ch;
  if (freq.length() > 0) activeMemFreq = freq;
  if (power.length() > 0) activeMemPower = power;

  prefs.begin("kclink_memch", false);
  prefs.putInt("act_idx", activeMemIdx);
  prefs.putString("act_ch", activeMemCh);
  prefs.putString("act_freq", activeMemFreq);
  prefs.putString("act_pwr", activeMemPower);
  prefs.end();

  Serial.printf("[MEM_CH] Active channel saved to NVS: idx=%d, ch=%s, freq=%s, power=%s\n",
                activeMemIdx, activeMemCh.c_str(), activeMemFreq.c_str(), activeMemPower.c_str());

  if (broadcast) {
    broadcastActiveChannel();
  }
}

// ============================================================================
// 4. สถานะของระบบ & FLOOR CONTROL
// ============================================================================
enum RadioState {
  STATE_IDLE = 0,         // ช่องว่าง พร้อมใช้งาน
  STATE_RADIO_RX = 1,     // วิทยุรับสัญญาณเข้ามา (กระจายเสียงไปมือถือ)
  STATE_APP_TX = 2        // มือถือกดคีย์พูด (วิทยุออกอากาศ)
};

volatile RadioState currentState = STATE_IDLE;
bool isRadioSystemIdle() { return currentState == STATE_IDLE; }
String activeUser = "";
volatile uint32_t activeTxClientId = 0;
SemaphoreHandle_t floorMutex = NULL;
uint16_t currentAudioLevel = 0;
volatile uint16_t latestAudioRms = 0;
volatile uint16_t latestAudioPeak = 0;
volatile bool latestVoxActive = false;
static volatile uint32_t latestEnergyL = 0;
static volatile uint32_t latestEnergyR = 0;
static volatile int latestActiveChannel = 0;
std::set<uint32_t> diagSubscribers;

void broadcastState();
void broadcastSMeter(int bars, const String& label);
void broadcastFrequency(const String& freq, const String& sub, const String& ch);
bool setHardwarePtt(bool active);

void broadcastTotConfig(AsyncWebSocketClient* target = nullptr) {
  JsonDocument doc;
  doc["type"] = "TOT_CONFIG";
  doc["tot_sec"] = pttTotSeconds;
  String out;
  serializeJson(doc, out);
  if (target) target->text(out);
  else ws.textAll(out);
}

// ============================================================================
// 5. ระบบจัดการ PTT, TUNE UP/DOWN & ON-DEMAND CAMERA POWER CONTROL
// ============================================================================
static volatile unsigned long lastCamActiveMs = 0;
const unsigned long CAM_AUTO_OFF_TIMEOUT_MS = 35000;

static int roiX = 8;
static int roiY = 26;
static int roiW = 72;
static int roiH = 32;
static bool roiLocked = true;
static int chRoiRx = 86;
static int chRoiRy = 42;
static int chRoiRw = 13;
static int chRoiRh = 32;
static String chVal = "22";

void loadCameraRoiConfig() {
  prefs.begin("kclink_cam", false);
  bool migratedRot180 = prefs.getBool("rot180_v2", false);
  if (!migratedRot180) {
    prefs.putInt("roi_x", 8);
    prefs.putInt("roi_y", 26);
    prefs.putInt("roi_w", 72);
    prefs.putInt("roi_h", 32);
    prefs.putBool("roi_lock", true);
    prefs.putBool("rot180_v2", true);
  }
  roiX = prefs.getInt("roi_x", 8);
  roiY = prefs.getInt("roi_y", 26);
  roiW = prefs.getInt("roi_w", 72);
  roiH = prefs.getInt("roi_h", 32);
  roiLocked = prefs.getBool("roi_lock", true);
  chRoiRx = prefs.getInt("ch_rx", 86);
  chRoiRy = prefs.getInt("ch_ry", 42);
  chRoiRw = prefs.getInt("ch_rw", 13);
  chRoiRh = prefs.getInt("ch_rh", 32);
  chVal = prefs.getString("ch_val", "22");
  prefs.end();
}

void saveCameraRoiConfig(int x, int y, int w, int h, bool locked) {
  roiX = constrain(x, 0, 95);
  roiY = constrain(y, 0, 95);
  roiW = constrain(w, 5, 100 - roiX);
  roiH = constrain(h, 5, 100 - roiY);
  roiLocked = locked;
  prefs.begin("kclink_cam", false);
  prefs.putInt("roi_x", roiX);
  prefs.putInt("roi_y", roiY);
  prefs.putInt("roi_w", roiW);
  prefs.putInt("roi_h", roiH);
  prefs.putBool("roi_lock", roiLocked);
  prefs.end();
  Serial.printf("[CAM-ROI] Locked Green Frame Saved: x=%d%%, y=%d%%, w=%d%%, h=%d%%, locked=%d\n",
                roiX, roiY, roiW, roiH, roiLocked ? 1 : 0);
}

void saveCameraChannelRoiConfig(int rx, int ry, int rw, int rh, const String& val) {
  chRoiRx = constrain(rx, 0, 100);
  chRoiRy = constrain(ry, 0, 100);
  chRoiRw = constrain(rw, 1, 100);
  chRoiRh = constrain(rh, 1, 100);
  if (val.length() > 0) chVal = val;
  prefs.begin("kclink_cam", false);
  prefs.putInt("ch_rx", chRoiRx);
  prefs.putInt("ch_ry", chRoiRy);
  prefs.putInt("ch_rw", chRoiRw);
  prefs.putInt("ch_rh", chRoiRh);
  prefs.putString("ch_val", chVal);
  prefs.end();
  Serial.printf("[CAM-CH-ROI] Locked Channel Box Saved: rx=%d%%, ry=%d%%, rw=%d%%, rh=%d%%, ch=%s\n",
                chRoiRx, chRoiRy, chRoiRw, chRoiRh, chVal.c_str());
}

static unsigned long lastTunePulseMs = 0;
void triggerTuneStep(const String& dir) {
  unsigned long now = millis();
  if (now - lastTunePulseMs < 500) {
    Serial.printf("[TUNE] Pulse %s suppressed (debounced %lums < 500ms)\n", dir.c_str(), now - lastTunePulseMs);
    return;
  }
  lastTunePulseMs = now;
  lastCamActiveMs = now;
  int targetPin = (dir == "UP") ? PIN_TUNE_UP : PIN_TUNE_DN;
  Serial.printf("[TUNE] Stepping Memory Channel %s (Pulse GPIO %d -> 120ms)\n", dir.c_str(), targetPin);
  xTaskCreate([](void *param) {
    int pin = (int)(intptr_t)param;
    digitalWrite(pin, HIGH);
    vTaskDelay(pdMS_TO_TICKS(120));
    digitalWrite(pin, LOW);
    vTaskDelete(NULL);
  }, "tune_pulse", 2048, (void*)(intptr_t)targetPin, 3, NULL);
}

void handleTuneStep(const String& dir, int reqIdx = -1, const String& reqCh = "", const String& reqFreq = "", const String& reqPower = "") {
  triggerTuneStep(dir);

  if (reqIdx >= 0 && reqCh.length() > 0) {
    activeMemIdx = reqIdx;
    activeMemCh = reqCh;
    if (reqFreq.length() > 0) activeMemFreq = reqFreq;
    if (reqPower.length() > 0) activeMemPower = reqPower;
  } else {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, memChannelsJson);
    if (!err && doc.is<JsonArray>()) {
      JsonArray arr = doc.as<JsonArray>();
      int total = arr.size();
      if (total > 0) {
        if (dir == "UP") {
          activeMemIdx = (activeMemIdx + 1) % total;
        } else {
          activeMemIdx = (activeMemIdx - 1 + total) % total;
        }
        JsonObject item = arr[activeMemIdx];
        if (item.containsKey("ch")) activeMemCh = item["ch"].as<String>();
        else activeMemCh = String(activeMemIdx + 1);
        if (item.containsKey("freq")) activeMemFreq = item["freq"].as<String>();
        if (item.containsKey("power")) activeMemPower = item["power"].as<String>();
      }
    }
  }

  saveActiveChannelState(activeMemIdx, activeMemCh, activeMemFreq, activeMemPower, true);
}

bool setCameraPowerState(bool turnOn) {
  if (turnOn) {
    lastCamActiveMs = millis();
    if (cameraPoweredOn) return true;
    camSwitchBlankUntilMs = millis() + CAM_SWITCH_NOISE_BLANK_MS;
    cameraPoweredOn = true;
    digitalWrite(PIN_CAM_POWER_EN, HIGH);
    return true;
  } else {
    if (cameraPoweredOn) {
      camSwitchBlankUntilMs = millis() + CAM_SWITCH_NOISE_BLANK_MS;
    }
    cameraPoweredOn = false;
    digitalWrite(PIN_CAM_POWER_EN, LOW);
    return true;
  }
}

bool setHardwarePtt(bool active) {
  digitalWrite(PIN_PTT_OUT, active ? HIGH : LOW);
  if (!active) {
    i2s_zero_dma_buffer(I2S_NUM_0);
    // หน่วงปิดการตรวจจับ RX ชั่วคราว 600ms หลังปล่อยคีย์ เพื่อตัดเสียง "ปุ๊/หางสเควลช์" ตอนวิทยุสลับจาก TX กลับมา RX
    unsigned long targetBlank = millis() + 600;
    if ((long)(targetBlank - camSwitchBlankUntilMs) > 0) {
      camSwitchBlankUntilMs = targetBlank;
    }
  }
  return true;
}

bool requestTransmit(const String& user, uint32_t clientId = 0) {
  if (xSemaphoreTake(floorMutex, pdMS_TO_TICKS(50)) != pdTRUE) return false;

  bool granted = false;
  if (currentState == STATE_IDLE || currentState == STATE_RADIO_RX || (currentState == STATE_APP_TX && activeUser == user)) {
    bool isNewTx = (currentState != STATE_APP_TX || activeUser != user);
    currentState = STATE_APP_TX;
    activeUser = user;
    if (isNewTx || activeTxStartMs == 0) activeTxStartMs = millis();
    if (clientId != 0) activeTxClientId = clientId;
    setHardwarePtt(true);
    granted = true;
    Serial.printf("[FLOOR] Transmit Granted to: %s (Client #%u)\n", user.c_str(), clientId);
  } else {
    Serial.printf("[FLOOR] Transmit DENIED to: %s (Current: %s, User: %s)\n",
                  user.c_str(), (currentState == STATE_APP_TX) ? "APP_TX" : "RADIO_RX", activeUser.c_str());
  }
  xSemaphoreGive(floorMutex);

  if (granted) broadcastState();
  return granted;
}

bool releaseTransmit(const String& user) {
  if (xSemaphoreTake(floorMutex, pdMS_TO_TICKS(50)) != pdTRUE) return false;

  bool released = false;
  if (currentState == STATE_APP_TX && activeUser == user) {
    currentState = STATE_IDLE;
    activeUser = "";
    activeTxClientId = 0;
    activeTxStartMs = 0;
    setHardwarePtt(false);
    // ตัดสัญญาณ VOX ชั่วคราว 50ms หลังปล่อยคีย์ พอแค่กันเสียงคลิกรีเลย์ตัด โดยไม่ตัดคำแรกของคู่สนทนา
    blankVoxForMs(50);
    // เคลียร์แพ็กเก็ตเสียงตกค้างใน dacRingBuf ทันทีที่ปล่อยคีย์ เพื่อไม่ให้เกิดดีเลย์สะสมข้ามรอบ
    if (dacRingBuf) {
      size_t flushSize = 0;
      void *flushItem = NULL;
      while ((flushItem = xRingbufferReceive(dacRingBuf, &flushSize, 0)) != NULL) {
        vRingbufferReturnItem(dacRingBuf, flushItem);
      }
    }
    released = true;
    Serial.printf("[FLOOR] Transmit Released by: %s\n", user.c_str());
  }
  xSemaphoreGive(floorMutex);

  if (released) broadcastState();
  return released;
}

void setRadioRxState(bool active) {
  if (xSemaphoreTake(floorMutex, pdMS_TO_TICKS(20)) != pdTRUE) return;

  bool changed = false;
  if (active && currentState == STATE_IDLE) {
    currentState = STATE_RADIO_RX;
    activeUser = "RADIO_RX";
    changed = true;
  } else if (!active && currentState == STATE_RADIO_RX) {
    currentState = STATE_IDLE;
    activeUser = "";
    changed = true;
  }
  xSemaphoreGive(floorMutex);

  if (changed) broadcastState();
}

// ============================================================================
// 6. I2S DAC & PCM1808 ADC TASK (CORE 1)
// ============================================================================
void initI2sDac() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = AUDIO_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = AUDIO_DMA_BUF_COUNT,
    .dma_buf_len = AUDIO_DMA_BUF_LEN,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pin_config = {
    .mck_io_num = I2S_PIN_NO_CHANGE,
    .bck_io_num = PIN_I2S_BCLK,
    .ws_io_num = PIN_I2S_WS,
    .data_out_num = PIN_I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  i2s_zero_dma_buffer(I2S_NUM_0);
  Serial.println("[AUDIO] PCM5102A I2S DAC Initialized.");
}

void initPcm1808() {
  pinMode(PIN_PCM1808_DIN, INPUT_PULLDOWN);

  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = AUDIO_SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = AUDIO_DMA_BUF_COUNT,
    .dma_buf_len = AUDIO_DMA_BUF_LEN,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pin_config = {
    .mck_io_num = PIN_PCM1808_SCK,
    .bck_io_num = PIN_PCM1808_BCK,
    .ws_io_num = PIN_PCM1808_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = PIN_PCM1808_DIN
  };

  esp_err_t err = i2s_driver_install(I2S_NUM_1, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("[AUDIO] I2S_NUM_1 (PCM1808) Install Failed: 0x%x\n", err);
    return;
  }
  err = i2s_set_pin(I2S_NUM_1, &pin_config);
  if (err != ESP_OK) {
    Serial.printf("[AUDIO] I2S_NUM_1 (PCM1808) Set Pin Failed: 0x%x\n", err);
    return;
  }
  i2s_zero_dma_buffer(I2S_NUM_1);
  gpio_set_pull_mode((gpio_num_t)PIN_PCM1808_DIN, GPIO_PULLDOWN_ONLY);
  Serial.printf("[AUDIO] PCM1808 I2S ADC Initialized (SCK=%d, BCK=%d, LRC=%d, OUT=%d)\n",
                PIN_PCM1808_SCK, PIN_PCM1808_BCK, PIN_PCM1808_WS, PIN_PCM1808_DIN);
}

// ============================================================================
// G.711 u-law 2:1 CODEC (256 kbps PCM -> 128 kbps u-law)
// Packet format: [0]='K' (0x4B), [1]='U' (0x55), [2..]=8-bit G.711 u-law samples
// ============================================================================
static inline uint8_t linearToMulaw(int16_t sample) {
  int32_t pcm = (int32_t)sample;
  uint8_t sign = 0;
  if (pcm < 0) {
    sign = 0x80;
    pcm = -pcm;
  }
  if (pcm > 32635) pcm = 32635;
  pcm += 0x84;

  uint8_t exponent = 7;
  for (int32_t expMask = 0x4000; (pcm & expMask) == 0 && exponent > 0; exponent--, expMask >>= 1) {}
  uint8_t mantissa = (uint8_t)((pcm >> (exponent + 3)) & 0x0F);
  return (uint8_t)(~(sign | (exponent << 4) | mantissa));
}

static inline int16_t mulawToLinear(uint8_t ulaw) {
  uint8_t u = ~ulaw;
  int16_t t = (int16_t)(((u & 0x0F) << 3) + 0x84) << ((u & 0x70) >> 4);
  t -= 0x84;
  return (u & 0x80) ? -t : t;
}

static inline bool isMulawPacket(const uint8_t* data, size_t len) {
  return (len >= 3 && data[0] == 0x4B && data[1] == 0x55);
}

static size_t encodeMulawPacket(const int16_t* pcm, int numSamples, uint8_t* outBuf) {
  if (numSamples <= 0) return 0;
  outBuf[0] = 0x4B; // 'K'
  outBuf[1] = 0x55; // 'U'
  for (int i = 0; i < numSamples; i++) {
    outBuf[2 + i] = linearToMulaw(pcm[i]);
  }
  return (size_t)(2 + numSamples);
}

static int decodeMulawPacket(const uint8_t* data, size_t len, int16_t* outPcm, int maxOutSamples) {
  if (!isMulawPacket(data, len) || maxOutSamples <= 0) return 0;
  int count = (int)(len - 2);
  if (count > maxOutSamples) count = maxOutSamples;
  for (int i = 0; i < count; i++) {
    outPcm[i] = mulawToLinear(data[2 + i]);
  }
  return count;
}

// ============================================================================
// IMA-ADPCM 4:1 CODEC (256 kbps PCM -> 64 kbps ADPCM = ~8 KB/s @ 16 kHz)
// Packet format: [0]='K'(0x4B), [1]='A'(0x41), [2..3]=predictor(LE), [4]=stepIdx, [5..]=nibbles
// ============================================================================
static const int8_t IMA_INDEX_TABLE[16] = {
  -1, -1, -1, -1, 2, 4, 6, 8,
  -1, -1, -1, -1, 2, 4, 6, 8
};

static const int16_t IMA_STEP_TABLE[89] = {
  7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
  34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
  157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
  724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
  3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
  15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

static inline bool isAdpcmPacket(const uint8_t* data, size_t len) {
  return (len >= 6 && data[0] == 0x4B && data[1] == 0x41);
}

static size_t encodeAdpcmPacket(const int16_t* pcm, int numSamples, uint8_t* outBuf) {
  if (numSamples <= 0) return 0;
  int32_t predictor = pcm[0];
  int index = 0;
  outBuf[0] = 0x4B; // 'K'
  outBuf[1] = 0x41; // 'A'
  outBuf[2] = (uint8_t)(predictor & 0xFF);
  outBuf[3] = (uint8_t)((predictor >> 8) & 0xFF);
  outBuf[4] = (uint8_t)index;

  int outIdx = 5;
  uint8_t outByte = 0;
  for (int i = 0; i < numSamples; i++) {
    int32_t diff = (int32_t)pcm[i] - predictor;
    uint8_t nibble = 0;
    if (diff < 0) {
      nibble = 8;
      diff = -diff;
    }
    int32_t step = IMA_STEP_TABLE[index];
    int32_t vpdiff = step >> 3;
    if (diff >= step) { nibble |= 4; diff -= step; vpdiff += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 2; diff -= step; vpdiff += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 1; vpdiff += step; }

    if (nibble & 8) predictor -= vpdiff;
    else predictor += vpdiff;
    if (predictor > 32767) predictor = 32767;
    else if (predictor < -32768) predictor = -32768;

    index += IMA_INDEX_TABLE[nibble];
    if (index < 0) index = 0;
    else if (index > 88) index = 88;

    if ((i & 1) == 0) {
      outByte = nibble;
    } else {
      outBuf[outIdx++] = (uint8_t)(outByte | (nibble << 4));
    }
  }
  if ((numSamples & 1) != 0) {
    outBuf[outIdx++] = outByte;
  }
  return (size_t)outIdx;
}

static int decodeAdpcmPacket(const uint8_t* data, size_t len, int16_t* outPcm, int maxOutSamples) {
  if (!isAdpcmPacket(data, len) || maxOutSamples <= 0) return 0;
  int32_t predictor = (int16_t)((uint16_t)data[2] | ((uint16_t)data[3] << 8));
  int index = (int)data[4];
  if (index < 0) index = 0;
  else if (index > 88) index = 88;

  int payloadBytes = (int)(len - 5);
  int count = 0;
  for (int b = 0; b < payloadBytes && count < maxOutSamples; b++) {
    uint8_t byteVal = data[5 + b];
    for (int half = 0; half < 2 && count < maxOutSamples; half++) {
      uint8_t nibble = (half == 0) ? (byteVal & 0x0F) : ((byteVal >> 4) & 0x0F);
      int32_t step = IMA_STEP_TABLE[index];
      int32_t vpdiff = step >> 3;
      if (nibble & 4) vpdiff += step;
      if (nibble & 2) vpdiff += step >> 1;
      if (nibble & 1) vpdiff += step >> 2;
      if (nibble & 8) predictor -= vpdiff;
      else predictor += vpdiff;
      if (predictor > 32767) predictor = 32767;
      else if (predictor < -32768) predictor = -32768;

      index += IMA_INDEX_TABLE[nibble];
      if (index < 0) index = 0;
      else if (index > 88) index = 88;

      outPcm[count++] = (int16_t)predictor;
    }
  }
  return count;
}

static inline bool isAdpcm8kPacket(const uint8_t* data, size_t len) {
  return (len >= 6 && data[0] == 0x4B && data[1] == 0x38); // 'K','8'
}

static size_t encodeAdpcm8kPacket(const int16_t* pcm16k, int numSamples16k, uint8_t* outBuf) {
  int num8k = numSamples16k / 2;
  if (num8k <= 0) return 0;
  static int lastEnc8kIndex = 0;
  static unsigned long lastEnc8kMs = 0;
  unsigned long nowMs = millis();
  if (nowMs - lastEnc8kMs > 200) lastEnc8kIndex = 0;
  lastEnc8kMs = nowMs;

  int32_t predictor = ((int32_t)pcm16k[0] + (int32_t)pcm16k[1]) >> 1;
  int index = lastEnc8kIndex;
  outBuf[0] = 0x4B; // 'K'
  outBuf[1] = 0x38; // '8'
  outBuf[2] = (uint8_t)(predictor & 0xFF);
  outBuf[3] = (uint8_t)((predictor >> 8) & 0xFF);
  outBuf[4] = (uint8_t)index;

  int outIdx = 5;
  uint8_t outByte = 0;
  for (int i = 0; i < num8k; i++) {
    int32_t s8k = ((int32_t)pcm16k[2 * i] + (int32_t)pcm16k[2 * i + 1]) >> 1;
    int32_t diff = s8k - predictor;
    uint8_t nibble = 0;
    if (diff < 0) {
      nibble = 8;
      diff = -diff;
    }
    int32_t step = IMA_STEP_TABLE[index];
    int32_t vpdiff = step >> 3;
    if (diff >= step) { nibble |= 4; diff -= step; vpdiff += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 2; diff -= step; vpdiff += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 1; vpdiff += step; }

    if (nibble & 8) predictor -= vpdiff;
    else predictor += vpdiff;
    if (predictor > 32767) predictor = 32767;
    else if (predictor < -32768) predictor = -32768;

    index += IMA_INDEX_TABLE[nibble];
    if (index < 0) index = 0;
    else if (index > 88) index = 88;

    if ((i & 1) == 0) outByte = nibble;
    else outBuf[outIdx++] = (uint8_t)(outByte | (nibble << 4));
  }
  if ((num8k & 1) != 0) outBuf[outIdx++] = outByte;
  lastEnc8kIndex = index;
  return (size_t)outIdx;
}

static int decodeAdpcm8kPacket(const uint8_t* data, size_t len, int16_t* outPcm16k, int maxOutSamples) {
  if (!isAdpcm8kPacket(data, len) || maxOutSamples < 2) return 0;
  static int32_t lastDec8kSample = 0;
  static unsigned long lastDec8kMs = 0;
  int32_t predictor = (int16_t)((uint16_t)data[2] | ((uint16_t)data[3] << 8));
  int index = (int)data[4];
  if (index < 0) index = 0;
  else if (index > 88) index = 88;

  unsigned long nowMs = millis();
  int32_t prevSample = (nowMs - lastDec8kMs <= 200) ? lastDec8kSample : predictor;
  lastDec8kMs = nowMs;

  int payloadBytes = (int)(len - 5);
  int count = 0;
  for (int b = 0; b < payloadBytes && (count + 1) < maxOutSamples; b++) {
    uint8_t byteVal = data[5 + b];
    for (int half = 0; half < 2 && (count + 1) < maxOutSamples; half++) {
      uint8_t nibble = (half == 0) ? (byteVal & 0x0F) : ((byteVal >> 4) & 0x0F);
      int32_t step = IMA_STEP_TABLE[index];
      int32_t vpdiff = step >> 3;
      if (nibble & 4) vpdiff += step;
      if (nibble & 2) vpdiff += step >> 1;
      if (nibble & 1) vpdiff += step >> 2;
      if (nibble & 8) predictor -= vpdiff;
      else predictor += vpdiff;
      if (predictor > 32767) predictor = 32767;
      else if (predictor < -32768) predictor = -32768;

      index += IMA_INDEX_TABLE[nibble];
      if (index < 0) index = 0;
      else if (index > 88) index = 88;

      outPcm16k[count++] = (int16_t)((prevSample + predictor) >> 1);
      outPcm16k[count++] = (int16_t)predictor;
      prevSample = predictor;
    }
  }
  lastDec8kSample = prevSample;
  return count;
}

void AudioDacTxTask(void *pvParameters) {
  size_t itemSize = 0;
  static float txLp1 = 0.0f; // Lowpass @ 350 Hz
  static float txLp2 = 0.0f; // Lowpass @ 3000 Hz
  static float txGateGain = 0.0f;
  static unsigned long lastTxVoiceMs = 0;
  static bool txPrebuffering = true;
  const float alphaL = 0.1284f; // ~350Hz @ 16kHz
  const float alphaH = 0.6920f; // ~3000Hz @ 16kHz

  // บัฟเฟอร์แปลง Mono 16-bit เป็น Stereo 16-bit สำหรับชิป PCM5102A (L/R ซ้ำกัน)
  static int16_t stereoBuf[256 * 2];
  static int16_t zeroStereoBuf[256 * 2] = {0};

  while (true) {
    if (currentState != STATE_APP_TX) {
      txLp1 = 0.0f;
      txLp2 = 0.0f;
      txGateGain = 0.0f;
      txPrebuffering = true;
      uint8_t *drop = (uint8_t *)xRingbufferReceive(dacRingBuf, &itemSize, pdMS_TO_TICKS(16));
      if (drop != NULL) {
        vRingbufferReturnItem(dacRingBuf, (void *)drop);
      } else {
        size_t bw = 0;
        i2s_write(I2S_NUM_0, (const void*)zeroStereoBuf, sizeof(zeroStereoBuf), &bw, pdMS_TO_TICKS(20));
      }
      continue;
    }

    // Pre-buffer ~64ms (เหลือพื้นที่ว่าง <= 16384 - 2048) ก่อนเริ่มปล่อยเสียงเข้า DMA ป้องกันเสียงสะดุด/ปุดๆ จาก Wi-Fi Jitter
    if (txPrebuffering) {
      size_t freeSz = xRingbufferGetCurFreeSize(dacRingBuf);
      if (freeSz > (16384 - 2048)) {
        size_t bw = 0;
        i2s_write(I2S_NUM_0, (const void*)zeroStereoBuf, sizeof(zeroStereoBuf), &bw, pdMS_TO_TICKS(20));
        continue;
      }
      txPrebuffering = false;
    }

    uint8_t *item = (uint8_t *)xRingbufferReceive(dacRingBuf, &itemSize, pdMS_TO_TICKS(16));
    if (item == NULL || itemSize == 0) {
      if (item != NULL) vRingbufferReturnItem(dacRingBuf, (void *)item);
      txPrebuffering = true;
      size_t bw = 0;
      i2s_write(I2S_NUM_0, (const void*)zeroStereoBuf, sizeof(zeroStereoBuf), &bw, pdMS_TO_TICKS(20));
      continue;
    }

    static int16_t decodedBuf[2048];
    int16_t *samples = NULL;
    int count = 0;

    if (isAdpcm8kPacket(item, itemSize)) {
      count = decodeAdpcm8kPacket(item, itemSize, decodedBuf, 2048);
      samples = decodedBuf;
    } else if (isAdpcmPacket(item, itemSize)) {
      count = decodeAdpcmPacket(item, itemSize, decodedBuf, 2048);
      samples = decodedBuf;
    } else if (isMulawPacket(item, itemSize)) {
      count = decodeMulawPacket(item, itemSize, decodedBuf, 2048);
      samples = decodedBuf;
    } else {
      samples = (int16_t *)item;
      count = itemSize / sizeof(int16_t);
    }

    // คำนวณ RMS ของแพ็กเก็ตเพื่อทำ Smooth Noise Gate ตัดเสียงซ่าไมค์ตอนกดคีย์เปล่า (ไม่พูด)
    uint64_t sumSq = 0;
    for (int i = 0; i < count; i++) {
      int32_t s = samples[i];
      sumSq += (uint64_t)(s * s);
    }
    uint32_t pktRms = (count > 0) ? (uint32_t)sqrtf((float)sumSq / (float)count) : 0;
    unsigned long nowMs = millis();
    if (pktRms >= 55) {
      lastTxVoiceMs = nowMs;
    }
    float targetGate = ((nowMs - lastTxVoiceMs) <= 140) ? 1.0f : 0.0f;
    const float gateStep = (targetGate > txGateGain) ? 0.08f : 0.006f;

    int processed = 0;
    while (processed < count) {
      int batch = count - processed;
      if (batch > 256) batch = 256;

      for (int i = 0; i < batch; i++) {
        txGateGain += gateStep * (targetGate - txGateGain);
        float x = (float)samples[processed + i] * txGateGain;

        // Communications 3-Band Equalizer สำหรับเสียงไมค์ส่งออกวิทยุ
        txLp1 += alphaL * (x - txLp1);
        txLp2 += alphaH * (x - txLp2);

        float xLow = txLp1;
        float xHigh = x - txLp2;
        float xMid = txLp2 - txLp1;

        float y = xLow * txGainL + xMid * txGainM + xHigh * txGainH;
        int32_t val = (int32_t)y;

        if (txLimiterEnabled) {
          if (val > 27000) {
            val = 27000 + (val - 27000) / 3;
            if (val > 32000) val = 32000;
          } else if (val < -27000) {
            val = -27000 + (val + 27000) / 3;
            if (val < -32000) val = -32000;
          }
        } else {
          if (val > 32767) val = 32767;
          else if (val < -32768) val = -32768;
        }

        int16_t outVal = (int16_t)val;
        stereoBuf[i * 2]     = outVal;
        stereoBuf[i * 2 + 1] = outVal;
      }

      size_t bytesToWrite = batch * sizeof(int16_t) * 2;
      size_t bytesWritten = 0;
      i2s_write(I2S_NUM_0, (const void*)stereoBuf, bytesToWrite, &bytesWritten, pdMS_TO_TICKS(100));
      processed += batch;
    }

    vRingbufferReturnItem(dacRingBuf, (void *)item);
  }
}

static int16_t pcmChunk[256];
static int32_t i2sRawBuffer[512];

void AudioVoxTask(void *pvParameters) {
  const int SAMPLES_COUNT = 256;

  unsigned long voiceStartTime = 0;
  unsigned long lastVoiceTime = 0;
  bool isVoxActive = false;

  while (true) {
    size_t bytesRead = 0;
    esp_err_t err = i2s_read(I2S_NUM_1, (void*)i2sRawBuffer, sizeof(i2sRawBuffer), &bytesRead, pdMS_TO_TICKS(50));

    int64_t sumSquare = 0;
    int16_t peakVal = 0;
    if (err == ESP_OK && bytesRead > 0) {
      int samplesRead = bytesRead / (sizeof(int32_t) * 2);
      if (samplesRead > SAMPLES_COUNT) samplesRead = SAMPLES_COUNT;
      // 1. ตรวจสอบพลังงาน AC จริง (หักล้าง DC Bias) ของทั้ง Left (LIN) และ Right (RIN)
      int64_t sumL = 0, sumR = 0;
      for (int i = 0; i < samplesRead; i++) {
        sumL += i2sRawBuffer[i * 2] >> 16;
        sumR += i2sRawBuffer[i * 2 + 1] >> 16;
      }
      int32_t meanL = samplesRead > 0 ? (sumL / samplesRead) : 0;
      int32_t meanR = samplesRead > 0 ? (sumR / samplesRead) : 0;

      int64_t energyL = 0, energyR = 0;
      for (int i = 0; i < samplesRead; i++) {
        energyL += abs((i2sRawBuffer[i * 2] >> 16) - meanL);
        energyR += abs((i2sRawBuffer[i * 2 + 1] >> 16) - meanR);
      }

      // ล็อกแชนแนลที่มีสัญญาณเสียงพูดจริงอย่างเสถียร (Hysteresis ไม่สลับไปมาระหว่างคำ)
      static int activeChannel = 0; // 0 = Left (LIN), 1 = Right (RIN)
      static int64_t energyHistL = 0;
      static int64_t energyHistR = 0;
      energyHistL = (energyHistL * 15 + energyL) / 16;
      energyHistR = (energyHistR * 15 + energyR) / 16;
      if (energyHistL >= energyHistR * 1.1) activeChannel = 0;
      else if (energyHistR > energyHistL * 1.35) activeChannel = 1;

      latestEnergyL = (uint32_t)(energyHistL / (samplesRead > 0 ? samplesRead : 1));
      latestEnergyR = (uint32_t)(energyHistR / (samplesRead > 0 ? samplesRead : 1));
      latestActiveChannel = activeChannel;

      // 2. Communications Voice 3-Band Equalizer DSP:
      // - Low Band (<650Hz): คุมเสียงทุ้มอู้ 350-600Hz จาก FM De-emphasis, ฮัม 50Hz และโทน CTCSS ไม่ให้ล้นลำโพงมือถือ
      // - Mid Band (650Hz - 3kHz): เนื้อเสียงพูดและความคมชัดคำพูดแท้ๆ
      // - High Band (>3kHz): ความคมชัดปลายพยัญชนะ
      static float rxLp1 = 0.0f;      // Lowpass @ 650 Hz
      static float rxLp2 = 0.0f;      // Lowpass @ 3000 Hz
      const float alphaL = 0.2253f;   // ~650Hz @ 16kHz
      const float alphaH = 0.6920f;   // ~3000Hz @ 16kHz

      bool isCamSwitchBlanking = (camSwitchBlankUntilMs != 0) && ((long)(camSwitchBlankUntilMs - millis()) > 0);
      for (int i = 0; i < samplesRead; i++) {
        int32_t rawL = (i2sRawBuffer[i * 2] >> 16) - meanL;
        int32_t rawR = (i2sRawBuffer[i * 2 + 1] >> 16) - meanR;
        int32_t rawIn = (activeChannel == 0) ? rawL : rawR;

        // 1st-order DC-blocking high-pass filter (~20 Hz @ 16 kHz): eliminates post-PTT coupling capacitor DC decay
        static float rxDcPrevX = 0.0f;
        static float rxDcPrevY = 0.0f;
        float xRaw = (float)rawIn;
        float x = 0.992f * (rxDcPrevY + xRaw - rxDcPrevX);
        rxDcPrevX = xRaw;
        rxDcPrevY = x;

        if (isCamSwitchBlanking || currentState == STATE_APP_TX) {
          rxDcPrevY = 0.0f;
          rxLp1 = 0.0f;
          rxLp2 = 0.0f;
          pcmChunk[i] = 0;
          continue;
        }

        rxLp1 += alphaL * (x - rxLp1);
        rxLp2 += alphaH * (x - rxLp2);

        float xLow = rxLp1;
        float xHigh = x - rxLp2;
        float xMid = rxLp2 - rxLp1;

        // Apply 3-Band gains (bypassed Soft Compressor for A/B listening test)
        int32_t val = (int32_t)(xLow * rxGainL + xMid * rxGainM + xHigh * rxGainH);

        // Soft Limiter: บีบอัดแบบ Soft Knee ป้องกันเสียงคลิปแตก
        if (val > 28000) {
          val = 28000 + (val - 28000) / 3;
          if (val > 32000) val = 32000;
        } else if (val < -28000) {
          val = -28000 + (val + 28000) / 3;
          if (val < -32000) val = -32000;
        }

        pcmChunk[i] = (int16_t)val;
        sumSquare += (int32_t)pcmChunk[i] * pcmChunk[i];
        int16_t absV = abs(pcmChunk[i]);
        if (absV > peakVal) peakVal = absV;
      }

      for (int i = samplesRead; i < SAMPLES_COUNT; i++) {
        pcmChunk[i] = 0;
      }
    } else {
      memset(pcmChunk, 0, sizeof(pcmChunk));
      vTaskDelay(pdMS_TO_TICKS(5));
    }

    unsigned long now = millis();
    bool isCamBlankNow = (camSwitchBlankUntilMs != 0) && ((long)(camSwitchBlankUntilMs - now) > 0);

    uint16_t rms = isCamBlankNow ? 0 : (uint16_t)sqrt(sumSquare / SAMPLES_COUNT);
    if (peakVal < 40 && rms < 25) {
      rms = 0;
    }
    if (isCamBlankNow) {
      peakVal = 0;
    }
    currentAudioLevel = rms;

    // ลอจิกตัดสินใจ Software VOX (Simplex: ระงับการทำงานขณะที่กล่องกำลังกดคีย์ส่งวิทยุ STATE_APP_TX หรือช่วงตัดเสียงไฟกระชากเปิด/ปิดกล้อง)
    static float rxSmoothGain = 1.0f;
    if (currentState == STATE_APP_TX || isCamBlankNow) {
      if (isCamBlankNow && (isVoxActive || currentState == STATE_RADIO_RX)) {
        isVoxActive = false;
        setRadioRxState(false);
      } else {
        isVoxActive = false;
      }
      voiceStartTime = 0;
      lastVoiceTime = 0;
      rxSmoothGain = 0.0f;
    } else if (rms > voxThreshold) {
      lastVoiceTime = now;
      if (!isVoxActive) {
        if (voiceStartTime == 0) {
          voiceStartTime = now;
        } else if (now - voiceStartTime >= VOX_ATTACK_TIME_MS) {
          isVoxActive = true;
          setRadioRxState(true);
        }
      }
    } else {
      voiceStartTime = 0;
      if ((isVoxActive || currentState == STATE_RADIO_RX) && (now - lastVoiceTime >= voxHangTimeMs)) {
        isVoxActive = false;
        setRadioRxState(false);
      }
    }

    // ประมวลผลระดับความดังต่อตัวอย่าง (Sample-by-Sample Smooth Envelope) เพื่อไม่ให้เกิดรอยต่อเสียง "ปุ๊ๆ" ระหว่างคำพูด:
    // - ส่งแพ็กเก็ตเสียง 48ms ต่อเนื่องตลอดเวลาที่อยู่ใน STATE_RADIO_RX (ไม่ให้ Jitter Buffer ฝั่งเว็บ/แอปสะดุด)
    // - หากเงียบติดต่อกันเกิน 90ms (คู่สนทนาปล่อยคีย์แล้วและอยู่ในช่วงท้าย Hang Time) ค่อยๆ หรี่ Gain ลงอย่างนุ่มนวลระดับ Sample
    if (currentState == STATE_RADIO_RX) {
      unsigned long silenceMs = (rms > voxThreshold) ? 0 : ((now >= lastVoiceTime) ? (now - lastVoiceTime) : 0);
      float targetGain = (silenceMs > 220) ? 0.0f : 1.0f;
      const float stepRate = (targetGain > rxSmoothGain) ? 0.025f : 0.004f; // Hold 220ms + Attack ~8ms / Release ~50ms ไร้เสียงปุ๊ๆ ท้ายคำพูด
      for (int i = 0; i < SAMPLES_COUNT; i++) {
        rxSmoothGain += stepRate * (targetGain - rxSmoothGain);
        if (rxSmoothGain < 0.999f) {
          pcmChunk[i] = (int16_t)((float)pcmChunk[i] * rxSmoothGain);
        }
      }
    } else {
      rxSmoothGain = 0.0f;
    }

    // รวม buffer เสียงฝั่งรับวิทยุ (RADIO_RX) ครั้งละ ~48 ms (768 samples -> 8kHz IMA-ADPCM เหลือ 197 bytes = ~4.1 KB/s)
    static int16_t rxStreamBuf[768];
    static uint8_t rxEncodedBuf[5 + 192];
    static uint16_t rxStreamIdx = 0;
    if (currentState == STATE_RADIO_RX && ws.count() > 0) {
      for (int i = 0; i < SAMPLES_COUNT && rxStreamIdx < 768; i++) {
        rxStreamBuf[rxStreamIdx++] = pcmChunk[i];
      }
      if (rxStreamIdx >= 768) {
        size_t encLen = encodeAdpcm8kPacket(rxStreamBuf, 768, rxEncodedBuf);
        for (auto& c : ws.getClients()) {
          if (c.status() == WS_CONNECTED && (c.canSend() || c.queueLen() < 4)) {
            c.binary(rxEncodedBuf, encLen);
          }
        }
        rxStreamIdx = 0;
      }
    } else {
      rxStreamIdx = 0;
    }

    latestAudioRms = rms;
    latestAudioPeak = peakVal;
    latestVoxActive = isVoxActive;
  }
}

// ============================================================================
// 7. WEBSOCKET & WEB SERVER HANDLERS
// ============================================================================

void broadcastState() {
  JsonDocument doc;
  doc["type"] = "STATE";
  doc["state"] = (currentState == STATE_APP_TX) ? "APP_TX" : 
                 (currentState == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
  doc["user"] = activeUser;
  doc["busy"] = (currentState != STATE_IDLE);

  String output;
  serializeJson(doc, output);
  ws.textAll(output);
}

void broadcastSMeter(int bars, const String& label) {
  JsonDocument doc;
  doc["type"] = "SMETER";
  doc["bars"] = bars;
  doc["label"] = label;

  String output;
  serializeJson(doc, output);
  ws.textAll(output);
}

void broadcastFrequency(const String& freq, const String& sub, const String& ch) {
  JsonDocument doc;
  doc["type"] = "FREQ";
  doc["val"] = freq;
  doc["sub"] = sub;
  doc["channel"] = ch;

  String output;
  serializeJson(doc, output);
  ws.textAll(output);
}

// แผนผังเก็บรายชื่อผู้ใช้งานที่ Login เข้ามาในระบบ และบันทึกเวลากิจกรรมล่าสุด (Client Watchdog)
std::map<uint32_t, String> connectedUsers;
std::map<uint32_t, unsigned long> clientLastSeenMs;
const unsigned long CLIENT_HEARTBEAT_TIMEOUT_MS = 25000; // ตัดการเชื่อมต่อ user ที่เงียบหายเกิน 8 วินาที ป้องกัน User ผีค้างในระบบ

void broadcastUserList(const String& speaker = "") {
  JsonDocument doc;
  doc["type"] = "USER_LIST";
  JsonArray users = doc["users"].to<JsonArray>();

  std::vector<String> uniqueUsers;
  for (auto const& pair : connectedUsers) {
    if (pair.second.length() > 0) {
      bool exists = false;
      for (const auto& u : uniqueUsers) {
        if (u == pair.second) { exists = true; break; }
      }
      if (!exists) uniqueUsers.push_back(pair.second);
    }
  }
  for (const auto& u : uniqueUsers) {
    users.add(u);
  }
  doc["count"] = users.size();
  String spk = speaker;
  if (spk.isEmpty() && currentState == STATE_APP_TX && activeUser.length() > 0) {
    spk = activeUser;
  }
  if (spk.length() > 0) {
    doc["speaker"] = spk;
  }
  String output;
  serializeJson(doc, output);
  ws.textAll(output);
}

void sendUserListTo(AsyncWebSocketClient *client, const String& speaker = "") {
  if (!client || client->status() != WS_CONNECTED) return;

  JsonDocument doc;
  doc["type"] = "USER_LIST";
  JsonArray users = doc["users"].to<JsonArray>();

  std::vector<String> uniqueUsers;
  for (auto const& pair : connectedUsers) {
    if (pair.second.length() > 0) {
      bool exists = false;
      for (const auto& u : uniqueUsers) {
        if (u == pair.second) { exists = true; break; }
      }
      if (!exists) uniqueUsers.push_back(pair.second);
    }
  }
  for (const auto& u : uniqueUsers) {
    users.add(u);
  }
  doc["count"] = users.size();
  String spk = speaker;
  if (spk.isEmpty() && currentState == STATE_APP_TX && activeUser.length() > 0) {
    spk = activeUser;
  }
  if (spk.length() > 0) {
    doc["speaker"] = spk;
  }
  String output;
  serializeJson(doc, output);
  client->text(output);
}

void broadcastAudioToneConfig(AsyncWebSocketClient* target = NULL) {
  JsonDocument doc;
  doc["type"] = "AUDIO_TONE_CONFIG";
  doc["rx_preset"] = rxPreset;
  doc["rx_bass"] = rxBassDb;
  doc["rx_mid"] = rxMidDb;
  doc["rx_treble"] = rxTrebleDb;
  doc["tx_preset"] = txPreset;
  doc["tx_bass"] = txBassDb;
  doc["tx_mid"] = txMidDb;
  doc["tx_treble"] = txTrebleDb;
  doc["tx_limiter"] = txLimiterEnabled;

  String out;
  serializeJson(doc, out);
  if (target != NULL && target->status() == WS_CONNECTED) {
    target->text(out);
  } else {
    ws.textAll(out);
  }
}

void onWebSocketEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
                      AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("[WS] Client #%u Connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    clientLastSeenMs[client->id()] = millis();
    
    // ส่งสถานะปัจจุบันให้ Client ที่เพิ่งเชื่อมต่อ
    JsonDocument doc;
    doc["type"] = "STATE";
    doc["state"] = (currentState == STATE_APP_TX) ? "APP_TX" : 
                   (currentState == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
    doc["user"] = activeUser;
    doc["busy"] = (currentState != STATE_IDLE);

    String output;
    serializeJson(doc, output);
    client->text(output);

    // ส่งค่า VOX Config (เกณฑ์ความไว และ เวลาปล่อยคีย์) ล่าสุดจาก Flash ให้ Client ทันที
    JsonDocument voxDoc;
    voxDoc["type"] = "VOX_CONFIG";
    voxDoc["threshold"] = voxThreshold;
    voxDoc["hang"] = voxHangTimeMs;
    String voxOut;
    serializeJson(voxDoc, voxOut);
    client->text(voxOut);
    broadcastTotConfig(client);

    // ส่งข้อมูล Audio Tone & EQ ล่าสุดให้ Client ทันที
    broadcastAudioToneConfig(client);

    // ส่งรายชื่อผู้ใช้งานปัจจุบันให้เฉพาะ Client ที่เพิ่งเชื่อมต่อเข้ามาใหม่ (ไม่รบกวนหน้าจอเครื่องอื่น)
    sendUserListTo(client);

    // ส่งข้อมูล Memory Channels ล่าสุดจากส่วนกลางให้ Client ทันทีที่เชื่อมต่อ
    if (memChannelsJson.length() > 0) {
      String memMsg = String("{\"type\":\"MEMORY_CHANNELS_UPDATED\",\"channels\":") + memChannelsJson + "}";
      client->text(memMsg);
    }
    // ส่งตำแหน่งช่องปัจจุบันที่บันทึกไว้ใน ESP32 ให้ Client ทันที
    broadcastActiveChannel(client);

  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("[WS] Client #%u Disconnected\n", client->id());
    diagSubscribers.erase(client->id());
    clientLastSeenMs.erase(client->id());
    bool hadUser = connectedUsers.count(client->id()) > 0;
    String disconnectedUser = hadUser ? connectedUsers[client->id()] : "";
    connectedUsers.erase(client->id());
    if (hadUser && !disconnectedUser.isEmpty()) {
      // ตรวจสอบว่ายังมี Socket อื่นของ User เดียวกันเชื่อมต่ออยู่หรือไม่
      bool stillOnline = false;
      for (auto const& pair : connectedUsers) {
        if (pair.second.equalsIgnoreCase(disconnectedUser)) {
          stillOnline = true;
          break;
        }
      }
      if (!stillOnline) {
        if (activeUser == disconnectedUser) {
          releaseTransmit(disconnectedUser);
        }
        broadcastUserList();
      }
    }

  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo *info = (AwsFrameInfo*)arg;
    clientLastSeenMs[client->id()] = millis();

    // 1. จัดการข้อมูลเสียง Audio Binary Stream (รับเฉพาะจาก Client ที่ถือสิทธิ์คีย์ส่ง activeTxClientId เท่านั้น ป้องกันคีย์ซ้อน)
    if (info->opcode == WS_BINARY) {
      String senderUser = connectedUsers.count(client->id()) ? connectedUsers[client->id()] : "";
      bool isAuthorizedSpeaker = (activeTxClientId == client->id()) || (activeTxClientId == 0 && !senderUser.isEmpty() && senderUser == activeUser);
      if (currentState == STATE_APP_TX && isAuthorizedSpeaker && len > 0) {
        // ประกอบเฟรม WebSocket Binary ให้สมบูรณ์ก่อนส่งต่อ ป้องกันหัว "KU" ถูกแบ่งข้าม TCP segment
        static uint8_t wsBinReasmBuf[2048];
        static uint32_t wsBinReasmClient = 0;
        const uint8_t *txData = data;
        size_t txLen = len;
        bool readyToSend = false;

        if (info->final && info->index == 0 && info->len == len) {
          readyToSend = true;
        } else if (info->len > 0 && info->len <= sizeof(wsBinReasmBuf)) {
          if (info->index == 0) wsBinReasmClient = client->id();
          if (wsBinReasmClient == client->id() && (info->index + len) <= info->len) {
            memcpy(wsBinReasmBuf + info->index, data, len);
            if (info->final && (info->index + len) == info->len) {
              txData = wsBinReasmBuf;
              txLen = info->len;
              readyToSend = true;
            }
          }
        }

        if (readyToSend) {
          bool isAdpcm8k = isAdpcm8kPacket(txData, txLen);
          bool isAdpcm = isAdpcmPacket(txData, txLen);
          bool isMulaw = isMulawPacket(txData, txLen);

          // ส่งเข้า RingBuffer แบบ Non-blocking พร้อมระบบ Auto Catch-Up (DAC ต้องการ PCM 16-bit):
          if (dacRingBuf) {
            const uint8_t *dacPtr = txData;
            size_t dacLen = txLen;
            static int16_t txPcmDecBuf[1024];
            if (isAdpcm8k) {
              int decSamples = decodeAdpcm8kPacket(txData, txLen, txPcmDecBuf, 1024);
              dacPtr = (decSamples > 0) ? (const uint8_t *)txPcmDecBuf : txData;
              dacLen = (decSamples > 0) ? (size_t)decSamples * 2 : 0;
            } else if (isAdpcm) {
              int decSamples = decodeAdpcmPacket(txData, txLen, txPcmDecBuf, 1024);
              dacPtr = (decSamples > 0) ? (const uint8_t *)txPcmDecBuf : txData;
              dacLen = (decSamples > 0) ? (size_t)decSamples * 2 : 0;
            } else if (isMulaw) {
              int decSamples = decodeMulawPacket(txData, txLen, txPcmDecBuf, 1024);
              dacPtr = (decSamples > 0) ? (const uint8_t *)txPcmDecBuf : txData;
              dacLen = (decSamples > 0) ? (size_t)decSamples * 2 : 0;
            }
            if (dacLen > 0) {
              if (xRingbufferGetCurFreeSize(dacRingBuf) < 4096) {
                size_t dropSize = 0;
                void *dropItem = NULL;
                while (xRingbufferGetCurFreeSize(dacRingBuf) < 10240 &&
                       (dropItem = xRingbufferReceive(dacRingBuf, &dropSize, 0)) != NULL) {
                  vRingbufferReturnItem(dacRingBuf, dropItem);
                }
              }
              xRingbufferSend(dacRingBuf, dacPtr, dacLen, 0);
            }
          }

          // Rebroadcast เสียงไมค์สดไปยังไคลเอนต์เครื่องอื่นทั้งหมดในวงสนทนา (8kHz IMA-ADPCM ~4 KB/s)
          const uint8_t *relayPtr = txData;
          size_t relayLen = txLen;
          static uint8_t txAdpcmBuf[5 + 512];
          if (!isAdpcm8k && !isAdpcm && !isMulaw && txLen >= 4 && txLen <= 2048 && (txLen % 4) == 0) {
            size_t encLen = encodeAdpcm8kPacket((const int16_t *)txData, (int)(txLen / 2), txAdpcmBuf);
            if (encLen > 0) {
              relayPtr = txAdpcmBuf;
              relayLen = encLen;
            }
          }
          for (auto& c : ws.getClients()) {
            if (c.status() == WS_CONNECTED && c.id() != client->id() && (c.canSend() || c.queueLen() < 4)) {
              c.binary(relayPtr, relayLen);
            }
          }
        }
      }
    } 
    // 2. จัดการคำสั่งควบคุม JSON Text
    else if (info->opcode == WS_TEXT) {
      if (info->final && info->index == 0 && info->len == len) {
        JsonDocument doc;
        if (!deserializeJson(doc, data, len)) {
          String msgType = doc["type"] | "";
          String defaultUser = connectedUsers.count(client->id()) ? connectedUsers[client->id()] : ("Client_" + String(client->id()));

          if (msgType == "USER_LOGIN") {
            String user = doc["user"] | "";
            if (user.isEmpty()) user = defaultUser;

            String reqCode = sanitizeSecurityCode(doc["security_code"] | "");
            if (securityCode.length() > 0 && reqCode != securityCode) {
              Serial.printf("[AUTH] Login rejected (Invalid Security Code) for '%s' (Client #%u)\n", user.c_str(), client->id());
              if (connectedUsers.count(client->id())) {
                connectedUsers.erase(client->id());
                clientLastSeenMs.erase(client->id());
                diagSubscribers.erase(client->id());
                broadcastUserList();
              }
              JsonDocument rejDoc;
              rejDoc["type"] = "LOGIN_REJECTED";
              rejDoc["reason"] = "INVALID_SECURITY_CODE";
              rejDoc["user"] = user;
              rejDoc["message"] = "รหัสความปลอดภัยไม่ถูกต้อง กรุณาตรวจสอบในเมนู ตั้งค่า Server";
              String rejOut;
              serializeJson(rejDoc, rejOut);
              client->text(rejOut);
              return;
            }

            // ลบเฉพาะ Client เก่าที่ Socket ตายไปแล้วเท่านั้น (ไม่เตะ Tab อื่นที่ยังเปิดอยู่ เพื่อไม่ให้แย่งกัน Reconnect จนชื่อกระพริบ)
            for (auto it = connectedUsers.begin(); it != connectedUsers.end(); ) {
              if (it->first != client->id() && it->second.equalsIgnoreCase(user)) {
                AsyncWebSocketClient *other = ws.client(it->first);
                if (!other || other->status() != WS_CONNECTED) {
                  clientLastSeenMs.erase(it->first);
                  diagSubscribers.erase(it->first);
                  it = connectedUsers.erase(it);
                } else {
                  ++it;
                }
              } else {
                ++it;
              }
            }

            connectedUsers[client->id()] = user;
            clientLastSeenMs[client->id()] = millis();
            Serial.printf("[AUTH] User Login: %s (Client #%u)\n", user.c_str(), client->id());
            broadcastUserList();
            if (memChannelsJson.length() > 0) {
              String memMsg = String("{\"type\":\"MEMORY_CHANNELS_UPDATED\",\"channels\":") + memChannelsJson + "}";
              client->text(memMsg);
            }
            broadcastActiveChannel(client);

          } else if (msgType == "USER_LOGOUT") {
            String user = connectedUsers.count(client->id()) ? connectedUsers[client->id()] : defaultUser;
            Serial.printf("[AUTH] User Logout: %s (Client #%u)\n", user.c_str(), client->id());
            connectedUsers.erase(client->id());
            clientLastSeenMs.erase(client->id());
            diagSubscribers.erase(client->id());
            broadcastUserList();

          } else if (msgType == "GET_USERS") {
            sendUserListTo(client);

          } else if (msgType == "PTT_DOWN") {
            if (securityCode.length() > 0 && !connectedUsers.count(client->id())) return;
            String user = doc["user"] | defaultUser;
            if (requestTransmit(user, client->id())) {
              broadcastUserList(user);
            } else {
              // ปฏิเสธการกดคีย์ซ้ำซ้อน: แจ้ง PTT_DENIED กลับไปยังผู้ที่กดซ้ำ และยืนยันผู้ถือคีย์ปัจจุบันให้ทุกเครื่องทราบ
              JsonDocument denyDoc;
              denyDoc["type"] = "PTT_DENIED";
              denyDoc["holder"] = activeUser;
              denyDoc["state"] = (currentState == STATE_APP_TX) ? "APP_TX" :
                                 (currentState == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
              String denyOut;
              serializeJson(denyDoc, denyOut);
              client->text(denyOut);
              broadcastState();
              broadcastUserList(activeUser);
            }

          } else if (msgType == "PTT_UP") {
            String user = doc["user"] | defaultUser;
            if (releaseTransmit(user)) {
              broadcastUserList();
            }

          } else if (msgType == "SET_VOX") {
            if (doc["threshold"].is<uint16_t>()) voxThreshold = doc["threshold"];
            if (doc["hang"].is<uint16_t>()) voxHangTimeMs = doc["hang"];
            blankVoxForMs(600);
            prefs.begin("kclink", false);
            prefs.putUShort("vox_thresh", voxThreshold);
            prefs.putUShort("vox_hang", voxHangTimeMs);
            prefs.end();
            Serial.printf("[CONFIG] VOX Threshold set to %d, HangTime=%d ms\n", voxThreshold, voxHangTimeMs);

            // กระจาย VOX_CONFIG ให้ทุก Client อัปเดตหน้าจอพร้อมกันแบบ Real-time
            JsonDocument voxDoc;
            voxDoc["type"] = "VOX_CONFIG";
            voxDoc["threshold"] = voxThreshold;
            voxDoc["hang"] = voxHangTimeMs;
            String voxOut;
            serializeJson(voxDoc, voxOut);
            ws.textAll(voxOut);

          } else if (msgType == "SET_TOT") {
            if (doc["tot_sec"].is<uint16_t>() || doc["tot_sec"].is<int>()) {
              int val = doc["tot_sec"].as<int>();
              if (val < 0) val = 0;
              if (val > 3600) val = 3600;
              pttTotSeconds = (uint16_t)val;
              prefs.begin("kclink", false);
              prefs.putUShort("ptt_tot_sec", pttTotSeconds);
              prefs.end();
              Serial.printf("[CONFIG] PTT TOT set to %u sec\n", pttTotSeconds);
              broadcastTotConfig();
            }

          } else if (msgType == "SET_AUDIO_TONE") {
            if (doc.containsKey("rx_preset")) rxPreset = doc["rx_preset"].as<String>();
            if (doc.containsKey("rx_bass")) rxBassDb = doc["rx_bass"].as<int8_t>();
            if (doc.containsKey("rx_mid")) rxMidDb = doc["rx_mid"].as<int8_t>();
            if (doc.containsKey("rx_treble")) rxTrebleDb = doc["rx_treble"].as<int8_t>();
            if (doc.containsKey("tx_preset")) txPreset = doc["tx_preset"].as<String>();
            if (doc.containsKey("tx_bass")) txBassDb = doc["tx_bass"].as<int8_t>();
            if (doc.containsKey("tx_mid")) txMidDb = doc["tx_mid"].as<int8_t>();
            if (doc.containsKey("tx_treble")) txTrebleDb = doc["tx_treble"].as<int8_t>();
            if (doc.containsKey("tx_limiter")) txLimiterEnabled = doc["tx_limiter"].as<bool>();
            saveAudioToneConfig();
            broadcastAudioToneConfig();

          } else if (msgType == "TUNE_STEP") {
            String dir = doc["dir"] | "UP";
            int reqIdx = doc.containsKey("idx") ? (int)doc["idx"] : -1;
            String reqCh = doc["ch"] | "";
            String reqFreq = doc["freq"] | "";
            String reqPwr = doc["power"] | "";
            handleTuneStep(dir, reqIdx, reqCh, reqFreq, reqPwr);

          } else if (msgType == "SET_ACTIVE_CHANNEL") {
            int reqIdx = doc.containsKey("idx") ? (int)doc["idx"] : -1;
            String reqCh = doc["ch"] | "";
            String reqFreq = doc["freq"] | "";
            String reqPwr = doc["power"] | "";
            if (reqCh.length() > 0) {
              if (reqIdx < 0) {
                JsonDocument mDoc;
                if (!deserializeJson(mDoc, memChannelsJson) && mDoc.is<JsonArray>()) {
                  JsonArray arr = mDoc.as<JsonArray>();
                  for (size_t i = 0; i < arr.size(); i++) {
                    String c = arr[i]["ch"] | "";
                    if (c == reqCh || c.toInt() == reqCh.toInt()) {
                      reqIdx = (int)i;
                      if (reqFreq.length() == 0) reqFreq = arr[i]["freq"] | "";
                      if (reqPwr.length() == 0) reqPwr = arr[i]["power"] | "";
                      break;
                    }
                  }
                }
              }
              if (reqIdx < 0) reqIdx = 0;
              saveActiveChannelState(reqIdx, reqCh, reqFreq, reqPwr, true);
            }

          } else if (msgType == "CAM_POWER") {
            bool turnOn = doc["on"] | false;
            setCameraPowerState(turnOn);

          } else if (msgType == "DIAG_REQ" || msgType == "AUDIO_DIAG_REQ") {
            bool active = doc["active"] | false;
            if (active) {
              diagSubscribers.insert(client->id());
            } else {
              diagSubscribers.erase(client->id());
            }
            Serial.printf("[DIAG] Client #%u active=%d (subs=%d)\n", client->id(), active ? 1 : 0, (int)diagSubscribers.size());

          } else if (msgType == "PING") {
            clientLastSeenMs[client->id()] = millis();
            String user = doc["user"] | "";
            bool isAllowedToRegister = (securityCode.length() == 0) || (connectedUsers.count(client->id()) > 0);
            if (user.length() > 0 && isAllowedToRegister) {
              if (!connectedUsers.count(client->id()) || connectedUsers[client->id()] != user) {
                for (auto it = connectedUsers.begin(); it != connectedUsers.end(); ) {
                  if (it->first != client->id() && it->second.equalsIgnoreCase(user)) {
                    AsyncWebSocketClient *other = ws.client(it->first);
                    if (!other || other->status() != WS_CONNECTED) {
                      clientLastSeenMs.erase(it->first);
                      diagSubscribers.erase(it->first);
                      it = connectedUsers.erase(it);
                    } else {
                      ++it;
                    }
                  } else {
                    ++it;
                  }
                }
                connectedUsers[client->id()] = user;
                broadcastUserList();
              }
            }
            client->text("{\"type\":\"PONG\"}");
          }
        }
      }
    }
  }
}

// ============================================================================
// 8. SETUP & LOOP
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n========================================================");
  Serial.println("  POC LINK BOX VERSION 2 - ESP32-S3 ARDUINO SKETCH      ");
  Serial.println("  ICOM IC-2300 Edition (Optical S-Meter & 7-Segment OCR)");
  Serial.println("========================================================\n");

  floorMutex = xSemaphoreCreateMutex();
  frameMutex = xSemaphoreCreateMutex();
  rawFrameMutex = xSemaphoreCreateMutex();

  // กำหนดขา PTT Output, TUNE UP/DOWN และขาควบคุมการจ่ายไฟกล้อง
  pinMode(PIN_PTT_OUT, OUTPUT);
  digitalWrite(PIN_PTT_OUT, LOW);
  pinMode(PIN_TUNE_UP, OUTPUT);
  digitalWrite(PIN_TUNE_UP, LOW);
  pinMode(PIN_TUNE_DN, OUTPUT);
  digitalWrite(PIN_TUNE_DN, LOW);
  pinMode(PIN_READY_LED, OUTPUT);
  digitalWrite(PIN_READY_LED, LOW);
  pinMode(PIN_CAM_POWER_EN, OUTPUT);
  digitalWrite(PIN_CAM_POWER_EN, LOW);
  pinMode(PIN_WIFI_BTN, INPUT_PULLUP);
  pinMode(PIN_WIFI_LED, OUTPUT);
  digitalWrite(PIN_WIFI_LED, LOW);
  lastCamActiveMs = millis();

  // โหลดพิกัดกรอบสีเขียว (Locked ROI) ที่บันทึกไว้ใน NVS
  loadCameraRoiConfig();

  // จัดสรร Buffer ภาพใน PSRAM สำหรับกล้อง USB UVC
  if (psramInit()) {
    Serial.printf("[PSRAM] OK! Total: %u MB | Free: %u MB\n",
                  (unsigned)(ESP.getPsramSize() / (1024 * 1024)),
                  (unsigned)(ESP.getFreePsram() / (1024 * 1024)));
  }
  _uvcFrameBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  latestFrameBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  serveFrameBufferA = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  serveFrameBufferB = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  _xferBufferA = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  _xferBufferB = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  rawUvcFrameBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  workInJpegBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  rotRgbBuffer = (uint8_t *)jpeg_calloc_align(480 * 320 * 3 + 64, 16);
  rotJpegBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);

  // เริ่มต้นระบบเสียง I2S DAC (ส่งออกไมค์) และ I2S ADC PCM1808 (รับเสียงวิทยุ)
  initI2sDac();
  initPcm1808();

  // สร้าง Jitter RingBuffer ขนาด 16KB (~500ms) พร้อม Auto Catch-Up และ Task ขับเสียง DAC แยกอิสระบน Core 1
  dacRingBuf = xRingbufferCreate(16384, RINGBUF_TYPE_NOSPLIT);
  if (dacRingBuf != NULL) {
    xTaskCreatePinnedToCore(AudioDacTxTask, "AudioDacTxTask", 4096, NULL, 3, NULL, 1);
    Serial.println("[AUDIO] PCM5102A Jitter Buffer & Tx Task Started on Core 1.");
  }

  // สร้าง Task สำหรับระบบเสียงและ VOX บน Core 1
  xTaskCreatePinnedToCore(
    AudioVoxTask,
    "AudioVoxTask",
    8192,
    NULL,
    2, // Priority 2 เพื่อไม่ให้แย่ง CPU จากงาน Wi-Fi / LwIP Network Stack
    NULL,
    1 // ผูกติด Core 1
  );

  // เริ่มต้น Task สำหรับกล้อง USB UVC บน Core 1 (หากจัดสรร PSRAM สำเร็จ)
  if (_uvcFrameBuffer && latestFrameBuffer && serveFrameBufferA && serveFrameBufferB && _xferBufferA && _xferBufferB) {
    xTaskCreatePinnedToCore(uvcInitTask, "uvcInitTask", 12288, NULL, 1, NULL, 0);
  } else {
    Serial.println("[UVC] ERROR: PSRAM allocation failed! Please set Tools > PSRAM: OPI PSRAM");
  }

  // 1. โหลดการตั้งค่าเครือข่าย Wi-Fi และ Fix IP จาก NVS
  loadNetworkConfig();

  // 2. กำหนดค่า Fixed IP หากเปิดใช้งาน
  if (useStaticIP) {
    IPAddress local_IP, gateway, subnet, primaryDNS;
    if (local_IP.fromString(staticIPStr) &&
        gateway.fromString(gatewayStr) &&
        subnet.fromString(subnetStr) &&
        primaryDNS.fromString(dnsStr)) {
      WiFi.config(local_IP, gateway, subnet, primaryDNS);
      Serial.printf("[WIFI] Static IP Configured: %s | GW: %s | Subnet: %s | DNS: %s\n",
                    staticIPStr.c_str(), gatewayStr.c_str(), subnetStr.c_str(), dnsStr.c_str());
    } else {
      Serial.println("[WIFI] Warning: Invalid Static IP format, using DHCP");
    }
  } else {
    Serial.println("[WIFI] Mode: DHCP (Dynamic IP)");
  }

  // 3. เริ่มต้นเชื่อมต่อ Wi-Fi บ้านก่อนในโหมด STA (หากเคยตั้งค่าไว้)
  if (staSsid.length() > 0) {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false); // ปิดโหมดหลับของ Wi-Fi ลด Latency เหลือ 2ms ป้องกันเสียงกระตุก!
    WiFi.begin(staSsid.c_str(), staPass.c_str());
    Serial.printf("[WIFI] Connecting to Home Wi-Fi '%s'", staSsid.c_str());
    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry < 20) {
      delay(500);
      Serial.print(".");
      retry++;
    }
    Serial.println();
  } else {
    Serial.println("[WIFI] No saved Home Wi-Fi SSID. Starting AP Setup Mode...");
    startWifiSetupMode();
  }

  Serial.println("\n========================================================");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("  [WIFI] Connected to '%s' Successfully!\n", staSsid.c_str());
    Serial.printf("  >>> WEB APP URL: http://%s <<<\n", WiFi.localIP().toString().c_str());
    digitalWrite(PIN_WIFI_LED, LOW);
    isWifiSetupMode = false;
  } else {
    Serial.printf("  [WIFI] Could not connect to '%s' (Timeout) -> Opening Setup AP (SSID: %s)\n",
                  staSsid.c_str(), AP_SSID);
    startWifiSetupMode();
  }
  Serial.println("========================================================\n");

  // ผูก WebSocket Handler
  ws.onEvent(onWebSocketEvent);
  server.addHandler(&ws);

  // ให้บริการหน้าเว็บ: หากเรียกจาก AP IP (192.168.4.1) ให้แสดงหน้าตั้งค่ากล่องลิ้ง (Hardware Setup)
  // หากเรียกผ่าน LAN / DDNS ให้แสดงหน้าควบคุมวิทยุ (Console)
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String host = request->host();
    AsyncWebServerResponse *response;
    if (host.indexOf("192.168.4.1") >= 0) {
      response = request->beginResponse_P(200, "text/html", SETUP_HTML);
    } else {
      response = request->beginResponse_P(200, "text/html", INDEX_HTML);
    }
    response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    response->addHeader("Pragma", "no-cache");
    response->addHeader("Expires", "0");
    request->send(response);
  });

  server.on("/setup", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse_P(200, "text/html", SETUP_HTML);
    response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    request->send(response);
  });

  server.on("/console", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse_P(200, "text/html", INDEX_HTML);
    response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    request->send(response);
  });

  // Captive Portal Redirect Endpoints สำหรับ Android / iOS / Windows
  auto captiveRedirect = [](AsyncWebServerRequest *request) {
    request->redirect("http://192.168.4.1/");
  };
  server.on("/generate_204", HTTP_GET, captiveRedirect);
  server.on("/gen_204", HTTP_GET, captiveRedirect);
  server.on("/hotspot-detect.html", HTTP_GET, captiveRedirect);
  server.on("/ncsi.txt", HTTP_GET, captiveRedirect);
  server.on("/connecttest.txt", HTTP_GET, captiveRedirect);
  server.on("/redirect", HTTP_GET, captiveRedirect);

  // ========================================================================
  // 9. WEB OTA FIRMWARE UPDATE HANDLERS (/update)
  // ========================================================================
  server.on("/update", HTTP_GET, [](AsyncWebServerRequest *request) {
    const char* otaHtml = R"rawliteral(<!DOCTYPE html>
<html lang="th">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>KCLINK RSC-1 - Firmware OTA Update</title>
  <style>
    body { background: #080c14; color: #f1f5f9; font-family: -apple-system, BlinkMacSystemFont, sans-serif; display: flex; justify-content: center; align-items: center; min-height: 100vh; margin: 0; padding: 15px; box-sizing: border-box; }
    .card { background: #0f172a; border: 1px solid #1e293b; border-radius: 16px; padding: 26px 20px; max-width: 440px; width: 100%; box-shadow: 0 10px 30px rgba(0,0,0,0.85); text-align: center; }
    h2 { margin: 0 0 6px; color: #38bdf8; font-size: 20px; font-weight: 900; }
    p { color: #94a3b8; font-size: 12px; margin: 0 0 20px; line-height: 1.5; }
    .file-box { border: 2px dashed #334155; border-radius: 12px; padding: 24px 15px; cursor: pointer; margin-bottom: 18px; transition: all 0.2s; background: #060911; display: block; }
    .file-box:hover { border-color: #38bdf8; background: #090e1a; }
    input[type="file"] { display: none; }
    .btn-upload { background: linear-gradient(135deg, #2563eb, #1d4ed8); border: none; color: #fff; font-weight: 800; padding: 12px 24px; border-radius: 10px; font-size: 14px; width: 100%; cursor: pointer; transition: 0.2s; box-shadow: 0 4px 14px rgba(37,99,235,0.4); }
    .btn-upload:disabled { opacity: 0.4; cursor: not-allowed; box-shadow: none; }
    .prog-wrap { background: #1e293b; border-radius: 8px; height: 12px; width: 100%; overflow: hidden; margin: 15px 0 8px; display: none; }
    .prog-bar { background: linear-gradient(90deg, #38bdf8, #10b981); height: 100%; width: 0%; transition: width 0.1s; }
    .status-txt { font-size: 12px; color: #38bdf8; min-height: 18px; font-weight: 600; margin-bottom: 12px; }
    .back-link { display: inline-block; margin-top: 18px; color: #64748b; font-size: 12px; text-decoration: none; transition: 0.2s; }
    .back-link:hover { color: #38bdf8; }
  </style>
</head>
<body>
  <div class="card">
    <h2>⚡ KCLINK Web OTA Update</h2>
    <p>อัปเกรดเฟิร์มแวร์ ESP32-S3 ผ่าน Wi-Fi โดยตรง<br>เลือกไฟล์คอมไพล์ <code>.bin</code> เพื่อเริ่มต้น</p>
    
    <form id="upload-form">
      <label class="file-box" for="firmware-file">
        <div style="font-size: 36px; margin-bottom: 6px;">📦</div>
        <div id="file-name" style="font-size: 13px; font-weight: 700; color: #cbd5e1;">คลิกเลือกไฟล์เฟิร์มแวร์ .bin</div>
        <div style="font-size: 11px; color: #64748b; margin-top: 4px;">รองรับเฉพาะไฟล์ .bin ที่คอมไพล์แล้ว</div>
      </label>
      <input type="file" id="firmware-file" name="update" accept=".bin" onchange="onFileSelected(this)">
      
      <div class="prog-wrap" id="prog-wrap">
        <div class="prog-bar" id="prog-bar"></div>
      </div>
      <div class="status-txt" id="status-txt"></div>

      <button type="submit" id="btn-submit" class="btn-upload" disabled>เริ่มอัปเดตเฟิร์มแวร์</button>
    </form>
    <a href="/" class="back-link">← กลับหน้าควบคุมวิทยุ (Console)</a>
  </div>

  <script>
    function onFileSelected(input) {
      if (input.files && input.files[0]) {
        const f = input.files[0];
        document.getElementById("file-name").innerText = "✓ " + f.name + " (" + (f.size / 1024).toFixed(1) + " KB)";
        document.getElementById("file-name").style.color = "#34d399";
        document.getElementById("btn-submit").disabled = false;
      }
    }

    document.getElementById("upload-form").addEventListener("submit", function(e) {
      e.preventDefault();
      const fileInput = document.getElementById("firmware-file");
      if (!fileInput.files || !fileInput.files[0]) return;

      const file = fileInput.files[0];
      const btn = document.getElementById("btn-submit");
      const progWrap = document.getElementById("prog-wrap");
      const progBar = document.getElementById("prog-bar");
      const statusTxt = document.getElementById("status-txt");

      btn.disabled = true;
      progWrap.style.display = "block";
      statusTxt.innerText = "กำลังอัปโหลดไฟล์เฟิร์มแวร์... กรุณาอย่าปิดหน้านี้";

      const xhr = new XMLHttpRequest();
      xhr.open("POST", "/update", true);

      xhr.upload.onprogress = function(evt) {
        if (evt.lengthComputable) {
          const percent = Math.round((evt.loaded / evt.total) * 100);
          progBar.style.width = percent + "%";
          statusTxt.innerText = "กำลังเขียน Flash: " + percent + "%";
        }
      };

      xhr.onload = function() {
        if (xhr.status === 200) {
          progBar.style.width = "100%";
          statusTxt.style.color = "#34d399";
          statusTxt.innerHTML = "✓ อัปเดตสำเร็จ 100%! กล่องกำลังรีบูตใหม่ (10 วินาที)...";
          setTimeout(() => { window.location.href = "/"; }, 10000);
        } else {
          statusTxt.style.color = "#ef4444";
          statusTxt.innerText = "❌ เกิดข้อผิดพลาด: " + xhr.responseText;
          btn.disabled = false;
        }
      };

      xhr.onerror = function() {
        statusTxt.style.color = "#ef4444";
        statusTxt.innerText = "❌ การเชื่อมต่อขัดข้องระหว่างอัปเดต";
        btn.disabled = false;
      };

      const formData = new FormData();
      formData.append("update", file);
      xhr.send(formData);
    });
  </script>
</body>
</html>)rawliteral";
    request->send(200, "text/html", otaHtml);
  });

  server.on("/update", HTTP_POST, 
    [](AsyncWebServerRequest *request) {
      bool shouldReboot = !Update.hasError();
      AsyncWebServerResponse *response = request->beginResponse(
        shouldReboot ? 200 : 500, 
        "text/plain", 
        shouldReboot ? "OK" : "UPDATE FAILED"
      );
      response->addHeader("Connection", "close");
      request->send(response);
      if (shouldReboot) {
        Serial.println("[OTA] Update Success! Rebooting ESP32-S3 in 1.5 seconds...");
        delay(100);
        xTaskCreate([](void*){
          vTaskDelay(pdMS_TO_TICKS(1500));
          ESP.restart();
        }, "ota_reboot", 2048, NULL, 5, NULL);
      }
    },
    [](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final) {
      if (!index) {
        Serial.printf("[OTA] Update Started: %s\n", filename.c_str());
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
          Update.printError(Serial);
        }
      }

      if (!Update.hasError()) {
        if (Update.write(data, len) != len) {
          Update.printError(Serial);
        }
      }

      if (final) {
        if (Update.end(true)) {
          Serial.printf("[OTA] Update Finished: %u bytes written successfully.\n", index + len);
        } else {
          Update.printError(Serial);
        }
      }
    }
  );

  // ========================================================================
  // 9.5 STATUS & CONNECTED USERS QUERY APIS (/api/status, /api/users)
  // ========================================================================
  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["status"] = "OK";
    doc["model"] = "KCLINK RSC-1";
    doc["ip"] = WiFi.localIP().toString();
    doc["wifi_ssid"] = (WiFi.status() == WL_CONNECTED) ? (WiFi.SSID().length() ? WiFi.SSID() : staSsid) : staSsid;
    doc["wifi_connected"] = (WiFi.status() == WL_CONNECTED);
    doc["wifi_rssi"] = (WiFi.status() == WL_CONNECTED) ? (int)WiFi.RSSI() : -100;
    doc["state"] = (currentState == STATE_APP_TX) ? "APP_TX" : 
                   (currentState == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE";
    doc["active_user"] = activeUser;
    doc["audio_rms"] = (uint16_t)latestAudioRms;
    doc["audio_peak"] = (int16_t)latestAudioPeak;
    doc["vox_thresh"] = (uint16_t)voxThreshold;
    doc["vox_active"] = (bool)latestVoxActive;
    doc["energy_l"] = (uint32_t)latestEnergyL;
    doc["energy_r"] = (uint32_t)latestEnergyR;
    doc["active_ch"] = (int)latestActiveChannel;
    doc["mem_ch"] = activeMemCh;
    doc["mem_idx"] = activeMemIdx;
    doc["mem_freq"] = activeMemFreq;
    doc["mem_power"] = activeMemPower;
    doc["usb_attached"] = (bool)usbDeviceAttached;
    doc["cam_frames"] = (uint32_t)camFrameCount;
    doc["cam_width"] = (uint32_t)currentCamWidth;
    doc["cam_height"] = (uint32_t)currentCamHeight;
    String res;
    serializeJson(doc, res);
    AsyncWebServerResponse *resp = request->beginResponse(200, "application/json", res);
    resp->addHeader("Access-Control-Allow-Origin", "*");
    request->send(resp);
  });

  server.on("/api/users", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    JsonArray arr = doc["users"].to<JsonArray>();
    std::vector<String> seen;
    for (auto it = connectedUsers.begin(); it != connectedUsers.end(); ) {
      AsyncWebSocketClient* c = ws.client(it->first);
      if (!c || c->status() != WS_CONNECTED) {
        clientLastSeenMs.erase(it->first);
        diagSubscribers.erase(it->first);
        it = connectedUsers.erase(it);
      } else {
        String u = it->second;
        u.trim();
        if (u.length() > 0) {
          bool dup = false;
          for (const auto& s : seen) {
            if (s.equalsIgnoreCase(u)) { dup = true; break; }
          }
          if (!dup) {
            seen.push_back(u);
            arr.add(u);
          }
        }
        ++it;
      }
    }
    String res;
    serializeJson(doc, res);
    request->send(200, "application/json", res);
  });

  // ========================================================================
  // 10. NETWORK CONFIGURATION APIS & CAPTIVE SETUP PORTAL (/setup)
  // ========================================================================
  // 10.1 ดึงการตั้งค่าเครือข่ายปัจจุบันในรูปแบบ JSON
  server.on("/api/network", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["ssid"] = staSsid;
    doc["use_static"] = useStaticIP;
    doc["static_ip"] = staticIPStr;
    doc["gateway"] = gatewayStr;
    doc["subnet"] = subnetStr;
    doc["dns"] = dnsStr;
    doc["current_ip"] = WiFi.localIP().toString();
    doc["ap_ip"] = WiFi.softAPIP().toString();
    doc["connected"] = (!isWifiSetupMode && WiFi.status() == WL_CONNECTED);
    doc["rssi"] = (WiFi.status() == WL_CONNECTED) ? (int)WiFi.RSSI() : -100;
    if (isWifiSetupMode || request->host().indexOf("192.168.4.1") >= 0) {
      doc["sec_code"] = securityCode;
    }
    String res;
    serializeJson(doc, res);
    request->send(200, "application/json", res);
  });

  // 10.2 บันทึกการตั้งค่า Wi-Fi และ Fix IP ลง NVS พร้อมสั่งรีสตาร์ตกล่อง
  server.on("/api/network", HTTP_POST, [](AsyncWebServerRequest *request) {
    String ssid = staSsid;
    String pass = "";
    bool useStatic = useStaticIP;
    String ip = staticIPStr;
    String gw = gatewayStr;
    String sn = subnetStr;
    String dns = dnsStr;

    if (request->hasParam("ssid", true)) {
      ssid = request->getParam("ssid", true)->value();
    }
    if (request->hasParam("pass", true)) {
      pass = request->getParam("pass", true)->value();
    }
    if (request->hasParam("use_static", true)) {
      String val = request->getParam("use_static", true)->value();
      useStatic = (val == "1" || val == "true" || val == "on");
    } else {
      useStatic = false;
    }
    if (request->hasParam("static_ip", true)) {
      ip = request->getParam("static_ip", true)->value();
    }
    if (request->hasParam("gateway", true)) {
      gw = request->getParam("gateway", true)->value();
    }
    if (request->hasParam("subnet", true)) {
      sn = request->getParam("subnet", true)->value();
    }
    if (request->hasParam("dns", true)) {
      dns = request->getParam("dns", true)->value();
    }

    saveNetworkConfig(ssid, pass, useStatic, ip, gw, sn, dns);
    if ((isWifiSetupMode || request->host().indexOf("192.168.4.1") >= 0) && request->hasParam("sec_code", true)) {
      String newSec = sanitizeSecurityCode(request->getParam("sec_code", true)->value());
      securityCode = newSec;
      prefs.begin("kclink", false);
      prefs.putString("sec_code", securityCode);
      prefs.end();
      Serial.printf("[CONFIG] Security Code updated (len=%d)\n", securityCode.length());
    }
    staSsid = ssid;
    if (pass.length() > 0) staPass = pass;
    useStaticIP = useStatic;
    staticIPStr = ip;
    gatewayStr = gw;
    subnetStr = sn;
    dnsStr = dns;

    request->send(200, "application/json", "{\"status\":\"ok\",\"message\":\"Saved! Rebooting in 2s...\"}");

    Serial.println("[CONFIG] Network updated. Restarting ESP32-S3 in 2 seconds...");
    xTaskCreate([](void*){
      vTaskDelay(pdMS_TO_TICKS(2000));
      ESP.restart();
    }, "net_reboot", 2048, NULL, 5, NULL);
  });

  // 10.2.5 คืนค่าโรงงาน (Factory Reset): ล้างค่า NVS ทั้งหมดและรีบูตเข้าโหมด AP setup
  server.on("/api/factory-reset", HTTP_POST, [](AsyncWebServerRequest *request) {
    String reqSec = "";
    if (request->hasParam("sec_code", true)) {
      reqSec = sanitizeSecurityCode(request->getParam("sec_code", true)->value());
    }
    if (securityCode.length() > 0 && reqSec != securityCode) {
      AsyncWebServerResponse *errRes = request->beginResponse(403, "application/json", "{\"status\":\"error\",\"message\":\"รหัสความปลอดภัยไม่ถูกต้อง\"}");
      errRes->addHeader("Access-Control-Allow-Origin", "*");
      request->send(errRes);
      return;
    }

    const char* namespaces[] = {"kclink", "kclink_tone", "kclink_ddns", "kclink_memch", "kclink_cam"};
    for (const char* ns : namespaces) {
      prefs.begin(ns, false);
      prefs.clear();
      prefs.end();
    }
    Serial.println("[FACTORY RESET] All NVS namespaces cleared. Rebooting in 1.5s...");

    AsyncWebServerResponse *res = request->beginResponse(200, "application/json", "{\"status\":\"ok\",\"message\":\"Factory reset complete\"}");
    res->addHeader("Access-Control-Allow-Origin", "*");
    request->send(res);

    xTaskCreate([](void*){
      vTaskDelay(pdMS_TO_TICKS(1500));
      ESP.restart();
    }, "factory_reboot", 2048, NULL, 5, NULL);
  });

  // 10.3 สแกนค้นหาสัญญาณ Wi-Fi 2.4GHz บริเวณรอบข้าง
  server.on("/api/wifi/scan", HTTP_GET, [](AsyncWebServerRequest *request) {
    int n = WiFi.scanComplete();
    if (n == -2) {
      WiFi.scanNetworks(true);
      request->send(200, "application/json", "{\"status\":\"scanning\",\"networks\":[]}");
    } else if (n == -1) {
      request->send(200, "application/json", "{\"status\":\"scanning\",\"networks\":[]}");
    } else {
      JsonDocument doc;
      JsonArray arr = doc["networks"].to<JsonArray>();
      for (int i = 0; i < n; ++i) {
        JsonObject obj = arr.add<JsonObject>();
        obj["ssid"] = WiFi.SSID(i);
        obj["rssi"] = WiFi.RSSI(i);
        obj["auth"] = (WiFi.encryptionType(i) != WIFI_AUTH_OPEN);
      }
      WiFi.scanDelete();
      WiFi.scanNetworks(true);
      String res;
      serializeJson(doc, res);
      request->send(200, "application/json", res);
    }
  });

  // 10.4 หน้าเว็บตั้งค่าฮาร์ดแวร์แบบสแตนด์อโลน (สำหรับเชื่อมต่อผ่าน AP KCLINK RSC-1 ที่ http://192.168.4.1/setup)
  server.on("/setup", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", SETUP_HTML);
  });

  // ========================================================================
  // 11. ON-DEMAND CAMERA POWER, LIVE FRAME (/capture), ROI LOCK & TUNE APIS
  // ========================================================================
  // 11.1 สั่งเปิด/ปิดไฟกล้องตามปุ่ม "แสดงจอจริง" บนแอปพลิเคชัน Android
  server.on("/api/cam/power", HTTP_GET, [](AsyncWebServerRequest *request) {
    bool turnOn = false;
    if (request->hasParam("on")) {
      String val = request->getParam("on")->value();
      turnOn = (val == "1" || val == "true" || val == "on");
    }
    setCameraPowerState(turnOn);
    AsyncWebServerResponse *res = request->beginResponse(
      200, "application/json",
      String("{\"status\":\"ok\",\"cam_power\":") + (cameraPoweredOn ? "true" : "false") + "}"
    );
    res->addHeader("Access-Control-Allow-Origin", "*");
    request->send(res);
  });

  // 11.2 สั่งกดปุ่ม UP / DOWN เลื่อนช่อง Memory ของวิทยุสื่อสาร
  server.on("/api/tune", HTTP_GET, [](AsyncWebServerRequest *request) {
    String dir = "UP";
    if (request->hasParam("dir")) {
      dir = request->getParam("dir")->value();
      dir.toUpperCase();
    }
    int reqIdx = -1;
    String reqCh = "";
    String reqFreq = "";
    String reqPwr = "";
    if (request->hasParam("idx")) reqIdx = request->getParam("idx")->value().toInt();
    if (request->hasParam("ch")) reqCh = request->getParam("ch")->value();
    if (request->hasParam("freq")) reqFreq = request->getParam("freq")->value();
    if (request->hasParam("power")) reqPwr = request->getParam("power")->value();

    handleTuneStep(dir, reqIdx, reqCh, reqFreq, reqPwr);

    AsyncWebServerResponse *res = request->beginResponse(
      200, "application/json",
      String("{\"status\":\"ok\",\"dir\":\"") + dir + "\",\"idx\":" + String(activeMemIdx) + ",\"ch\":\"" + activeMemCh + "\",\"freq\":\"" + activeMemFreq + "\",\"power\":\"" + activeMemPower + "\"}"
    );
    res->addHeader("Access-Control-Allow-Origin", "*");
    request->send(res);
  });

  // 11.3 อ่าน/บันทึกตำแหน่งกรอบสีเขียวที่ล็อกไว้ (Locked ROI Coordinates) และตำแหน่งกล่องตรวจจับเลขช่อง (Channel ROI)
  server.on("/api/roi", HTTP_ANY, [](AsyncWebServerRequest *request) {
    if (request->method() == HTTP_POST || request->hasParam("w")) {
      int nx = request->hasParam("x") ? request->getParam("x")->value().toInt() : roiX;
      int ny = request->hasParam("y") ? request->getParam("y")->value().toInt() : roiY;
      int nw = request->hasParam("w") ? request->getParam("w")->value().toInt() : roiW;
      int nh = request->hasParam("h") ? request->getParam("h")->value().toInt() : roiH;
      bool nlock = request->hasParam("locked") ? (request->getParam("locked")->value().toInt() != 0) : true;
      saveCameraRoiConfig(nx, ny, nw, nh, nlock);
    }
    if (request->hasParam("ch_rx") || request->hasParam("ch_rw")) {
      int nrx = request->hasParam("ch_rx") ? request->getParam("ch_rx")->value().toInt() : chRoiRx;
      int nry = request->hasParam("ch_ry") ? request->getParam("ch_ry")->value().toInt() : chRoiRy;
      int nrw = request->hasParam("ch_rw") ? request->getParam("ch_rw")->value().toInt() : chRoiRw;
      int nrh = request->hasParam("ch_rh") ? request->getParam("ch_rh")->value().toInt() : chRoiRh;
      String nval = request->hasParam("ch_val") ? request->getParam("ch_val")->value() : chVal;
      saveCameraChannelRoiConfig(nrx, nry, nrw, nrh, nval);
    }
    JsonDocument doc;
    doc["x"] = roiX;
    doc["y"] = roiY;
    doc["w"] = roiW;
    doc["h"] = roiH;
    doc["locked"] = roiLocked;
    doc["ch_rx"] = chRoiRx;
    doc["ch_ry"] = chRoiRy;
    doc["ch_rw"] = chRoiRw;
    doc["ch_rh"] = chRoiRh;
    doc["ch_val"] = chVal;
    String json;
    serializeJson(doc, json);
    AsyncWebServerResponse *res = request->beginResponse(200, "application/json", json);
    res->addHeader("Access-Control-Allow-Origin", "*");
    request->send(res);
  });

  // 11.4 ดึงเฟรมภาพ JPEG สดจากกล้อง USB UVC เฉพาะขณะเปิดโหมด "แสดงจอจริง" หรือหน้าตั้งค่ากรอบ
  server.on("/capture", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (!usbDeviceAttached) {
      AsyncWebServerResponse *errRes = request->beginResponse(503, "text/plain", "Camera not attached");
      errRes->addHeader("Access-Control-Allow-Origin", "*");
      errRes->addHeader("Cache-Control", "no-store");
      request->send(errRes);
      return;
    }
    if (!cameraPoweredOn) {
      setCameraPowerState(true);
    }
    lastCamActiveMs = millis();

    size_t sendLen = 0;
    uint8_t *targetServeBuf = nullptr;
    if (frameMutex && xSemaphoreTake(frameMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
      if (latestFrameSize > 0 && latestFrameBuffer != nullptr) {
        serveBufSelect = (serveBufSelect == 0) ? 1 : 0;
        targetServeBuf = (serveBufSelect == 0) ? serveFrameBufferA : serveFrameBufferB;
        if (targetServeBuf != nullptr) {
          memcpy(targetServeBuf, latestFrameBuffer, latestFrameSize);
          sendLen = latestFrameSize;
        }
      }
      xSemaphoreGive(frameMutex);
    }

    if (sendLen == 0 || targetServeBuf == nullptr) {
      AsyncWebServerResponse *errRes = request->beginResponse(503, "text/plain", "Camera warming up or not attached");
      errRes->addHeader("Access-Control-Allow-Origin", "*");
      request->send(errRes);
      return;
    }

    AsyncWebServerResponse *response = request->beginResponse_P(200, "image/jpeg", targetServeBuf, sendLen);
    response->addHeader("Access-Control-Allow-Origin", "*");
    response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    request->send(response);
  });

  // 12. No-IP DDNS: หน้าตั้งค่า /ddns และ API /api/ddns
  loadDdnsConfig();
  xTaskCreate(ddnsTask, "ddnsTask", 10240, NULL, 1, NULL);

  server.on("/api/ddns", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["provider"] = ddnsProvider;
    JsonObject noipObj = doc["noip"].to<JsonObject>();
    noipObj["host"] = noipHost;
    noipObj["user"] = noipUser;
    noipObj["pass"] = noipPass;
    noipObj["enabled"] = noipEnabled;
    noipObj["last_ip"] = noipLastIp;
    noipObj["status"] = noipStatus;
    JsonObject duckObj = doc["duckdns"].to<JsonObject>();
    duckObj["host"] = duckHost;
    duckObj["token"] = duckToken;
    duckObj["enabled"] = duckEnabled;
    duckObj["last_ip"] = duckLastIp;
    duckObj["status"] = duckStatus;
    String res; serializeJson(doc, res);
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", res);
    r->addHeader("Access-Control-Allow-Origin", "*");
    r->addHeader("Cache-Control", "no-store");
    request->send(r);
  });
  server.on("/api/ddns", HTTP_POST, [](AsyncWebServerRequest *request) {
    auto p = [&](const char* n) { return request->hasParam(n, true) ? request->getParam(n, true)->value() : String(""); };
    String on = p("enabled");
    saveDdnsConfig(p("provider"), p("host"), p("user"), p("pass"), (on == "1" || on == "on" || on == "true"));
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", "{\"status\":\"ok\"}");
    r->addHeader("Access-Control-Allow-Origin", "*");
    request->send(r);
  });

  // 13. Memory Channels Config & Active Channel
  loadMemChannelsConfig();

  server.on("/api/memory_channels/active", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["idx"] = activeMemIdx;
    doc["ch"] = activeMemCh;
    doc["freq"] = activeMemFreq;
    doc["power"] = activeMemPower;
    String out;
    serializeJson(doc, out);
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", out);
    r->addHeader("Access-Control-Allow-Origin", "*");
    r->addHeader("Cache-Control", "no-store");
    request->send(r);
  });

  server.on("/api/memory_channels/active", HTTP_POST, [](AsyncWebServerRequest *request) {
    int reqIdx = activeMemIdx;
    String reqCh = activeMemCh;
    String reqFreq = activeMemFreq;
    String reqPwr = activeMemPower;

    if (request->hasParam("idx", true)) reqIdx = request->getParam("idx", true)->value().toInt();
    else if (request->hasParam("idx")) reqIdx = request->getParam("idx")->value().toInt();

    if (request->hasParam("ch", true)) reqCh = request->getParam("ch", true)->value();
    else if (request->hasParam("ch")) reqCh = request->getParam("ch")->value();

    if (request->hasParam("freq", true)) reqFreq = request->getParam("freq", true)->value();
    else if (request->hasParam("freq")) reqFreq = request->getParam("freq")->value();

    if (request->hasParam("power", true)) reqPwr = request->getParam("power", true)->value();
    else if (request->hasParam("power")) reqPwr = request->getParam("power")->value();

    if (reqCh.length() > 0) {
      saveActiveChannelState(reqIdx, reqCh, reqFreq, reqPwr, true);
    }

    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", "{\"status\":\"ok\"}");
    r->addHeader("Access-Control-Allow-Origin", "*");
    request->send(r);
  });

  server.on("/api/memory_channels", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", memChannelsJson);
    r->addHeader("Access-Control-Allow-Origin", "*");
    r->addHeader("Cache-Control", "no-store");
    request->send(r);
  });
  server.on("/api/memory_channels", HTTP_POST, [](AsyncWebServerRequest *request) {
    String newCh = "";
    if (request->hasParam("channels", true)) {
      newCh = request->getParam("channels", true)->value();
    } else if (request->hasParam("channels")) {
      newCh = request->getParam("channels")->value();
    }
    if (newCh.length() > 0) {
      saveMemChannelsConfig(newCh);
      String bc = String("{\"type\":\"MEMORY_CHANNELS_UPDATED\",\"channels\":") + memChannelsJson + "}";
      ws.textAll(bc);
    }
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", "{\"status\":\"ok\"}");
    r->addHeader("Access-Control-Allow-Origin", "*");
    request->send(r);
  });

  // 14. Audio Tone Config (/api/audio_tone)
  loadAudioToneConfig();
  server.on("/api/audio_tone", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["status"] = "ok";
    doc["rx_preset"] = rxPreset;
    doc["rx_bass"] = rxBassDb;
    doc["rx_mid"] = rxMidDb;
    doc["rx_treble"] = rxTrebleDb;
    doc["tx_preset"] = txPreset;
    doc["tx_bass"] = txBassDb;
    doc["tx_mid"] = txMidDb;
    doc["tx_treble"] = txTrebleDb;
    doc["tx_limiter"] = txLimiterEnabled;
    String out;
    serializeJson(doc, out);
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", out);
    r->addHeader("Access-Control-Allow-Origin", "*");
    r->addHeader("Cache-Control", "no-store");
    request->send(r);
  });
  server.on("/api/audio_tone", HTTP_POST, [](AsyncWebServerRequest *request) {
    auto p = [&](const char* n) { return request->hasParam(n, true) ? request->getParam(n, true)->value() : (request->hasParam(n) ? request->getParam(n)->value() : String("")); };
    String r_pre = p("rx_preset"); if (r_pre.length()) rxPreset = r_pre;
    String r_b = p("rx_bass"); if (r_b.length()) rxBassDb = r_b.toInt();
    String r_m = p("rx_mid"); if (r_m.length()) rxMidDb = r_m.toInt();
    String r_t = p("rx_treble"); if (r_t.length()) rxTrebleDb = r_t.toInt();
    String t_pre = p("tx_preset"); if (t_pre.length()) txPreset = t_pre;
    String t_b = p("tx_bass"); if (t_b.length()) txBassDb = t_b.toInt();
    String t_m = p("tx_mid"); if (t_m.length()) txMidDb = t_m.toInt();
    String t_t = p("tx_treble"); if (t_t.length()) txTrebleDb = t_t.toInt();
    String t_lm = p("tx_limiter"); if (t_lm.length()) txLimiterEnabled = (t_lm == "1" || t_lm == "true" || t_lm == "on");
    saveAudioToneConfig();
    broadcastAudioToneConfig();
    AsyncWebServerResponse *r = request->beginResponse(200, "application/json", "{\"status\":\"ok\"}");
    r->addHeader("Access-Control-Allow-Origin", "*");
    request->send(r);
  });
  server.begin();
  digitalWrite(PIN_READY_LED, HIGH);
  Serial.println("[HTTP] Web Server Started. Open browser and connect to Gateway IP!\n");
  Serial.println("[SYSTEM] ESP32-S3 System Fully Booted & Ready (GPIO 40 LED ON)!\n");
}

void loop() {
  unsigned long now = millis();

  // 1. ตรวจสอบปุ่มสวิทช์ตั้งค่า Wi-Fi (GPIO 15 ช็อตลง GND ค้าง 10 วินาที)
  if (digitalRead(PIN_WIFI_BTN) == LOW) {
    if (btnPressStartMs == 0) {
      btnPressStartMs = now;
      Serial.println("[BTN] Wi-Fi button pressed... hold 10s to start AP 'KCLINK'");
    } else if (now - btnPressStartMs >= 10000UL) {
      if (!isWifiSetupMode) {
        Serial.println("[BTN] 10s Hold detected! Entering Wi-Fi Setup Mode (SSID: KCLINK, Open)...");
        startWifiSetupMode();
      }
    }
  } else {
    btnPressStartMs = 0;
  }

  // 2. ควบคุมไฟ LED สีฟ้า (GPIO 16) กระพริบ ติด-ดับ สลับกันเมื่ออยู่ในโหมดตั้งค่า Wi-Fi
  if (isWifiSetupMode) {
    dnsServer.processNextRequest();
    if (now - lastLedBlinkMs >= 350) {
      lastLedBlinkMs = now;
      ledBlinkState = !ledBlinkState;
      digitalWrite(PIN_WIFI_LED, ledBlinkState ? HIGH : LOW);
    }
  } else {
    digitalWrite(PIN_WIFI_LED, LOW);
  }

  // ทำความสะอาดการเชื่อมต่อ WebSocket ที่ขาดการติดต่อ
  ws.cleanupClients();
  if (ws.count() == 0) {
    if (!connectedUsers.empty()) {
      connectedUsers.clear();
      broadcastUserList();
    }
    diagSubscribers.clear();
    clientLastSeenMs.clear();
  }

  // ระบบตรวจสอบสถานะ Client Socket: ทำความสะอาดเฉพาะ Client ที่ Socket ถูกปิดจริง ๆ เท่านั้น (ไม่ตัด Socket ที่ยังเชื่อมต่ออยู่)
  static unsigned long lastClientWatchdogMs = 0;
  if (now - lastClientWatchdogMs >= 2000) {
    lastClientWatchdogMs = now;
    std::vector<uint32_t> deadClients;
    for (auto const& pair : connectedUsers) {
      uint32_t cid = pair.first;
      AsyncWebSocketClient* c = ws.client(cid);
      if (!c || c->status() != WS_CONNECTED) {
        deadClients.push_back(cid);
      }
    }
    if (!deadClients.empty()) {
      for (uint32_t cid : deadClients) {
        String deadUser = connectedUsers[cid];
        Serial.printf("[WATCHDOG] Cleaning disconnected client '%s' (#%u)\n", deadUser.c_str(), cid);
        if (activeUser == deadUser) {
          releaseTransmit(deadUser);
        }
        connectedUsers.erase(cid);
        clientLastSeenMs.erase(cid);
        diagSubscribers.erase(cid);
      }
      broadcastUserList();
    }
  }

  // ระบบตัดคีย์อัตโนมัติ (TOT: Time-Out Timer) เมื่อผู้ใช้งานกด PTT ส่งเสียงเกินเวลาที่ตั้งไว้
  if (pttTotSeconds > 0 && currentState == STATE_APP_TX && activeTxStartMs > 0) {
    if (now - activeTxStartMs >= (unsigned long)pttTotSeconds * 1000UL) {
      String timedOutUser = activeUser;
      Serial.printf("[TOT] Time-Out Timer (%us) reached for user '%s'! Cutting PTT.\n", pttTotSeconds, timedOutUser.c_str());
      if (releaseTransmit(timedOutUser)) {
        broadcastUserList();
        JsonDocument totDoc;
        totDoc["type"] = "TOT_TIMEOUT";
        totDoc["user"] = timedOutUser;
        totDoc["tot_sec"] = pttTotSeconds;
        String totOut;
        serializeJson(totDoc, totOut);
        ws.textAll(totOut);
      }
    }
  }

  // ส่งระดับสัญญาณเสียง AUDIO_DIAG เฉพาะเมื่อมี Client ร้องขอเปิดดูในหน้า Settings
  static unsigned long lastAudioDiagTime = 0;
  if (!diagSubscribers.empty() && (now - lastAudioDiagTime >= 70) && currentState != STATE_APP_TX && ws.count() > 0) {
    lastAudioDiagTime = now;
    char diagBuf[96];
    snprintf(diagBuf, sizeof(diagBuf),
             "{\"type\":\"AUDIO_DIAG\",\"rms\":%u,\"peak\":%u,\"thresh\":%u,\"vox\":%s}",
             (unsigned int)latestAudioRms, (unsigned int)latestAudioPeak, (unsigned int)voxThreshold, latestVoxActive ? "true" : "false");
    for (uint32_t cid : diagSubscribers) {
      AsyncWebSocketClient* c = ws.client(cid);
      if (c && c->status() == WS_CONNECTED && (c->canSend() || c->queueLen() < 4)) {
        c->text(diagBuf);
      }
    }
  }

  // ระบบตัดไฟกล้องอัตโนมัติ (Hardware Safety Auto-Shutoff) หากเปิดค้างเกินเวลาโดยไม่มีการเรียกดูหรือกดปุ่ม UP/DOWN
  if (cameraPoweredOn && (now - lastCamActiveMs > CAM_AUTO_OFF_TIMEOUT_MS)) {
    Serial.println("[CAM-WATCHDOG] Auto-shutoff triggered -> Suspending camera to prevent heat!");
    setCameraPowerState(false);
  }

  static unsigned long lastLog = 0;

  // ส่งข้อมูล Telemetry ออก Serial Monitor ทุก 5 วินาที
  if (now - lastLog >= 5000) {
    lastLog = now;
    Serial.printf("[STATUS] Clients: %u | State: %s | Active: %s | Audio RMS: %u (Thresh: %u) | Heap: %u KB\n",
                  ws.count(),
                  (currentState == STATE_APP_TX) ? "APP_TX" : 
                  (currentState == STATE_RADIO_RX) ? "RADIO_RX" : "IDLE",
                  activeUser.isEmpty() ? "None" : activeUser.c_str(),
                  currentAudioLevel,
                  voxThreshold,
                  ESP.getFreeHeap() / 1024);
  }

  vTaskDelay(pdMS_TO_TICKS(50));
}
