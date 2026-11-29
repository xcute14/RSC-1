#ifndef SETUP_HTML_H
#define SETUP_HTML_H

#include <pgmspace.h>

const char SETUP_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="th">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>KCLINK RSC-1 - Hardware Network Setup (192.168.4.1)</title>
  <style>
    *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }
    body {
      background: #080c14;
      color: #f1f5f9;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
      display: flex;
      justify-content: center;
      align-items: center;
      min-height: 100vh;
      padding: 16px;
    }
    .card {
      background: #0f172a;
      border: 1px solid #1e293b;
      border-radius: 16px;
      padding: 24px 20px;
      max-width: 480px;
      width: 100%;
      box-shadow: 0 10px 30px rgba(0,0,0,0.85);
    }
    .header-tag {
      display: inline-block;
      font-size: 10px;
      font-weight: 800;
      letter-spacing: 0.8px;
      color: #38bdf8;
      background: rgba(56,189,248,0.12);
      border: 1px solid rgba(56,189,248,0.3);
      padding: 3px 8px;
      border-radius: 6px;
      margin-bottom: 8px;
      text-transform: uppercase;
    }
    h2 {
      margin: 0 0 4px;
      color: #f8fafc;
      font-size: 20px;
      font-weight: 900;
    }
    .sub {
      color: #94a3b8;
      font-size: 12px;
      margin: 0 0 16px;
      line-height: 1.45;
    }
    .status-badge {
      background: #060911;
      border: 1px solid #1e293b;
      border-radius: 8px;
      padding: 9px 12px;
      font-size: 11px;
      margin-bottom: 16px;
      display: flex;
      justify-content: space-between;
      align-items: center;
    }
    .sec-title {
      font-size: 12px;
      font-weight: 800;
      color: #38bdf8;
      letter-spacing: 0.5px;
      margin: 16px 0 10px;
      display: flex;
      align-items: center;
      gap: 6px;
      border-bottom: 1px solid #1e293b;
      padding-bottom: 6px;
    }
    .form-group {
      margin-bottom: 12px;
    }
    .form-label {
      display: block;
      font-size: 11px;
      font-weight: 700;
      color: #cbd5e1;
      margin-bottom: 5px;
    }
    .form-input {
      width: 100%;
      background: #060911;
      border: 1px solid #334155;
      border-radius: 8px;
      color: #f1f5f9;
      padding: 10px 12px;
      font-size: 13px;
      outline: none;
      transition: 0.2s;
    }
    .form-input:focus {
      border-color: #38bdf8;
      box-shadow: 0 0 0 2px rgba(56,189,248,0.25);
    }
    .btn {
      background: linear-gradient(135deg, #059669, #047857);
      border: none;
      color: #fff;
      font-weight: 800;
      padding: 12px;
      border-radius: 10px;
      font-size: 14px;
      width: 100%;
      cursor: pointer;
      transition: 0.2s;
      box-shadow: 0 4px 14px rgba(5,150,105,0.35);
      margin-top: 14px;
    }
    .btn:hover {
      filter: brightness(1.1);
    }
    .btn:disabled {
      opacity: 0.4;
      cursor: not-allowed;
      box-shadow: none;
    }
    .btn-scan {
      background: #1e293b;
      border: 1px solid #334155;
      color: #38bdf8;
      font-weight: 700;
      padding: 10px 14px;
      border-radius: 8px;
      font-size: 12px;
      cursor: pointer;
      white-space: nowrap;
      transition: 0.2s;
    }
    .btn-scan:hover {
      background: #334155;
    }
    .btn-toggle {
      background: #1e293b;
      border: 1px solid #334155;
      color: #f1f5f9;
      padding: 10px 12px;
      border-radius: 8px;
      font-size: 12px;
      cursor: pointer;
    }
    .switch-box {
      background: #060911;
      border: 1px solid #1e293b;
      border-radius: 10px;
      padding: 12px;
      margin-bottom: 6px;
    }
    .switch-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
    }
    .grid-2 {
      display: grid;
      grid-template-columns: 1fr 1fr;
      gap: 10px;
      margin-top: 12px;
      border-top: 1px dashed #334155;
      padding-top: 12px;
    }
    .links {
      display: flex;
      justify-content: space-between;
      margin-top: 20px;
      font-size: 12px;
      border-top: 1px solid #1e293b;
      padding-top: 14px;
    }
    .links a {
      color: #64748b;
      text-decoration: none;
      transition: 0.2s;
    }
    .links a:hover {
      color: #38bdf8;
    }
    .prog-wrap {
      background: #1e293b;
      border-radius: 8px;
      height: 10px;
      width: 100%;
      overflow: hidden;
      margin: 12px 0 6px;
      display: none;
    }
    .prog-bar {
      background: linear-gradient(90deg, #38bdf8, #10b981);
      height: 100%;
      width: 0%;
      transition: width 0.3s;
    }
    .status-msg {
      font-size: 12px;
      text-align: center;
      color: #38bdf8;
      min-height: 18px;
      font-weight: 600;
      margin-top: 6px;
    }
  </style>
</head>
<body>
  <div class="card">
    <div class="header-tag">KCLINK RSC-1 • HARDWARE SETUP</div>
    <h2>📶 ตั้งค่าการเชื่อมต่อกล่องลิ้ง</h2>

    <div class="status-badge">
      <span id="st-badge">กำลังตรวจสอบสถานะ...</span>
      <span id="st-ip" style="font-family:monospace; color:#38bdf8;">192.168.4.1</span>
    </div>

    <form id="net-form">
      <!-- 3.1 ตั้งค่า Wi-Fi บ้าน -->
      <div class="sec-title">
        <span>3.1</span> ตั้งค่า Wi-Fi บ้าน (Home Wi-Fi)
      </div>

      <div class="form-group">
        <label class="form-label">HOME SSID :</label>
        <div style="display:flex; gap:6px;">
          <input type="text" id="ssid" class="form-input" placeholder="กรอกชื่อ Wi-Fi บ้าน (2.4GHz)" required>
          <button type="button" id="btn-scan" class="btn-scan" onclick="scanWifi()">🔍 สแกน</button>
        </div>
        <select id="sel-scan" class="form-input" style="display:none; margin-top:6px; font-size:12px;" onchange="onSelWifi(this)">
          <option value="">-- เลือกชื่อ Wi-Fi ที่ค้นพบ --</option>
        </select>
      </div>

      <div class="form-group">
        <label class="form-label">Password :</label>
        <div style="display:flex; gap:6px;">
          <input type="password" id="pass" class="form-input" placeholder="•••••••• (เว้นว่างไว้หากไม่เปลี่ยนรหัส)">
          <button type="button" class="btn-toggle" onclick="togglePass()">👁️</button>
        </div>
      </div>

      <!-- 3.2 กำหนดค่า IP เครือข่าย -->
      <div class="sec-title" style="margin-top:18px;">
        <span>3.2</span> กำหนดค่า IP คงที่ (Static IP)
      </div>

      <div class="switch-box">
        <div class="switch-header">
          <div>
            <div style="font-size:12px; font-weight:700; color:#f1f5f9;">กำหนด IP คงที่ (Fix Static IP)</div>
            <div style="font-size:10px; color:#64748b;">ป้องกันเราเตอร์เปลี่ยน IP กล่อง เพื่อให้ Port Forwarding ตรงเป้าเสมอ</div>
          </div>
          <input type="checkbox" id="use-static" onchange="toggleStatic()" style="width:18px; height:18px; cursor:pointer; accent-color:#10b981;">
        </div>

        <div id="static-fields" class="grid-2" style="display:none;">
          <div>
            <label class="form-label" style="font-size:10px;">IP คงที่ (Static IP):</label>
            <input type="text" id="static-ip" class="form-input" placeholder="192.168.1.111" style="font-family:monospace; font-size:11px;">
          </div>
          <div>
            <label class="form-label" style="font-size:10px;">Subnet Mask:</label>
            <input type="text" id="subnet" class="form-input" placeholder="255.255.255.0" style="font-family:monospace; font-size:11px;">
          </div>
          <div>
            <label class="form-label" style="font-size:10px;">Gateway (เราเตอร์):</label>
            <input type="text" id="gateway" class="form-input" placeholder="192.168.1.1" style="font-family:monospace; font-size:11px;">
          </div>
          <div>
            <label class="form-label" style="font-size:10px;">DNS Server:</label>
            <input type="text" id="dns" class="form-input" placeholder="8.8.8.8" style="font-family:monospace; font-size:11px;">
          </div>
        </div>
      </div>

      <!-- 3.3 รหัสความปลอดภัย (Security Code) -->
      <div class="sec-title" style="margin-top:18px;">
        <span>3.3</span> รหัสความปลอดภัยเข้าใช้งานระบบ (Security Code)
      </div>

      <div class="form-group">
        <label class="form-label">รหัสความปลอดภัย (รองรับตัวเลข, A-Z, a-z, อักษรพิเศษ — ตัดช่องว่างอัตโนมัติ) :</label>
        <input type="text" id="sec-code" class="form-input" autocomplete="off" placeholder="เช่น KCLink@2026 (เว้นว่าง = ไม่ใช้รหัส)" oninput="this.value=this.value.replace(/\s+/g,'')">
        <div style="font-size:10px; color:#94a3b8; margin-top:4px; line-height:1.35;">
          🔐 ใช้ตรวจสอบสิทธิ์ผู้ใช้ทั้งหน้าเว็บและแอป Android ก่อนเข้าใช้งาน (เปลี่ยนได้ตลอดผ่านโหมด Wi-Fi AP นี้)
        </div>
      </div>

      <div class="prog-wrap" id="prog-wrap">
        <div class="prog-bar" id="prog-bar"></div>
      </div>
      <div class="status-msg" id="status-msg"></div>

      <button type="submit" id="btn-submit" class="btn">💾 บันทึกและเชื่อมต่อ Wi-Fi</button>
    </form>
  </div>

  <script>
    function togglePass() {
      const p = document.getElementById("pass");
      p.type = (p.type === "password") ? "text" : "password";
    }

    function toggleStatic() {
      const isStatic = document.getElementById("use-static").checked;
      document.getElementById("static-fields").style.display = isStatic ? "grid" : "none";
    }

    async function loadConfig() {
      try {
        const res = await fetch("/api/network");
        const d = await res.json();
        document.getElementById("ssid").value = d.ssid || "";
        document.getElementById("use-static").checked = !!d.use_static;
        document.getElementById("static-ip").value = d.static_ip || "192.168.1.111";
        document.getElementById("gateway").value = d.gateway || "192.168.1.1";
        document.getElementById("subnet").value = d.subnet || "255.255.255.0";
        document.getElementById("dns").value = d.dns || "8.8.8.8";
        if (typeof d.sec_code === "string") {
          document.getElementById("sec-code").value = d.sec_code;
        }
        toggleStatic();

        const badge = document.getElementById("st-badge");
        const ip = document.getElementById("st-ip");
        if (d.connected) {
          badge.innerHTML = '<span style="color:#34d399;">● เชื่อมต่อบ้านแล้ว: ' + d.ssid + '</span>';
          ip.innerText = d.current_ip;
        } else {
          badge.innerHTML = '<span style="color:#f59e0b;">● โหมดฮอตสปอต AP (KCLINK RSC-1)</span>';
          ip.innerText = d.ap_ip || "192.168.4.1";
        }
      } catch(e) {}
    }

    async function scanWifi() {
      const btn = document.getElementById("btn-scan");
      const sel = document.getElementById("sel-scan");
      btn.disabled = true;
      btn.innerText = "⏳ กำลังค้นหา...";
      try {
        const res = await fetch("/api/wifi/scan");
        const d = await res.json();
        sel.innerHTML = '<option value="">-- เลือก Wi-Fi ที่ค้นพบ (' + (d.networks ? d.networks.length : 0) + ') --</option>';
        if (d.networks && d.networks.length > 0) {
          d.networks.sort((a,b) => b.rssi - a.rssi);
          d.networks.forEach(net => {
            const opt = document.createElement("option");
            opt.value = net.ssid;
            opt.innerText = (net.auth ? "🔒 " : "🔓 ") + net.ssid + " (" + net.rssi + " dBm)";
            sel.appendChild(opt);
          });
          sel.style.display = "block";
        }
      } catch(e) {}
      finally {
        btn.disabled = false;
        btn.innerText = "🔍 สแกน";
      }
    }

    function onSelWifi(sel) {
      if (sel.value) document.getElementById("ssid").value = sel.value;
    }

    document.getElementById("net-form").addEventListener("submit", async function(e) {
      e.preventDefault();
      const ssid = document.getElementById("ssid").value.trim();
      const pass = document.getElementById("pass").value;
      const isStatic = document.getElementById("use-static").checked;
      const ip = document.getElementById("static-ip").value.trim();
      const gw = document.getElementById("gateway").value.trim();
      const sn = document.getElementById("subnet").value.trim();
      const dns = document.getElementById("dns").value.trim();
      const secCode = document.getElementById("sec-code").value.replace(/\s+/g, "");

      if (!ssid) { alert("กรุณาระบุชื่อ Wi-Fi บ้าน"); return; }

      const btn = document.getElementById("btn-submit");
      const progWrap = document.getElementById("prog-wrap");
      const progBar = document.getElementById("prog-bar");
      const msg = document.getElementById("status-msg");

      btn.disabled = true;
      progWrap.style.display = "block";
      progBar.style.width = "30%";
      msg.innerText = "กำลังบันทึกข้อมูลและรีบูตกล่อง...";

      const params = new URLSearchParams();
      params.append("ssid", ssid);
      params.append("pass", pass);
      params.append("use_static", isStatic ? "1" : "0");
      params.append("static_ip", ip);
      params.append("gateway", gw);
      params.append("subnet", sn);
      params.append("dns", dns);
      params.append("sec_code", secCode);

      try {
        await fetch("/api/network", { method: "POST", body: params });
      } catch(e) {}

      let count = 10;
      const timer = setInterval(() => {
        count--;
        const pct = Math.min(100, Math.round(((10 - count) / 10) * 100));
        progBar.style.width = pct + "%";
        msg.innerHTML = "✓ บันทึกสำเร็จ! กำลังเชื่อมต่อ Wi-Fi ใหม่ (" + count + " วินาที)...";
        if (count <= 0) {
          clearInterval(timer);
          const target = isStatic ? ip : window.location.hostname;
          window.location.href = "http://" + target + "/";
        }
      }, 1000);
    });

    loadConfig();
  </script>
</body>
</html>)rawliteral";

#endif // SETUP_HTML_H
