/*
 ============================================================================
  โปรเจกต์: POC-LINK V2 - USB UVC Camera Live Stream & Diagnostics Test
  เป้าหมาย: ทดสอบการทำงานของโมดูลกล้อง Mini USB Type-C (UVC 720P) บน ESP32-S3
  บอร์ดประมวลผล: ESP32-S3-DevKitC-1 N16R8 (Flash 16MB / PSRAM 8MB)
 ============================================================================

  วิธีตั้งค่าในโปรแกรม Arduino IDE:
  1. Tools (เครื่องมือ):
     - Board: "ESP32S3 Dev Module"
     - USB Mode: "Hardware CDC and JTAG"  <--- **สำคัญมาก! ต้องเลือก Hardware CDC and JTAG (ห้ามเลือก TinyUSB)**
     - USB CDC On Boot: "Disabled"        <--- **สำคัญมาก! ต้องเป็น Disabled**
     - PSRAM: "OPI PSRAM"                 <--- **สำคัญมาก!**
     - Flash Size: "16MB (128Mb)"
     - Partition Scheme: "16M Flash (3MB APP/9.9MB FATFS)" หรือ Default 4MB
     - Upload Speed: "921600"
 ============================================================================
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include "USB_STREAM.h"

// ฟังก์ชันปลดปล่อย USB PHY หาก TinyUSB หรือเฟิร์มแวร์เดิมจับจองไว้
extern "C" esp_err_t __attribute__((weak)) deinit_usb_hal(void);

// -----------------------------------------------------------------------------
// 1. การตั้งค่าการเชื่อมต่อ Wi-Fi
// -----------------------------------------------------------------------------
const char* STA_SSID = "IT-HOME6_2G";          // Wi-Fi บ้านของคุณ
const char* STA_PASS = "famefresh11223344";

const char* AP_SSID  = "KCLINK-CAM-TEST";      // Wi-Fi AP สำรอง
const char* AP_PASS  = "12345678";

WebServer server(80);                  // เว็บเซิร์ฟเวอร์หลัก (พอร์ต 80 เท่านั้น)

// -----------------------------------------------------------------------------
// 2. การจัดการ Buffer และตัวแปรกล้อง UVC (ใน PSRAM)
// -----------------------------------------------------------------------------
#define MAX_FRAME_BUFFER_SIZE  (250 * 1024)   // 250 KB ต่อเฟรม (สำหรับ 720P MJPEG)

static USB_STREAM *usb = nullptr;
static uint8_t *_uvcFrameBuffer = nullptr;
static uint8_t *latestFrameBuffer = nullptr;
static uint8_t *_xferBufferA = nullptr;
static uint8_t *_xferBufferB = nullptr;

static volatile size_t latestFrameSize = 0;
static volatile uint32_t currentWidth = 0;
static volatile uint32_t currentHeight = 0;
static volatile uint32_t frameCount = 0;
static volatile bool usbRunning = false;
static volatile bool usbDeviceAttached = false;
static SemaphoreHandle_t frameMutex = nullptr;

// -----------------------------------------------------------------------------
// 3. ระบบ Log Buffer เก็บประวัติข้อความแสดงบนหน้าเว็บ (Live Web Console)
// -----------------------------------------------------------------------------
#define MAX_LOGS 25
static String logBuffer[MAX_LOGS];
static int logIndex = 0;
static SemaphoreHandle_t logMutex = nullptr;

void addLog(const String &msg) {
  unsigned long sec = millis() / 1000;
  char timeBuf[16];
  snprintf(timeBuf, sizeof(timeBuf), "[%02lu:%02lu:%02lu] ", (sec / 3600) % 24, (sec / 60) % 60, sec % 60);
  String fullMsg = String(timeBuf) + msg;
  Serial.println(fullMsg);

  if (logMutex && xSemaphoreTake(logMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
    logBuffer[logIndex] = fullMsg;
    logIndex = (logIndex + 1) % MAX_LOGS;
    xSemaphoreGive(logMutex);
  }
}

// -----------------------------------------------------------------------------
// 4. Callback ดักจับสถานะ USB เสียบเข้า / ถอดออก
// -----------------------------------------------------------------------------
static void onUsbStateCallback(usb_stream_state_t state, void *arg) {
  if (state == STREAM_CONNECTED) {
    usbDeviceAttached = true;
    addLog(">>> [USB-OTG] DEVICE CONNECTED! <<<");
  } else {
    usbDeviceAttached = false;
    addLog("!!! [USB-OTG] DEVICE DISCONNECTED !!!");
  }
}

// -----------------------------------------------------------------------------
// 5. Callback ฟังก์ชันเมื่อได้รับเฟรมภาพจากกล้อง UVC
// -----------------------------------------------------------------------------
static void cameraFrameCallback(uvc_frame *frame, void *user_ptr) {
  if (!frame || !frame->data || frame->data_bytes == 0) return;

  if (xSemaphoreTake(frameMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
    if (frame->data_bytes <= MAX_FRAME_BUFFER_SIZE && latestFrameBuffer != nullptr) {
      memcpy(latestFrameBuffer, frame->data, frame->data_bytes);
      latestFrameSize = frame->data_bytes;
      currentWidth = frame->width;
      currentHeight = frame->height;
      frameCount++;

      if (frameCount == 1) {
        char buf[80];
        snprintf(buf, sizeof(buf), "*** FIRST FRAME RECEIVED! Res: %dx%d, Size: %d KB ***",
                 frame->width, frame->height, (int)(frame->data_bytes / 1024));
        addLog(buf);
      }
    }
    xSemaphoreGive(frameMutex);
  }
}

// -----------------------------------------------------------------------------
// 6. หน้าเว็บทดสอบกล้องแบบ Non-blocking Responsive UI พร้อม Live Console
// -----------------------------------------------------------------------------
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="th">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>POC-LINK V2 | USB Camera Monitor & Diagnostics</title>
  <style>
    :root {
      --bg: #0b0f19;
      --card-bg: rgba(18, 24, 38, 0.92);
      --border: rgba(56, 189, 248, 0.25);
      --accent: #38bdf8;
      --green: #22c55e;
      --amber: #f59e0b;
      --red: #ef4444;
      --text: #f1f5f9;
      --text-dim: #94a3b8;
    }
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; }
    body {
      background: radial-gradient(circle at 50% 10%, #1e293b 0%, #0b0f19 80%);
      color: var(--text);
      min-height: 100vh;
      display: flex;
      flex-direction: column;
      align-items: center;
      padding: 16px;
    }
    header {
      width: 100%;
      max-width: 920px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 12px 18px;
      margin-bottom: 14px;
      background: var(--card-bg);
      border: 1px solid var(--border);
      border-radius: 14px;
      backdrop-filter: blur(10px);
      box-shadow: 0 8px 30px rgba(0,0,0,0.5);
    }
    .brand { display: flex; align-items: center; gap: 10px; }
    .brand h1 {
      font-size: 1.15rem;
      font-weight: 700;
      background: linear-gradient(90deg, #38bdf8, #818cf8);
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
    }
    .badge {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      padding: 4px 12px;
      border-radius: 20px;
      font-size: 0.75rem;
      font-weight: 600;
      background: rgba(245, 158, 11, 0.15);
      border: 1px solid rgba(245, 158, 11, 0.3);
      color: var(--amber);
    }
    .dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: var(--amber);
      animation: pulse 1.5s infinite;
    }
    @keyframes pulse {
      0% { opacity: 0.4; transform: scale(0.9); }
      50% { opacity: 1; transform: scale(1.2); }
      100% { opacity: 0.4; transform: scale(0.9); }
    }
    .container {
      width: 100%;
      max-width: 920px;
      display: flex;
      flex-direction: column;
      gap: 14px;
    }
    .viewer-card {
      background: var(--card-bg);
      border: 1px solid var(--border);
      border-radius: 16px;
      overflow: hidden;
      box-shadow: 0 10px 40px rgba(0,0,0,0.5);
    }
    .screen-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 10px 16px;
      background: rgba(15, 23, 42, 0.8);
      border-bottom: 1px solid rgba(255,255,255,0.06);
      font-size: 0.82rem;
      color: var(--text-dim);
    }
    .video-viewport {
      position: relative;
      width: 100%;
      background: #000;
      display: flex;
      justify-content: center;
      align-items: center;
      min-height: 380px;
      max-height: 600px;
      overflow: hidden;
    }
    .feed-wrapper {
      position: relative;
      display: inline-block;
      max-width: 100%;
    }
    #camera-feed {
      width: 100%;
      height: auto;
      max-height: 540px;
      object-fit: contain;
      display: block;
      transition: transform 0.2s;
    }
    #camera-feed.flipped { transform: scaleX(-1); }
    #roi-canvas {
      position: absolute;
      top: 0;
      left: 0;
      width: 100%;
      height: 100%;
      cursor: crosshair;
      z-index: 5;
    }
    /* Virtual ICOM IC-2300H Graphic LCD Panel */
    .lcd-recon-card {
      background: linear-gradient(180deg, #1a241e 0%, #0f1712 100%);
      border: 2px solid #4ade80;
      border-radius: 16px;
      padding: 16px 20px;
      box-shadow: 0 0 25px rgba(74, 222, 128, 0.15), inset 0 0 30px rgba(34, 197, 94, 0.08);
      position: relative;
      overflow: hidden;
    }
    .lcd-bezel-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      font-size: 0.72rem;
      color: #86efac;
      letter-spacing: 1px;
      text-transform: uppercase;
      margin-bottom: 10px;
      border-bottom: 1px solid rgba(74, 222, 128, 0.2);
      padding-bottom: 6px;
    }
    .lcd-screen {
      background: #0a1408;
      color: #0b1905;
      border-radius: 10px;
      padding: 6px;
      border: 3px solid #263819;
      box-shadow: inset 0 3px 10px rgba(0,0,0,0.6), 0 0 18px rgba(74, 222, 128, 0.25);
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      position: relative;
      overflow: hidden;
    }
    #locked-panel-canvas {
      width: 100%;
      height: auto;
      aspect-ratio: 800 / 220;
      border-radius: 7px;
      display: block;
      image-rendering: auto;
    }
    .lock-bar {
      display: flex;
      flex-wrap: wrap;
      gap: 10px;
      align-items: center;
      justify-content: space-between;
      margin-top: 12px;
      padding: 12px 14px;
      background: rgba(15, 23, 42, 0.85);
      border: 1px solid rgba(74, 222, 128, 0.35);
      border-radius: 12px;
    }
    .btn-lock-pos {
      background: #22c55e;
      color: #052e16;
      border: 2px solid #4ade80;
      font-weight: 900;
      font-size: 0.92rem;
      padding: 10px 18px;
      border-radius: 10px;
      cursor: pointer;
      transition: all 0.15s;
    }
    .btn-lock-pos.is-locked {
      background: #f59e0b;
      color: #1c1917;
      border-color: #fbbf24;
    }
    .lcd-top-tags {
      display: flex;
      justify-content: space-between;
      font-size: 0.78rem;
      font-weight: 800;
      letter-spacing: 1px;
    }
    .lcd-tag {
      padding: 1px 6px;
      border-radius: 4px;
      background: rgba(11, 25, 5, 0.12);
    }
    .lcd-tag.on {
      background: #0b1905;
      color: #98d85b;
    }
    .lcd-freq-row {
      display: flex;
      justify-content: space-between;
      align-items: baseline;
      padding: 2px 4px;
    }
    .lcd-freq-main {
      font-size: 2.8rem;
      font-weight: 900;
      letter-spacing: 3px;
      line-height: 1;
      text-shadow: 1px 2px 0px rgba(0,0,0,0.18);
    }
    .lcd-ch-num {
      font-size: 1.4rem;
      font-weight: 900;
      background: rgba(11, 25, 5, 0.12);
      padding: 2px 8px;
      border-radius: 6px;
    }
    .smeter-container {
      display: flex;
      flex-direction: column;
      gap: 4px;
    }
    .smeter-scale {
      display: flex;
      justify-content: space-between;
      font-size: 0.68rem;
      font-weight: 900;
      padding: 0 2px;
    }
    .smeter-bars {
      display: grid;
      grid-template-columns: repeat(13, 1fr);
      gap: 4px;
      height: 18px;
      align-items: end;
    }
    .s-bar {
      background: rgba(11, 25, 5, 0.15);
      border-radius: 2px;
      height: 100%;
      transition: background 0.08s;
    }
    .s-bar.active {
      background: #0b1905;
      box-shadow: 0 0 4px rgba(11, 25, 5, 0.5);
    }
    .s-bar.over.active {
      background: #991b1b;
    }
    .calib-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
      gap: 10px;
      margin-top: 12px;
      padding-top: 12px;
      border-top: 1px solid rgba(255,255,255,0.08);
    }
    .calib-item {
      display: flex;
      flex-direction: column;
      gap: 4px;
      font-size: 0.75rem;
      color: var(--text-dim);
    }
    .calib-item input[type=range] {
      width: 100%;
      accent-color: #38bdf8;
    }
    .seg-preview-row {
      display: flex;
      gap: 8px;
      align-items: center;
      justify-content: space-between;
      flex-wrap: wrap;
      margin-top: 10px;
    }
    .teach-panel {
      margin-top: 12px;
      padding: 14px;
      background: rgba(15, 23, 42, 0.85);
      border: 1px solid rgba(74, 222, 128, 0.35);
      border-radius: 12px;
      display: flex;
      flex-direction: column;
      gap: 10px;
    }
    .teach-title {
      font-size: 0.82rem;
      font-weight: 700;
      color: #4ade80;
      display: flex;
      justify-content: space-between;
      align-items: center;
      flex-wrap: wrap;
      gap: 6px;
    }
    .teach-inputs {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
      gap: 10px;
    }
    .teach-field {
      display: flex;
      flex-direction: column;
      gap: 4px;
      font-size: 0.74rem;
      color: var(--text-dim);
    }
    .teach-field input, .teach-field select {
      background: #090d16;
      border: 1px solid rgba(56, 189, 248, 0.4);
      color: #f8fafc;
      padding: 7px 10px;
      border-radius: 8px;
      font-size: 0.9rem;
      font-family: 'Consolas', monospace;
      font-weight: 700;
    }
    .teach-field input:focus, .teach-field select:focus {
      outline: none;
      border-color: #4ade80;
      box-shadow: 0 0 8px rgba(74, 222, 128, 0.25);
    }
    .drag-mode-bar {
      display: flex;
      flex-wrap: wrap;
      gap: 6px;
      align-items: center;
      padding-top: 4px;
    }
    .mode-btn {
      font-size: 0.74rem;
      padding: 5px 10px;
      border-radius: 6px;
    }
    .mode-btn.active-mode {
      background: #22c55e;
      color: #052e16;
      border-color: #4ade80;
      font-weight: 800;
    }
    .hud-overlay {
      position: absolute;
      top: 12px;
      left: 12px;
      display: flex;
      flex-direction: column;
      gap: 6px;
      pointer-events: none;
    }
    .hud-pill {
      background: rgba(11, 15, 25, 0.85);
      border: 1px solid rgba(255,255,255,0.15);
      padding: 3px 8px;
      border-radius: 6px;
      font-size: 0.72rem;
      font-family: monospace;
      color: #38bdf8;
    }
    .no-signal-msg {
      position: absolute;
      text-align: center;
      padding: 24px;
      color: var(--text-dim);
      font-size: 0.9rem;
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 12px;
    }
    .controls-bar {
      display: flex;
      flex-wrap: wrap;
      gap: 10px;
      padding: 12px 16px;
      background: rgba(15, 23, 42, 0.7);
      border-top: 1px solid rgba(255,255,255,0.06);
      align-items: center;
      justify-content: space-between;
    }
    .btn-group { display: flex; flex-wrap: wrap; gap: 8px; }
    button {
      background: rgba(56, 189, 248, 0.1);
      border: 1px solid rgba(56, 189, 248, 0.3);
      color: var(--text);
      padding: 7px 14px;
      border-radius: 8px;
      font-size: 0.8rem;
      font-weight: 600;
      cursor: pointer;
      display: inline-flex;
      align-items: center;
      gap: 6px;
      transition: all 0.2s;
    }
    button:hover { background: rgba(56, 189, 248, 0.25); border-color: var(--accent); }
    button.primary {
      background: var(--accent);
      color: #04101f;
      border-color: var(--accent);
    }
    button.active {
      background: #0284c7;
      color: #fff;
      border-color: #38bdf8;
    }
    .metrics-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
      gap: 12px;
    }
    .metric-card {
      background: var(--card-bg);
      border: 1px solid rgba(255,255,255,0.08);
      border-radius: 12px;
      padding: 12px 14px;
      display: flex;
      flex-direction: column;
      gap: 4px;
    }
    .metric-title { font-size: 0.72rem; color: var(--text-dim); text-transform: uppercase; }
    .metric-value { font-size: 1.15rem; font-weight: 700; color: var(--text); font-family: monospace; }
    .metric-sub { font-size: 0.68rem; color: #64748b; }

    /* Live Web Console */
    .console-card {
      background: #030712;
      border: 1px solid rgba(56, 189, 248, 0.2);
      border-radius: 12px;
      padding: 12px;
      font-family: 'Consolas', 'Courier New', monospace;
      font-size: 0.75rem;
      color: #38bdf8;
      max-height: 180px;
      overflow-y: auto;
      box-shadow: inset 0 2px 8px rgba(0,0,0,0.8);
    }
    .console-header {
      font-size: 0.72rem;
      font-weight: 700;
      color: var(--text-dim);
      text-transform: uppercase;
      margin-bottom: 6px;
      display: flex;
      justify-content: space-between;
    }
    .log-line { line-height: 1.45; }
    .log-line.hl { color: #22c55e; font-weight: bold; }
    .log-line.warn { color: #f59e0b; }
  </style>
</head>
<body>

  <header>
    <div class="brand">
      <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="#38bdf8" stroke-width="2"><path d="M23 19a2 2 0 0 1-2 2H3a2 2 0 0 1-2-2V8a2 2 0 0 1 2-2h4l2-3h6l2 3h4a2 2 0 0 1 2 2z"></path><circle cx="12" cy="13" r="4"></circle></svg>
      <h1>POC-LINK V2 <span style="font-size: 0.8rem; font-weight: 400; opacity: 0.7;">| USB Camera Monitor</span></h1>
    </div>
    <div class="badge" id="camera-badge">
      <span class="dot" id="camera-dot"></span>
      <span id="camera-status-text">INITIALIZING</span>
    </div>
  </header>

  <div class="container">
    <div class="viewer-card">
      <div class="screen-header">
        <span>ICOM IC-2300 Faceplate Live Optical Feed</span>
        <span id="timestamp">--:--:--</span>
      </div>

      <div class="video-viewport">
        <div class="no-signal-msg" id="signal-loader">
          <div class="dot" style="width: 14px; height: 14px; background: var(--accent);"></div>
          <div style="font-size: 1.05rem; font-weight: 600;" id="loader-title">กำลังรอสัญญาณภาพจากกล้อง UVC...</div>
          <div style="font-size: 0.78rem; color: #94a3b8;" id="loader-sub">USB Host พร้อมทำงาน | หากภาพไม่ขึ้น ให้คลิกปุ่มเลือกความละเอียดด้านล่าง</div>
        </div>

        <div class="feed-wrapper" id="feed-wrap">
          <img id="camera-feed" src="" alt="Camera Feed" style="display: none;">
          <canvas id="roi-canvas"></canvas>
        </div>
        
        <div class="hud-overlay">
          <div class="hud-pill">FPS: <span id="hud-fps">0</span></div>
          <div class="hud-pill">RES: <span id="hud-res">-- x --</span></div>
          <div class="hud-pill">USB: <span id="hud-usb">CHECKING</span></div>
          <div class="hud-pill" style="color: #4ade80;">LCD DETECT: <span id="hud-detect">READY</span></div>
        </div>
      </div>

      <div class="controls-bar">
        <div class="btn-group">
          <button class="primary" onclick="snapshotPhoto()">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"></circle><circle cx="12" cy="12" r="3"></circle></svg>
            ถ่ายภาพนิ่ง
          </button>
          <button onclick="toggleFlip()">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="15 3 21 3 21 9"></polyline><polyline points="9 21 3 21 3 15"></polyline></svg>
            กลับภาพ (Mirror)
          </button>
          <button id="btn-roi" class="active" onclick="toggleRoiOverlay()">
            กรอบตรวจจับจอ (ROI)
          </button>
          <button onclick="autoFindLcd()" style="border-color: rgba(74, 222, 128, 0.5); color: #4ade80;">
            ค้นหาจออัตโนมัติ (Auto-Lock)
          </button>
          <button onclick="forceRefresh()">
            รีเฟรชสตรีม
          </button>
        </div>

        <!-- Resolution Switcher Buttons (ตรงตามที่กล้องรองรับจริง: 480x320, 640x480, 800x480, 1280x720) -->
        <div class="btn-group">
          <span style="font-size: 0.75rem; color: var(--text-dim); align-self: center;">สลับความละเอียด:</span>
          <button onclick="changeRes(480, 320)" style="border-color: rgba(34, 197, 94, 0.5); color: #4ade80;">HVGA (480×320 แนะนำ)</button>
          <button onclick="changeRes(640, 480)">VGA (640×480)</button>
          <button onclick="changeRes(800, 480)">WVGA (800×480)</button>
          <button onclick="changeRes(1280, 720)">720P (1280×720)</button>
        </div>
      </div>
    </div>

    <!-- ==================================================================== -->
    <!-- หน้าปัดวิทยุ ICOM IC-2300H จากกรอบที่ล็อกไว้ (Direct Locked LCD Panel) -->
    <!-- ==================================================================== -->
    <div class="lcd-recon-card">
      <div class="lcd-bezel-header">
        <span>ICOM IC-2300H | หน้าปัดวิทยุสดจากกรอบที่ล็อกตำแหน่งไว้ (Android App Display)</span>
        <span id="ocr-confidence" style="color: #4ade80;">LIVE PANEL ACTIVE</span>
      </div>

      <!-- แสดงภาพเฉพาะในกรอบสีเขียวที่ล็อกไว้เป็นหน้าปัดวิทยุโดยตรง (ตำแหน่งวงสีแดง) -->
      <div class="lcd-screen" id="virtual-lcd">
        <canvas id="locked-panel-canvas" width="800" height="220"></canvas>
      </div>

      <!-- แถบปุ่ม Lock ตำแหน่งกรอบสีเขียว และเลือกโหมดสีหน้าปัด -->
      <div class="lock-bar">
        <div style="display: flex; flex-direction: column; gap: 4px;">
          <div style="font-size: 0.86rem; font-weight: 800; color: #4ade80;" id="lock-status-text">
            🟢 สถานะ: กำลังตั้งค่ากรอบสีเขียว (ใช้เมาส์ลากตีกรอบคลุมหน้าจอวิทยุด้านบน แล้วกดปุ่ม Lock)
          </div>
          <div style="font-size: 0.75rem; color: #94a3b8;">
            เมื่อกด Lock ตำแหน่งแล้ว ภาพเฉพาะในกรอบสีเขียวจะถูกนำมาแสดงเป็นหน้าปัดวิทยุด้านบนแบบสด (Real-time)
          </div>
        </div>

        <div style="display: flex; flex-wrap: wrap; gap: 8px; align-items: center;">
          <select id="sel-panel-style" onchange="saveCalib()" style="background:#090d16; color:#f8fafc; border:1px solid #38bdf8; padding:8px 10px; border-radius:8px; font-weight:700; font-size:0.8rem;">
            <option value="lcd_green">โหมดหน้าปัด LCD สีเขียว (ตัวเลขดำคมชัดบนพื้นเขียว)</option>
            <option value="lcd_amber">โหมดหน้าปัด LCD สีส้มอำพัน (ICOM Amber)</option>
            <option value="raw_sharp" selected>โหมดภาพจริงจากกล้อง (เร่งความคมชัดสูง)</option>
          </select>

          <button class="btn-lock-pos" id="btn-lock-pos" onclick="toggleLockPosition()">
            🔒 บันทึกและล็อกตำแหน่งกรอบ (Lock Position)
          </button>
        </div>
      </div>

      <div class="calib-grid">
        <div class="calib-item">
          <span>ความเข้มตัวเลข / คอนทราสต์ (Contrast/Threshold): <b id="lbl-thresh">118</b></span>
          <input type="range" id="rng-thresh" min="40" max="220" value="118" oninput="updateCalibSliders()">
        </div>
        <div class="calib-item">
          <span>ตำแหน่งกรอบแนวนอน (ROI X): <b id="lbl-roix">15%</b></span>
          <input type="range" id="rng-roix" min="0" max="85" value="15" oninput="updateCalibSliders()">
        </div>
        <div class="calib-item">
          <span>ตำแหน่งกรอบแนวตั้ง (ROI Y): <b id="lbl-roiy">25%</b></span>
          <input type="range" id="rng-roiy" min="0" max="85" value="25" oninput="updateCalibSliders()">
        </div>
        <div class="calib-item">
          <span>ขนาดความกว้าง×สูงกรอบ (W / H): <b id="lbl-roiw">70% × 42%</b></span>
          <div style="display: flex; gap: 6px;">
            <input type="range" id="rng-roiw" min="15" max="98" value="70" oninput="updateCalibSliders()">
            <input type="range" id="rng-roih" min="10" max="90" value="42" oninput="updateCalibSliders()">
          </div>
        </div>
      </div>
    </div>

    <!-- Diagnostic Cards -->
    <div class="metrics-grid">
      <div class="metric-card">
        <span class="metric-title">ความละเอียดภาพ (Resolution)</span>
        <span class="metric-value" id="diag-res">-- × --</span>
        <span class="metric-sub" id="diag-size">Frame: 0 KB</span>
      </div>
      <div class="metric-card">
        <span class="metric-title">เฟรมเรตจริง (Frame Rate)</span>
        <span class="metric-value" id="diag-fps">0.0 FPS</span>
        <span class="metric-sub" id="diag-frames">Total Frames: 0</span>
      </div>
      <div class="metric-card">
        <span class="metric-title">หน่วยความจำ PSRAM</span>
        <span class="metric-value" id="diag-psram">-- MB Free</span>
        <span class="metric-sub">Octal PSRAM 8MB</span>
      </div>
      <div class="metric-card">
        <span class="metric-title">สถานะช่อง USB (OTG)</span>
        <span class="metric-value" id="diag-usb" style="color: var(--amber);">WAITING</span>
        <span class="metric-sub">D-(GPIO19) / D+(GPIO20)</span>
      </div>
    </div>

    <!-- Live Event Log Console -->
    <div>
      <div class="console-header">
        <span>บันทึกเหตุการณ์สด (Live System & UVC Logs)</span>
        <span id="log-status" style="color: #22c55e;">POLLING</span>
      </div>
      <div class="console-card" id="console-box">
        <div class="log-line">กำลังโหลดบันทึกเหตุการณ์...</div>
      </div>
    </div>
  </div>

  <script>
    const feedImg = document.getElementById('camera-feed');
    const roiCanvas = document.getElementById('roi-canvas');
    const roiCtx = roiCanvas.getContext('2d');
    const panelCanvas = document.getElementById('locked-panel-canvas');
    const panelCtx = panelCanvas.getContext('2d', { willReadFrequently: true });
    const loader = document.getElementById('signal-loader');
    const loaderTitle = document.getElementById('loader-title');
    const badge = document.getElementById('camera-badge');
    const badgeDot = document.getElementById('camera-dot');
    const statusText = document.getElementById('camera-status-text');
    const consoleBox = document.getElementById('console-box');
    let isFlipped = false;
    let showRoi = true;
    let localFrameCount = 0;
    let lastFpsCalcTime = performance.now();
    let isPollingActive = false;

    // พารามิเตอร์กรอบสีเขียว (ROI) และสถานะ Lock ตำแหน่ง (เก็บลง localStorage อัตโนมัติ)
    let roi = {
      x: 5, y: 7, w: 89, h: 55,
      thresh: 118,
      locked: false,
      style: 'raw_sharp' // 'raw_sharp' | 'lcd_green' | 'lcd_amber'
    };
    let isDraggingRoi = false;
    let dragStart = { x: 0, y: 0 };

    // โหลดค่าที่เคยตั้งและ Lock ไว้จาก localStorage
    try {
      const saved = JSON.parse(localStorage.getItem('ic2300_roi_v3'));
      if (saved && saved.w > 8) {
        roi = Object.assign(roi, saved);
      }
    } catch (e) {}

    function updateLockUi() {
      const btn = document.getElementById('btn-lock-pos');
      const statusTxt = document.getElementById('lock-status-text');
      const confTxt = document.getElementById('ocr-confidence');
      const styleSel = document.getElementById('sel-panel-style');
      if (styleSel && roi.style) styleSel.value = roi.style;

      if (roi.locked) {
        btn.classList.add('is-locked');
        btn.innerHTML = '🔓 ปลดล็อกเพื่อปรับกรอบใหม่ (Unlock Position)';
        statusTxt.style.color = '#4ade80';
        statusTxt.innerHTML = `🔒 ล็อกตำแหน่งกรอบสีเขียวแล้ว (X:${Math.round(roi.x)}%, Y:${Math.round(roi.y)}%, W:${Math.round(roi.w)}%, H:${Math.round(roi.h)}%) — กำลังแสดงภาพหน้าปัดสด`;
        confTxt.textContent = 'POSITION LOCKED (LIVE)';
        confTxt.style.color = '#4ade80';
      } else {
        btn.classList.remove('is-locked');
        btn.innerHTML = '🔒 บันทึกและล็อกตำแหน่งกรอบ (Lock Position)';
        statusTxt.style.color = '#fbbf24';
        statusTxt.innerHTML = '🟢 สถานะ: กำลังตั้งค่ากรอบสีเขียว (ใช้เมาส์ลากตีกรอบคลุมหน้าจอวิทยุด้านบน แล้วกดปุ่ม Lock)';
        confTxt.textContent = 'ADJUSTING GREEN FRAME';
        confTxt.style.color = '#fbbf24';
      }
    }

    function toggleLockPosition() {
      roi.locked = !roi.locked;
      saveCalib();
      updateLockUi();
      processRadioLcdFrame();
    }

    function syncSlidersToRoi() {
      document.getElementById('rng-thresh').value = roi.thresh;
      document.getElementById('rng-roix').value = Math.round(roi.x);
      document.getElementById('rng-roiy').value = Math.round(roi.y);
      document.getElementById('rng-roiw').value = Math.round(roi.w);
      document.getElementById('rng-roih').value = Math.round(roi.h);
      document.getElementById('lbl-thresh').textContent = roi.thresh;
      document.getElementById('lbl-roix').textContent = Math.round(roi.x) + '%';
      document.getElementById('lbl-roiy').textContent = Math.round(roi.y) + '%';
      document.getElementById('lbl-roiw').textContent = Math.round(roi.w) + '% × ' + Math.round(roi.h) + '%';
      updateLockUi();
    }

    function saveCalib() {
      const styleSel = document.getElementById('sel-panel-style');
      if (styleSel) roi.style = styleSel.value;
      try { localStorage.setItem('ic2300_roi_v3', JSON.stringify(roi)); } catch (e) {}
      const qs = `x=${Math.round(roi.x)}&y=${Math.round(roi.y)}&w=${Math.round(roi.w)}&h=${Math.round(roi.h)}&locked=${roi.locked ? 1 : 0}`;
      fetch('/api/roi?' + qs, { method: 'POST' }).catch(() => {});
    }

    function updateCalibSliders() {
      roi.thresh = parseInt(document.getElementById('rng-thresh').value);
      if (!roi.locked) {
        roi.x = parseInt(document.getElementById('rng-roix').value);
        roi.y = parseInt(document.getElementById('rng-roiy').value);
        roi.w = parseInt(document.getElementById('rng-roiw').value);
        roi.h = parseInt(document.getElementById('rng-roih').value);
      }
      syncSlidersToRoi();
      saveCalib();
    }

    function toggleRoiOverlay() {
      showRoi = !showRoi;
      document.getElementById('btn-roi').classList.toggle('active', showRoi);
      roiCanvas.style.display = showRoi ? 'block' : 'none';
    }

    // ลากเมาส์บนภาพกล้องเพื่อกำหนดกรอบสีเขียว (เมื่อยังไม่ได้ Lock)
    roiCanvas.addEventListener('mousedown', (e) => {
      if (roi.locked) return; // ถ้า Lock อยู่ ห้ามเลื่อนกรอบจนกว่าจะกด Unlock
      const rect = roiCanvas.getBoundingClientRect();
      dragStart.x = e.clientX - rect.left;
      dragStart.y = e.clientY - rect.top;
      isDraggingRoi = true;
    });
    window.addEventListener('mousemove', (e) => {
      if (!isDraggingRoi || roi.locked) return;
      const rect = roiCanvas.getBoundingClientRect();
      const curX = Math.max(0, Math.min(rect.width, e.clientX - rect.left));
      const curY = Math.max(0, Math.min(rect.height, e.clientY - rect.top));
      const px0 = Math.min(dragStart.x, curX);
      const py0 = Math.min(dragStart.y, curY);
      const pw  = Math.abs(curX - dragStart.x);
      const ph  = Math.abs(curY - dragStart.y);

      const nw = (pw / rect.width) * 100;
      const nh = (ph / rect.height) * 100;
      if (nw > 8 && nh > 6) {
        roi.x = (px0 / rect.width) * 100;
        roi.y = (py0 / rect.height) * 100;
        roi.w = nw;
        roi.h = nh;
        syncSlidersToRoi();
      }
    });
    window.addEventListener('mouseup', () => {
      if (isDraggingRoi) {
        isDraggingRoi = false;
        saveCalib();
      }
    });

    // ค้นหาตำแหน่งหน้าจอ LCD สว่างของวิทยุอัตโนมัติ (Auto-Lock Backlight Region)
    const workCanvas = document.createElement('canvas');
    const workCtx = workCanvas.getContext('2d', { willReadFrequently: true });

    function autoFindLcd() {
      if (!feedImg.naturalWidth || !feedImg.naturalHeight) return;
      const W = 160, H = 120;
      workCanvas.width = W; workCanvas.height = H;
      workCtx.drawImage(feedImg, 0, 0, W, H);
      const imgData = workCtx.getImageData(0, 0, W, H).data;

      let sumLum = 0, maxLum = 0;
      for (let i = 0; i < imgData.length; i += 4) {
        const lum = 0.299 * imgData[i] + 0.587 * imgData[i+1] + 0.114 * imgData[i+2];
        sumLum += lum;
        if (lum > maxLum) maxLum = lum;
      }
      const avgLum = sumLum / (W * H);
      const cutLum = avgLum + (maxLum - avgLum) * 0.38;

      let minX = W, minY = H, maxX = 0, maxY = 0, count = 0;
      for (let y = 6; y < H - 6; y++) {
        for (let x = 6; x < W - 6; x++) {
          const idx = (y * W + x) * 4;
          const lum = 0.299 * imgData[idx] + 0.587 * imgData[idx+1] + 0.114 * imgData[idx+2];
          if (lum >= cutLum) {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
            count++;
          }
        }
      }
      if (count > 80 && (maxX - minX) > 25 && (maxY - minY) > 15) {
        roi.x = Math.max(1, Math.round((minX / W) * 100));
        roi.y = Math.max(1, Math.round((minY / H) * 100));
        roi.w = Math.min(98 - roi.x, Math.round(((maxX - minX) / W) * 100));
        roi.h = Math.min(98 - roi.y, Math.round(((maxY - minY) / H) * 100));
        roi.locked = true;
        syncSlidersToRoi();
        saveCalib();
        document.getElementById('hud-detect').textContent = "LOCKED PANEL";
      }
    }

    // ตัดภาพเฉพาะในกรอบสีเขียวที่ล็อกไว้ มาแสดงเป็นหน้าปัดวิทยุโดยตรงแบบสด (Real-Time Direct Panel)
    function processRadioLcdFrame() {
      if (!feedImg.naturalWidth || !feedImg.naturalHeight) return;

      const dispW = feedImg.clientWidth;
      const dispH = feedImg.clientHeight;
      if (dispW > 0 && dispH > 0) {
        if (roiCanvas.width !== dispW || roiCanvas.height !== dispH) {
          roiCanvas.width = dispW;
          roiCanvas.height = dispH;
        }
      }

      // พิกัดกรอบสีเขียวบนภาพจริงจากกล้อง
      const sx = (roi.x / 100) * feedImg.naturalWidth;
      const sy = (roi.y / 100) * feedImg.naturalHeight;
      const sw = Math.max(16, (roi.w / 100) * feedImg.naturalWidth);
      const sh = Math.max(16, (roi.h / 100) * feedImg.naturalHeight);

      const PW = panelCanvas.width;  // 800
      const PH = panelCanvas.height; // 220

      // วาดภาพเฉพาะในกรอบสีเขียวลงบนหน้าปัดวิทยุด้านบน (รองรับโหมดกลับซ้าย-ขวา)
      if (isFlipped) {
        panelCtx.save();
        panelCtx.scale(-1, 1);
        panelCtx.drawImage(feedImg, sx, sy, sw, sh, -PW, 0, PW, PH);
        panelCtx.restore();
      } else {
        panelCtx.drawImage(feedImg, sx, sy, sw, sh, 0, 0, PW, PH);
      }

      // ปรับแต่งโหมดแสดงผลหน้าปัดวิทยุตามที่เลือก (ภาพจริงเร่งคมชัด / หน้าปัด LCD สีเขียว / หน้าปัดสีส้มอำพัน)
      const styleMode = roi.style || 'raw_sharp';
      const frame = panelCtx.getImageData(0, 0, PW, PH);
      const data = frame.data;

      if (styleMode === 'raw_sharp') {
        // โหมดภาพจริงจากกล้อง + ปรับ Contrast ให้ตัวเลขและขีด S-Meter คมชัดขึ้นตามสไลเดอร์
        const contrast = ((roi.thresh - 118) / 118.0) * 90;
        const factor = (259 * (contrast + 255)) / (255 * (259 - contrast));
        for (let i = 0; i < data.length; i += 4) {
          data[i]   = Math.max(0, Math.min(255, factor * (data[i]   - 128) + 128));
          data[i+1] = Math.max(0, Math.min(255, factor * (data[i+1] - 128) + 128));
          data[i+2] = Math.max(0, Math.min(255, factor * (data[i+2] - 128) + 128));
        }
        panelCtx.putImageData(frame, 0, 0);
      } else {
        // คำนวณความสว่างพื้นหลังจอเฉลี่ยเพื่อแปลงเป็นหน้าปัดกราฟิก LCD คมชัดสูง (ตัวเลขดำสนิทบนพื้นสีเขียวหรือส้ม)
        let sumLum = 0;
        const totalPx = PW * PH;
        for (let i = 0; i < data.length; i += 4) {
          sumLum += 0.299 * data[i] + 0.587 * data[i+1] + 0.114 * data[i+2];
        }
        const avgLum = sumLum / totalPx;
        const cut = avgLum * (roi.thresh / 145.0);

        // สีพื้นหลังและสีตัวอักษรของหน้าปัด
        const bgR = (styleMode === 'lcd_amber') ? 245 : 138;
        const bgG = (styleMode === 'lcd_amber') ? 158 : 212;
        const bgB = (styleMode === 'lcd_amber') ? 18  : 72;

        for (let i = 0; i < data.length; i += 4) {
          const lum = 0.299 * data[i] + 0.587 * data[i+1] + 0.114 * data[i+2];
          // ทำ Smooth anti-aliased transition เพื่อให้ตัวเลข 7-Segment, S-Meter, M, LOW คมกริบเหมือนหน้าปัดดิจิทัล
          const t = Math.max(0, Math.min(1, (lum - (cut - 18)) / 36.0));
          data[i]   = Math.round(12 + t * (bgR - 12));
          data[i+1] = Math.round(24 + t * (bgG - 24));
          data[i+2] = Math.round(8  + t * (bgB - 8));
          data[i+3] = 255;
        }
        panelCtx.putImageData(frame, 0, 0);
      }

      document.getElementById('hud-detect').textContent = roi.locked ? "LOCKED PANEL" : "UNLOCKED";

      // วาดกรอบสีเขียวแสดงตำแหน่งที่ครอบอยู่บนภาพกล้องสดด้านบน
      if (showRoi && dispW > 0 && dispH > 0) {
        roiCtx.clearRect(0, 0, dispW, dispH);
        const rx = (roi.x / 100) * dispW;
        const ry = (roi.y / 100) * dispH;
        const rw = (roi.w / 100) * dispW;
        const rh = (roi.h / 100) * dispH;

        roiCtx.strokeStyle = roi.locked ? "#22c55e" : "#fbbf24";
        roiCtx.lineWidth = 3;
        roiCtx.strokeRect(rx, ry, rw, rh);

        // วาดมุมทั้ง 4 ด้านของกรอบสีเขียวให้เห็นชัดเจน
        const cLen = 14;
        roiCtx.lineWidth = 5;
        // บนซ้าย
        roiCtx.beginPath(); roiCtx.moveTo(rx, ry + cLen); roiCtx.lineTo(rx, ry); roiCtx.lineTo(rx + cLen, ry); roiCtx.stroke();
        // บนขวา
        roiCtx.beginPath(); roiCtx.moveTo(rx + rw - cLen, ry); roiCtx.lineTo(rx + rw, ry); roiCtx.lineTo(rx + rw, ry + cLen); roiCtx.stroke();
        // ล่างซ้าย
        roiCtx.beginPath(); roiCtx.moveTo(rx, ry + rh - cLen); roiCtx.lineTo(rx, ry + rh); roiCtx.lineTo(rx + cLen, ry + rh); roiCtx.stroke();
        // ล่างขวา
        roiCtx.beginPath(); roiCtx.moveTo(rx + rw - cLen, ry + rh); roiCtx.lineTo(rx + rw, ry + rh); roiCtx.lineTo(rx + rw, ry + rh - cLen); roiCtx.stroke();

        // ป้ายสถานะบนกรอบ
        roiCtx.fillStyle = roi.locked ? "rgba(22, 163, 74, 0.92)" : "rgba(245, 158, 11, 0.92)";
        roiCtx.fillRect(rx, Math.max(0, ry - 24), 290, 24);
        roiCtx.fillStyle = roi.locked ? "#ffffff" : "#1c1917";
        roiCtx.font = "bold 12px Consolas, monospace";
        roiCtx.fillText(
          roi.locked ? "🔒 LOCKED LCD PANEL (แสดงบนหน้าปัดแล้ว)" : "🟢 ลากคลุมจอ LCD แล้วกดปุ่ม Lock ด้านล่าง",
          rx + 8,
          Math.max(16, ry - 7)
        );
      }
    }

    function updateClock() {
      const now = new Date();
      document.getElementById('timestamp').textContent = now.toTimeString().split(' ')[0];
    }
    setInterval(updateClock, 1000);
    updateClock();

    function setStatus(active, text) {
      if (active) {
        statusText.textContent = text || "STREAMING LIVE";
        badge.style.background = "rgba(34, 197, 94, 0.15)";
        badge.style.borderColor = "rgba(34, 197, 94, 0.3)";
        badge.style.color = "#22c55e";
        badgeDot.style.background = "#22c55e";
        document.getElementById('diag-usb').textContent = "STREAMING";
        document.getElementById('diag-usb').style.color = "#22c55e";
        document.getElementById('hud-usb').textContent = "ONLINE";
        loader.style.display = "none";
        feedImg.style.display = "block";
      } else {
        statusText.textContent = text || "WAITING FRAMES";
        badge.style.background = "rgba(245, 158, 11, 0.15)";
        badge.style.borderColor = "rgba(245, 158, 11, 0.3)";
        badge.style.color = "#f59e0b";
        badgeDot.style.background = "#f59e0b";
      }
    }

    // High-speed non-blocking frame streamer (Polls /capture smoothly)
    function fetchNextFrame() {
      if (!isPollingActive) return;
      const nextImg = new Image();
      const startTime = performance.now();
      
      nextImg.onload = function() {
        feedImg.src = nextImg.src;
        localFrameCount++;
        setStatus(true);
        // ประมวลผลตรวจจับหน้าจอ LCD วิทยุ IC-2300H และวาดกราฟิกจำลองทันที
        requestAnimationFrame(processRadioLcdFrame);
        // Request next frame with ~20 FPS pacing
        setTimeout(fetchNextFrame, 35);
      };

      nextImg.onerror = function() {
        // Frame not ready or camera offline
        setTimeout(fetchNextFrame, 200);
      };

      nextImg.src = "/capture?t=" + startTime;
    }

    function startStreaming() {
      isPollingActive = true;
      fetchNextFrame();
    }

    function forceRefresh() {
      isPollingActive = false;
      setTimeout(() => {
        startStreaming();
      }, 100);
    }

    function toggleFlip() {
      isFlipped = !isFlipped;
      feedImg.classList.toggle('flipped', isFlipped);
    }

    function snapshotPhoto() {
      const link = document.createElement('a');
      link.href = '/capture?t=' + performance.now();
      link.download = 'IC2300_' + Date.now() + '.jpg';
      link.click();
    }

    async function changeRes(w, h) {
      try {
        const res = await fetch(`/api/resolution?w=${w}&h=${h}`);
        const data = await res.json();
        console.log("Resolution change result:", data);
      } catch (e) {
        alert("ไม่สามารถเปลี่ยนความละเอียดได้: " + e);
      }
    }

    // Telemetry Poller (1 Hz)
    async function updateTelemetry() {
      try {
        const res = await fetch('/api/status?t=' + performance.now());
        if (res.ok) {
          const data = await res.json();
          document.getElementById('diag-res').textContent = `${data.width} × ${data.height}`;
          document.getElementById('hud-res').textContent = `${data.width}x${data.height}`;
          document.getElementById('diag-frames').textContent = `Total Frames: ${data.frames}`;
          document.getElementById('diag-size').textContent = `Frame: ${(data.size / 1024).toFixed(1)} KB`;
          
          if (data.free_psram) {
            const freeMB = (data.free_psram / (1024 * 1024)).toFixed(2);
            document.getElementById('diag-psram').textContent = `${freeMB} MB Free`;
          }

          if (data.usb_attached) {
            document.getElementById('hud-usb').textContent = "ATTACHED";
            if (data.frames === 0) {
              document.getElementById('diag-usb').textContent = "DEVICE ATTACHED";
              document.getElementById('diag-usb').style.color = "#38bdf8";
              loaderTitle.textContent = "ตรวจพบโมดูลกล้องแล้ว! กำลังเจรจาสัญญาณภาพ...";
              setStatus(false, "NEGOTIATING");
            }
          } else {
            document.getElementById('diag-usb').textContent = "NO USB DEVICE";
            document.getElementById('diag-usb').style.color = "#ef4444";
            document.getElementById('hud-usb').textContent = "DISCONNECTED";
            loaderTitle.textContent = "ยังตรวจไม่พบอุปกรณ์กล้องที่ช่อง USB...";
            setStatus(false, "NO USB DEVICE");
          }

          // Calculate FPS
          const now = performance.now();
          const deltaSec = (now - lastFpsCalcTime) / 1000;
          if (deltaSec >= 1.0) {
            const fps = (localFrameCount / deltaSec).toFixed(1);
            document.getElementById('diag-fps').textContent = `${fps} FPS`;
            document.getElementById('hud-fps').textContent = fps;
            localFrameCount = 0;
            lastFpsCalcTime = now;
          }
        }
      } catch (e) {
        setStatus(false, "OFFLINE");
      }
    }

    // Logs Poller (1.5 Hz)
    async function updateLogs() {
      try {
        const res = await fetch('/api/logs?t=' + performance.now());
        if (res.ok) {
          const logs = await res.json();
          if (Array.isArray(logs) && logs.length > 0) {
            consoleBox.innerHTML = logs.map(line => {
              let cls = "log-line";
              if (line.includes("CONNECTED") || line.includes("FIRST FRAME") || line.includes("SUCCESS")) cls += " hl";
              if (line.includes("DISCONNECTED") || line.includes("ERROR") || line.includes("WARN")) cls += " warn";
              return `<div class="${cls}">${line}</div>`;
            }).join('');
            consoleBox.scrollTop = consoleBox.scrollHeight;
          }
        }
      } catch (e) {}
    }

    setInterval(updateTelemetry, 1000);
    setInterval(updateLogs, 1500);
    window.onload = function() {
      syncSlidersToRoi();
      startStreaming();
      updateLogs();
    };
  </script>
</body>
</html>
)rawliteral";

// -----------------------------------------------------------------------------
// 7. HTTP Endpoints บนพอร์ต 80 (Non-blocking ทั้งหมด 100%)
// -----------------------------------------------------------------------------
void handleRoot() {
  server.sendHeader("Connection", "close");
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleCapture() {
  if (latestFrameSize == 0 || latestFrameBuffer == nullptr) {
    server.sendHeader("Connection", "close");
    server.send(503, "text/plain", "Frame not ready yet");
    return;
  }

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Connection", "close");

  WiFiClient client = server.client();
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: image/jpeg");
  client.println("Content-Length: " + String(latestFrameSize));
  client.println("Access-Control-Allow-Origin: *");
  client.println("Cache-Control: no-cache, no-store, must-revalidate");
  client.println("Connection: close\r\n");

  if (xSemaphoreTake(frameMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    client.write(latestFrameBuffer, latestFrameSize);
    xSemaphoreGive(frameMutex);
  }
}

void handleStatus() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Connection", "close");

  String json = "{";
  json += "\"connected\":" + String(usbRunning ? "true" : "false") + ",";
  json += "\"usb_attached\":" + String(usbDeviceAttached ? "true" : "false") + ",";
  json += "\"frames\":" + String(frameCount) + ",";
  json += "\"width\":" + String(currentWidth) + ",";
  json += "\"height\":" + String(currentHeight) + ",";
  json += "\"size\":" + String(latestFrameSize) + ",";
  json += "\"free_psram\":" + String(ESP.getFreePsram()) + ",";
  json += "\"free_heap\":" + String(ESP.getFreeHeap());
  json += "}";
  server.send(200, "application/json", json);
}

void handleLogs() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-cache");
  server.sendHeader("Connection", "close");

  String json = "[";
  if (logMutex && xSemaphoreTake(logMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    bool first = true;
    for (int i = 0; i < MAX_LOGS; i++) {
      int idx = (logIndex + i) % MAX_LOGS;
      if (logBuffer[idx].length() > 0) {
        if (!first) json += ",";
        // Escape quotes if needed
        String escaped = logBuffer[idx];
        escaped.replace("\"", "\\\"");
        json += "\"" + escaped + "\"";
        first = false;
      }
    }
    xSemaphoreGive(logMutex);
  }
  json += "]";
  server.send(200, "application/json", json);
}

void handleSetResolution() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Connection", "close");

  if (!server.hasArg("w") || !server.hasArg("h")) {
    server.send(400, "application/json", "{\"status\":\"error\",\"message\":\"Missing w or h parameter\"}");
    return;
  }

  uint16_t reqW = server.arg("w").toInt();
  uint16_t reqH = server.arg("h").toInt();
  addLog("[CMD] Requesting Resolution Change: " + String(reqW) + "x" + String(reqH));

  if (usb != nullptr && usbRunning) {
    // อ่านรายการความละเอียดที่กล้องรองรับจริงมาแสดงใน Log
    size_t listSize = 0;
    size_t curIdx = 0;
    uvc_frame_size_t frameList[8];
    memset(frameList, 0, sizeof(frameList));
    if (uvc_frame_size_list_get(frameList, &listSize, &curIdx) == ESP_OK && listSize > 0) {
      String listStr = "[UVC] Supported resolutions (" + String(listSize) + "): ";
      for (size_t i = 0; i < listSize && i < 8; i++) {
        if (i > 0) listStr += ", ";
        listStr += String(frameList[i].width) + "x" + String(frameList[i].height);
      }
      addLog(listStr);
    }

    usb->uvcCamSuspend(NULL);
    vTaskDelay(pdMS_TO_TICKS(100));
    esp_err_t err = uvc_frame_size_reset(reqW, reqH, FPS2INTERVAL(15));
    vTaskDelay(pdMS_TO_TICKS(100));
    usb->uvcCamResume(NULL);

    if (err == ESP_OK) {
      addLog("[CMD] Resolution switched to " + String(reqW) + "x" + String(reqH) + " OK!");
      server.send(200, "application/json", "{\"status\":\"ok\",\"width\":" + String(reqW) + ",\"height\":" + String(reqH) + "}");
    } else {
      addLog("[WARN] Camera does not support " + String(reqW) + "x" + String(reqH) + " (err=" + String(err) + ")");
      server.send(200, "application/json", "{\"status\":\"unsupported\",\"width\":" + String(reqW) + ",\"height\":" + String(reqH) + "}");
    }
  } else {
    server.send(503, "application/json", "{\"status\":\"error\",\"message\":\"USB Host not running\"}");
  }
}

static Preferences camPrefs;
static int savedRoiX = 5, savedRoiY = 7, savedRoiW = 89, savedRoiH = 55;
static bool savedRoiLocked = true;
static bool camActiveOnDemand = true;

void loadRoiFromNvs() {
  camPrefs.begin("kclink_cam", true);
  savedRoiX = camPrefs.getInt("roi_x", 5);
  savedRoiY = camPrefs.getInt("roi_y", 7);
  savedRoiW = camPrefs.getInt("roi_w", 89);
  savedRoiH = camPrefs.getInt("roi_h", 55);
  savedRoiLocked = camPrefs.getBool("roi_lock", true);
  camPrefs.end();
}

void handleRoiApi() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Connection", "close");
  if (server.hasArg("w")) {
    savedRoiX = constrain(server.arg("x").toInt(), 0, 95);
    savedRoiY = constrain(server.arg("y").toInt(), 0, 95);
    savedRoiW = constrain(server.arg("w").toInt(), 5, 100 - savedRoiX);
    savedRoiH = constrain(server.arg("h").toInt(), 5, 100 - savedRoiY);
    savedRoiLocked = server.hasArg("locked") ? (server.arg("locked").toInt() != 0) : true;
    camPrefs.begin("kclink_cam", false);
    camPrefs.putInt("roi_x", savedRoiX);
    camPrefs.putInt("roi_y", savedRoiY);
    camPrefs.putInt("roi_w", savedRoiW);
    camPrefs.putInt("roi_h", savedRoiH);
    camPrefs.putBool("roi_lock", savedRoiLocked);
    camPrefs.end();
    addLog("[ROI] Locked Green Frame Saved: X=" + String(savedRoiX) + "% Y=" + String(savedRoiY) + "% W=" + String(savedRoiW) + "% H=" + String(savedRoiH) + "%");
  }
  String json = "{\"x\":" + String(savedRoiX) + ",\"y\":" + String(savedRoiY) +
                ",\"w\":" + String(savedRoiW) + ",\"h\":" + String(savedRoiH) +
                ",\"locked\":" + String(savedRoiLocked ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

void handleCamPowerApi() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Connection", "close");
  bool turnOn = true;
  if (server.hasArg("on")) {
    String v = server.arg("on");
    turnOn = (v == "1" || v == "true" || v == "on");
  }
  if (usb != nullptr && usbRunning) {
    if (turnOn && !camActiveOnDemand) {
      usb->uvcCamResume(NULL);
      camActiveOnDemand = true;
      addLog("[CAM-POWER] Camera RESUMED (On-Demand Real Screen View Active)");
    } else if (!turnOn && camActiveOnDemand) {
      usb->uvcCamSuspend(NULL);
      camActiveOnDemand = false;
      addLog("[CAM-POWER] Camera SUSPENDED (Power Saving / Heat Reduction Mode)");
    }
  }
  server.send(200, "application/json", String("{\"status\":\"ok\",\"cam_power\":") + (camActiveOnDemand ? "true" : "false") + "}");
}

void handleTuneApi() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Connection", "close");
  String dir = server.hasArg("dir") ? server.arg("dir") : "UP";
  dir.toUpperCase();
  int pin = (dir == "UP") ? 41 : 42;
  pinMode(pin, OUTPUT);
  digitalWrite(pin, HIGH);
  delay(120);
  digitalWrite(pin, LOW);
  addLog("[TUNE] Memory Step " + dir + " (GPIO " + String(pin) + " pulsed 120ms)");
  server.send(200, "application/json", "{\"status\":\"ok\",\"dir\":\"" + dir + "\"}");
}

// -----------------------------------------------------------------------------
// 8. FreeRTOS Task สำหรับ USB UVC Host (รันแยกบน Core 1 ไม่รบกวน Core 0)
// -----------------------------------------------------------------------------
void uvcInitTask(void *pvParameters) {
  vTaskDelay(pdMS_TO_TICKS(1500));
  addLog("[UVC] Initializing USB Host Stack for UVC Camera...");

  // ปลดปล่อย USB PHY ในกรณีที่มีไดรเวอร์ Device เผลอเปิดค้างไว้
  if (deinit_usb_hal != nullptr) {
    deinit_usb_hal();
  }

  usb = new USB_STREAM();

  // ลงทะเบียนตรวจจับสถานะ USB เสียบเข้า / ถอดออก ก่อนสตาร์ต
  usb->registerState(&onUsbStateCallback, NULL);

  // กำหนดค่า UVC: เริ่มต้นที่ 480x320 (ความละเอียดต่ำสุดที่กล้องรองรับ เหมาะสำหรับอ่านตัวเลขจอ IC-2300H และ S-Meter)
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

  // ลงทะเบียน Callback รับเฟรมภาพ
  usb->uvcCamRegisterCb(&cameraFrameCallback, NULL);

  // สตาร์ต USB Host
  addLog("[UVC] Starting USB Host driver...");
  usb->start();
  usbRunning = true;
  addLog("[UVC] USB Host started. Waiting for UVC camera connection...");

  // วนรอบตรวจสอบสถานะกล้องใน Background เป็นระยะ (ไม่ปิด Task)
  while (true) {
    if (usbDeviceAttached) {
      if (frameCount == 0) {
        addLog("[UVC] Device attached, awaiting first frame...");
      }
    }
    vTaskDelay(pdMS_TO_TICKS(4000));
  }
}

// -----------------------------------------------------------------------------
// 9. SETUP & MAIN LOOP
// -----------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n\n========================================================");
  Serial.println("  POC-LINK V2: ESP32-S3 USB UVC Camera Stream Server    ");
  Serial.println("========================================================");

  // สร้าง Mutex ควบคุม Buffer และ Log
  frameMutex = xSemaphoreCreateMutex();
  logMutex = xSemaphoreCreateMutex();

  addLog("System booting...");

  // ตรวจสอบหน่วยความจำ PSRAM
  if (psramInit()) {
    char pbuf[80];
    snprintf(pbuf, sizeof(pbuf), "PSRAM Init OK! Size: %d MB | Free: %d MB",
             ESP.getPsramSize() / (1024 * 1024), ESP.getFreePsram() / (1024 * 1024));
    addLog(pbuf);
  } else {
    addLog("ERROR: PSRAM Init Failed! Please check Tools > PSRAM: OPI PSRAM!");
  }

  // จัดสรร Buffer ภาพในหน่วยความจำ PSRAM
  _uvcFrameBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  latestFrameBuffer = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  _xferBufferA = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);
  _xferBufferB = (uint8_t *)ps_malloc(MAX_FRAME_BUFFER_SIZE);

  if (!_uvcFrameBuffer || !latestFrameBuffer || !_xferBufferA || !_xferBufferB) {
    addLog("ERROR: Failed to allocate PSRAM buffers! Halting.");
    return;
  }
  addLog("Transfer & Frame buffers allocated in PSRAM (250KB each)");

  // ---------------------------------------------------------------------------
  // การเชื่อมต่อ Wi-Fi แบบ Ultra-stable (ปิด Sleep ป้องกัน Ping หลุด 100%)
  // ---------------------------------------------------------------------------
  WiFi.mode(WIFI_STA);
  WiFi.begin(STA_SSID, STA_PASS);
  WiFi.setSleep(false);   // <--- ปิด Modem Sleep ให้ Wi-Fi ตอบสนองทันที ปิงไม่หลุด!

  Serial.printf("[WIFI] Connecting to '%s'...\n", STA_SSID);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(400);
    Serial.print(".");
    attempts++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    WiFi.setSleep(false); // ยืนยันปิด Sleep อีกครั้งหลังจากเชื่อมต่อ
    String ipStr = WiFi.localIP().toString();
    addLog("Wi-Fi Connected! IP: http://" + ipStr);
    Serial.println("[WIFI] Flat Ping Mode enabled (WiFi.setSleep(false))");
  } else {
    // กรณีเชื่อมต่อไม่ได้ เปิด AP สำรอง
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    addLog("Wi-Fi STA failed. Started AP: " + String(AP_SSID));
  }

  loadRoiFromNvs();

  // กำหนดเส้นทางเว็บเซิร์ฟเวอร์ พอร์ต 80 (Fast & Non-blocking)
  server.on("/", HTTP_GET, handleRoot);
  server.on("/capture", HTTP_GET, handleCapture);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/logs", HTTP_GET, handleLogs);
  server.on("/api/resolution", HTTP_GET, handleSetResolution);
  server.on("/api/roi", HTTP_ANY, handleRoiApi);
  server.on("/api/cam/power", HTTP_ANY, handleCamPowerApi);
  server.on("/api/tune", HTTP_ANY, handleTuneApi);
  server.begin();
  addLog("Web Server running on Port 80");

  // เริ่มต้น Task สำหรับกล้อง USB UVC แยกอิสระบน Core 1 (ไม่กระทบ Wi-Fi บน Core 0)
  xTaskCreatePinnedToCore(uvcInitTask, "uvcInitTask", 8192, NULL, 2, NULL, 1);

  Serial.println("\n========================================================");
  Serial.println(">>> เปิดเว็บบราวเซอร์แล้วเข้าไปที่ http://" + (WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : WiFi.softAPIP().toString()) + " <<<");
  Serial.println("========================================================\n");
}

void loop() {
  server.handleClient();
  delay(2);
}
