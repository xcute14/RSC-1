import requests
import time
import os

url = "http://192.168.1.245/update"
bin_paths = [
    r"C:\POC-LINK_V2\RSC1_ICOM\firmware\arduino\POC_LINK_V2\build\esp32.esp32s3\POC_LINK_V2.ino.bin"
]

bin_path = None
for p in bin_paths:
    if os.path.exists(p):
        bin_path = p
        break

if not bin_path:
    print("Error: Firmware binary not found!")
    exit(1)

print(f"Uploading firmware from {bin_path} to {url}...")
with open(bin_path, "rb") as f:
    files = {"update": ("POC_LINK_V2.ino.bin", f, "application/octet-stream")}
    try:
        r = requests.post(url, files=files, timeout=40)
        print("Response status:", r.status_code)
        print("Response body:", r.text)
    except Exception as e:
        print("Upload result:", e)

print("Waiting 6 seconds for ESP32-S3 to reboot...")
time.sleep(6)

for retry in range(12):
    try:
        r = requests.get("http://192.168.1.245/api/status", timeout=2)
        if r.status_code == 200:
            print("ESP32-S3 is BACK ONLINE! /api/status response:", r.json())
            break
    except Exception:
        pass
    time.sleep(1)
