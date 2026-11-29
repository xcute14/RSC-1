import subprocess
import os

arduino_cli = r"C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
build_dir = r"C:\POC-LINK_V2\RSC1_ICOM\firmware\arduino\POC_LINK_V2\build\esp32.esp32s3"
sketch_dir = r"C:\POC-LINK_V2\RSC1_ICOM\firmware\arduino\POC_LINK_V2"
libraries = r"C:\Arduino\libraries"

build_cmd = [
    arduino_cli,
    "compile",
    "--fqbn",
    "esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,USBMode=hwcdc,CDCOnBoot=default,PartitionScheme=app3M_fat9M_16MB",
    "--libraries",
    libraries,
    "--build-path",
    build_dir,
    sketch_dir
]

print("Running arduino-cli compile...")
res = subprocess.run(build_cmd, capture_output=True, text=True)
if res.stdout:
    print(res.stdout[-1000:] if len(res.stdout) > 1000 else res.stdout)
if res.returncode != 0:
    print("Compile error:", res.stderr)
else:
    print("Compilation SUCCESS!")
