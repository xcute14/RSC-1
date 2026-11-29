# ผังการต่อสายและกำหนดขา GPIO (Pinout & Wiring Diagram)
## POC LINK BOX Version 2 (ESP32-S3 N16R8)

เอกสารระบุการต่อสายระหว่างบอร์ด ESP32-S3, ชิปเสียง PCM5102A, วงจร VOX, Optocoupler PTT และกล้อง USB

---

## 1. การต่อบอร์ดเสียง PCM5102A (I2S DAC - ส่งเสียงไปวิทยุ)

| ขาบน PCM5102A | ต่อเข้ากับขา ESP32-S3 | รายละเอียด |
| :--- | :--- | :--- |
| **VIN** | **5V** (หรือ 3.3V) | ไฟเลี้ยงโมดูล |
| **GND** | **GND** | กราวด์ร่วม |
| **SCK** | **GND** | ต่อลงกราวด์เพื่อให้ชิปสร้าง Internal Clock เอง |
| **BCK** | **GPIO 4** | I2S Bit Clock (BCLK) |
| **DIN** | **GPIO 5** | I2S Data Out (DOUT) |
| **LCK** | **GPIO 6** | I2S Word Select / Left-Right Clock (WS) |
| **LINE OUT (แจ็ค 3.5mm)** | **แจ็ค MIC ของวิทยุ** | ส่งเสียงอนาล็อกเข้าไมค์วิทยุ |

---

## 2. วงจรรับเสียงจากวิทยุและตรวจจับ VOX (Audio IN - รับเสียงจากวิทยุ)

สัญญาณเสียงจากแจ็คลำโพงวิทยุ (SPK) มีแรงดันสูง ต้องลดทอนและต่อ Bias เข้าขา ADC ของ ESP32-S3:

```
[ แจ็คลำโพงวิทยุ SPK (+) ] ───||───┬───[ ตัวต้านทาน 10k ]───> ต่อเข้า GPIO 1 (ADC1_CH0)
                                10uF │
                                     ├───[ ตัวต้านทาน 10k ]───> ต่อเข้าไฟ 3.3V
                                     │
                                     └───[ ตัวต้านทาน 10k ]───> ต่อเข้า GND

[ แจ็คลำโพงวิทยุ SPK (-) ] ───────────────────────────────────> ต่อเข้า GND ร่วม
```

* **ขาที่ใช้งานบน ESP32-S3:** **GPIO 1 (ADC)** ทำหน้าที่อ่านค่าสัญญาณเสียงและคำนวณ Software VOX

---

## 3. วงจรสวิตช์กดคีย์วิทยุ (PTT Output via Optocoupler PC817)

```
[ ESP32-S3 ]                                  [ แจ็ควิดยุสื่อสาร ]
GPIO 2 ────[ ตัวต้านทาน 330Ω ]───► [ ขา 1: Anode ]
                                    PC817      [ ขา 4: Collector ] ──► ขา PTT วิทยุ (Pin 4)
GND    ──────────────────────────► [ ขา 2: Cathode ]
                                               [ ขา 3: Emitter ]   ──► ขา GND วิทยุ (Pin 7)
```

* **เมื่อสั่งออกอากาศ:** ESP32-S3 สั่ง `GPIO 2 = HIGH` -> ไฟใน PC817 ติด -> สวิตช์ขา 4-3 ลัดวงจร -> ขา PTT วิทยุถูกดึงลงกราวด์ -> วิทยุส่งออกอากาศทันที

---

## 4. พอร์ตกล้องภายนอก (USB Host UVC)

| ขาของกล้อง USB | ขาบนบอร์ด ESP32-S3 | รายละเอียด |
| :--- | :--- | :--- |
| **สายสีแดง (VCC 5V)** | **5V** | ไฟเลี้ยง 5V ให้กล้อง |
| **สายสีขาว (D-)** | **GPIO 19** | ขา USB D- (Native USB) |
| **สายสีเขียว (D+)** | **GPIO 20** | ขา USB D+ (Native USB) |
| **สายสีดำ (GND)** | **GND** | กราวด์ร่วม |

*(หรือเสียบผ่านพอร์ต Type-C ช่องที่เขียนว่า `USB` บนตัวบอร์ดโดยตรงผ่านหัวแปลง OTG)*

---

## 5. ตารางสรุปการใช้งานขา GPIO ทั้งหมด (GPIO Allocation)

| ขา GPIO | หน้าที่การทำงาน |
| :---: | :--- |
| **GPIO 2** | **PTT Control Output (ควบคุม Optocoupler PC817 สั่งส่งวิทยุ)** |
| **GPIO 4** | **I2S BCK (Bit Clock ไปยัง PCM5102A DAC)** |
| **GPIO 5** | **I2S DIN (Data Out เสียงไปยัง PCM5102A DAC)** |
| **GPIO 6** | **I2S LCK (Word Select ไปยัง PCM5102A DAC)** |
| **GPIO 8** | **I2S SCK / MCLK (4.096 MHz ไปยัง PCM1808 ADC)** |
| **GPIO 9** | **I2S BCK (1.024 MHz ไปยัง PCM1808 ADC)** |
| **GPIO 14** | **Camera MOSFET Power Enable (เปิด/ตัดไฟกล้อง USB)** |
| **GPIO 17** | **I2S WS / LRCK (16 kHz ไปยัง PCM1808 ADC)** |
| **GPIO 18** | **I2S DIN (รับเสียง Audio IN จาก PCM1808 ADC)** |
| **GPIO 19** | **USB D- (Native USB Host สำหรับกล้องอ่าน S-Meter)** |
| **GPIO 20** | **USB D+ (Native USB Host สำหรับกล้องอ่าน S-Meter)** |
| **GPIO 38** | **ปุ่มตั้งค่า Wi-Fi (Wi-Fi Config Button, Active LOW)** |
| **GPIO 39** | **ไฟ LED โหมดปล่อย Wi-Fi AP ตั้งค่า (Wi-Fi Setup / AP Mode Indicator)** |
| **GPIO 40** | **System Ready LED (ไฟ LED แสดงสถานะระบบ ESP32 พร้อมใช้งาน)** |
| **GPIO 41** | **TUNE UP (ควบคุม PC817 กดเลื่อนช่องวิทยุขึ้น)** |
| **GPIO 42** | **TUNE DOWN (ควบคุม PC817 กดเลื่อนช่องวิทยุลง)** |
| **GPIO 48** | **ไฟสถานะ LED RGB บนบอร์ด (เขียว: RX, แดง: TX, น้ำเงิน: Standby)** |
