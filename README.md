# POC LINK BOX Version 2 (ESP32-S3 Standalone Radio Gateway)

โปรเจกต์พัฒนากล่อง **POC LINK BOX รุ่นที่ 2** เชื่อมต่อวิทยุสื่อสารอนาล็อกเข้ากับสมาร์ตโฟน Android และหน้าเว็บผ่านอินเทอร์เน็ต ทำงานแบบ **Standalone Server 100% (ไม่ต้องพึ่งพา Cloud Relay)** พร้อมระบบอ่านหน้าจอ S-Meter จากกล้องและแปลงเป็นกราฟิกจำลองแบบเรียลไทม์

---

## 🎯 คุณสมบัติหลัก (Key Features)

1. **Standalone Voice & Control Server ในตัว:**
   - ใช้ชิป **ESP32-S3 N16R8** ทำหน้าที่เป็นเซิร์ฟเวอร์เต็มรูปแบบ
   - รองรับการเชื่อมต่อผ่านอินเทอร์เน็ตโดยตรงผ่าน DDNS / Port Forwarding (ซื้อขาด ไม่มีค่าเซิร์ฟเวอร์รายเดือน)
2. **ระบบกลุ่มสนทนาแบบ Multi-Client (Party Line / Group Call):**
   - รองรับพนักงาน 5–10 คนเชื่อมต่อพร้อมกันจากคนละสถานที่
   - วิทยุสื่อสารรับสัญญาณ (RX) -> กระจายเสียงให้พนักงานทุกคนได้ยินพร้อมกัน
   - พนักงานคนใดกด PTT -> เสียงออกอากาศที่วิทยุสื่อสาร และส่งเสียงไปให้เพื่อนร่วมทีมคนอื่นได้ยินด้วย
   - มีระบบ **PTT Floor Control / Lockout** ป้องกันการกดคีย์ชนกัน
3. **การเชื่อมต่อวิทยุแบบ Non-invasive (ไม่ต้องเจาะ/บัดกรีเครื่องวิทยุ):**
   - **ไม่ต้องใช้สาย COS จากวิทยุ:** ใช้ระบบ **Software VOX (Digital Audio Detection)** วัดระดับเสียงบน ESP32-S3
   - เชื่อมต่อแจ็ควิทยุภายนอกเพียงจุดเดียว (SPK, MIC, PTT, GND)
   - แยกกราวด์สัญญาณ PTT ด้วย Optocoupler ป้องกันสัญญาณ RF รบกวน
4. **ระบบ Optical S-Meter (นวัตกรรมอ่านหน้าจอด้วยกล้อง):**
   - กล้อง Mini USB UVC จ่อหน้าจอ LCD ของวิทยุสื่อสารในระยะประชิด
   - ESP32-S3 สแกนขีดสัญญาณ S-meter (ROI Threshold) แล้วแปลงเป็นตัวเลขส่งผ่าน WebSocket
   - แอป Android / หน้าเว็บ แสดงผลเป็น **เข็มวัดสัญญาณอนาล็อก (Analog Gauge)** หรือ **แถบ LED เสมือนจริง**
   - ประหยัดแบนด์วิดท์ลง 99.9% (ส่งข้อมูลเพียงไม่กี่ไบต์)
5. **พอร์ตกล้องภายนอก (External Camera Port):**
   - ใช้พอร์ต USB UVC แยกออกจากตัวกล่อง ลากสายได้ยาว 1–2 เมตร ทนทานต่อสัญญาณรบกวน RF จากวิทยุ

---

## 📁 โครงสร้างโฟลเดอร์โปรเจกต์ (Project Structure)

```
c:\POC-LINK_V2\
├── docs\
│   ├── HARDWARE_BOM.md          # รายการอุปกรณ์ ฮาร์ดแวร์ และลิงก์อ้างอิง
│   ├── SYSTEM_ARCHITECTURE.md   # ผังระบบ สถาปัตยกรรม และโปรโตคอลการสื่อสาร
│   └── PINOUT_WIRING.md         # ผังการต่อสาย GPIO และวงจรวิทยุ
├── firmware\                    # ซอร์สโค้ดฝั่ง ESP32-S3 (Arduino / ESP-IDF)
│   └── (กำลังพัฒนา)
└── app\                         # ซอร์สโค้ดฝั่ง Client (Android Application & Web UI)
    └── (กำลังพัฒนา)
```

---

## 🛠️ รายการอุปกรณ์ฮาร์ดแวร์หลัก (Core Hardware)

| อุปกรณ์ | หน้าที่ | รุ่น/สเปกที่แนะนำ |
| :--- | :--- | :--- |
| **MCU / Server** | ชิปประมวลผลหลัก | **ESP32-S3-DevKitC-1 N16R8** (16MB Flash, 8MB PSRAM, IPEX External Antenna, Dual Type-C) |
| **Wi-Fi Antenna** | เสาอากาศ Wi-Fi ภายนอก | สายแปลง IPEX to SMA Female + เสาอากาศ Wi-Fi 2.4GHz SMA |
| **Audio DAC** | ส่งเสียงไปไมค์วิทยุ | **PCM5102A I2S DAC** (บอร์ดสีม่วง มีช่อง 3.5mm LINE OUT) |
| **Audio IN & VOX** | รับเสียงจากลำโพงวิทยุ | วงจรลดทอน R-C (10kΩ x 2, 10uF x 1) เข้าขา ADC ของ ESP32-S3 |
| **PTT Controller** | สั่งกดคีย์ส่งวิทยุ | **Optocoupler PC817** (แยกกราวด์อิสระ) |
| **Camera Sensor** | กล้องอ่านหน้าจอ LCD | **Mini USB UVC Camera Module (HQ-USB-1080HD / 2MP)** เลนส์ M12 ปรับโฟกัสใกล้ได้ |
| **Camera Connector** | พอร์ตเสียบกล้องหน้ากล่อง | **Aviation Plug GX12 (4-Pin)** หรือ USB Panel Mount |
| **Power Supply** | ภาคจ่ายไฟ | Step-Down 5V (Mini-360 หรือ LM2596) หรือ อะแดปเตอร์ Type-C 5V 2A |

---

## 🚀 แผนการพัฒนา (Roadmap)

- [x] วิเคราะห์ความเป็นไปได้และเลือกอุปกรณ์ที่คุ้มค่าที่สุด
- [x] ออกแบบสถาปัตยกรรมระบบ Standalone และโปรโตคอลการสื่อสาร
- [x] สรุปรายการสั่งซื้ออุปกรณ์ฮาร์ดแวร์ (BOM)
- [x] ออกแบบหน้าจอ Web UI คอนโซลสไตล์ ICOM IC-2300 (ขีดสัญญาณ LCD + ตัวเลขความถี่ Optical OCR)
- [x] จัดทำโครงสร้างเฟิร์มแวร์ ESP32-S3 (FreeRTOS Dual-Core, WebSocket Server, LittleFS, I2S DAC, Software VOX)
- [ ] ติดตั้งและทดสอบร่วมกับบอร์ดฮาร์ดแวร์จริง (เมื่ออุปกรณ์มาถึง)
- [ ] พัฒนาฟังก์ชันอ่านขีดหน้าจอ S-Meter และ OCR ความถี่จากกล้อง USB UVC
- [ ] แพ็กเกจแอปพลิเคชัน Android (.apk) พร้อม Foreground Service และปุ่ม Volume PTT

