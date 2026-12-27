// สร้างอัตโนมัติจาก tools/embed_flash.py — อย่าแก้ไฟล์นี้ตรง ๆ
#pragma once
#include <pgmspace.h>
static const char FLASH_HTML[] PROGMEM =
R"NATFL(<!doctype html>
<html lang="th">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<meta name="theme-color" content="#000000">
<title>แฟลช ECU</title>
<style>
:root{--bg:#05080f;--card:#101826;--edge:#243247;--tx:#eef3fb;--dim:#8fa1bb;--cy:#18e0ff;--gr:#2bf25a;--yl:#ffe500;--rd:#ff3045;--or:#ff9a1f}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;background:var(--bg);color:var(--tx);font-family:system-ui,-apple-system,"Segoe UI",Roboto,"Noto Sans Thai",sans-serif}
body{padding:12px 12px 40px;max-width:560px;margin:0 auto;font-size:15px}
h1{font-size:19px;margin:4px 0 2px;letter-spacing:.3px}
.sub{color:var(--dim);font-size:12.5px;margin-bottom:10px}
.card{background:var(--card);border:1px solid var(--edge);border-radius:12px;padding:12px;margin:10px 0}
.card h2{font-size:14px;margin:0 0 8px;color:var(--cy);text-transform:uppercase;letter-spacing:.8px}
.row{display:flex;justify-content:space-between;gap:10px;padding:5px 0;border-bottom:1px dashed #1b283b}
.row:last-child{border:0}
.row span:first-child{color:var(--dim)}
.row b{font-variant-numeric:tabular-nums;text-align:right;word-break:break-all}
.mono{font-family:ui-monospace,Menlo,Consolas,monospace}
button{font:inherit;color:var(--tx);background:#18263b;border:1px solid var(--edge);border-radius:10px;padding:11px 14px;min-height:44px}
button.go{background:linear-gradient(#e0182d,#a60f1f);border-color:#ff5b6b;font-weight:700}
button.dry{background:#12324a;border-color:#2a89c9}
button.ok{background:#12401f;border-color:#2bf25a}
button:disabled{opacity:.35}
.btns{display:flex;gap:8px;flex-wrap:wrap;margin-top:10px}.btns button{flex:1;min-width:130px}
input[type=text]{width:100%;background:#0a111c;color:var(--tx);border:1px solid var(--edge);border-radius:8px;padding:9px;font:inherit;font-family:ui-monospace,Menlo,monospace}
label.f{display:block;color:var(--dim);font-size:12px;margin:8px 0 3px}
.two{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.bar{height:22px;border-radius:11px;background:#0a111c;border:1px solid var(--edge);overflow:hidden;margin:8px 0}
.bar i{display:block;height:100%;width:0;background:linear-gradient(90deg,#0a7cff,#18e0ff 60%,#2bf25a);transition:width .25s}
.pct{font-size:54px;font-weight:800;line-height:1;font-variant-numeric:tabular-nums}
.pct small{font-size:24px;color:var(--dim)}
.chip{display:inline-block;padding:3px 10px;border-radius:99px;font-size:12px;font-weight:700;background:#1a2638;color:var(--dim)}
.chip.prep,.chip.erase,.chip.finish{background:#4a3a05;color:var(--yl)}.chip.write{background:#073a52;color:var(--cy)}
.chip.done{background:#0b3d1a;color:var(--gr)}.chip.error,.chip.abort{background:#4a0b14;color:var(--rd)}
.msg{margin-top:8px;padding:9px;border-radius:8px;background:#0a111c;border:1px solid var(--edge);font-size:13.5px}
.msg.err{border-color:var(--rd);color:#ffb4bc}.msg.ok{border-color:var(--gr);color:#b8ffcb}
.warn{color:var(--or);font-size:13px;line-height:1.5}
.chk{display:flex;gap:9px;align-items:flex-start;padding:7px 0;font-size:14px}.chk input{width:22px;height:22px;margin-top:1px;flex:none}
.up{display:none}.fileBtn{display:block;text-align:center;border:2px dashed var(--edge);border-radius:12px;padding:16px;color:var(--cy);cursor:pointer}
.top{display:flex;justify-content:space-between;align-items:center}
a{color:var(--cy)}
.log{max-height:130px;overflow:auto;font-size:12px;color:var(--dim);font-family:ui-monospace,Menlo,monospace;white-space:pre-wrap}
.hide{display:none!important}
</style>
</head>
<body>
<div class="top"><h1>⚡ แฟลช ECU ผ่าน Wi-Fi</h1><a href="/">← ตั้งค่า</a></div>
<div class="sub" id="top">กำลังเชื่อมต่อเกจ…</div>

<div class="card" id="cUp">
  <h2>1 · ไฟล์ (.bin)</h2>
  <label class="fileBtn" for="file" id="fileLbl">แตะเพื่อเลือกไฟล์ .bin จากมือถือ</label>
  <input class="up" type="file" id="file" accept=".bin,.BIN,.rom,.hex,application/octet-stream">
  <div class="bar hide" id="upBar"><i id="upFill"></i></div>
  <div class="sub" id="upMsg" style="margin:6px 0 0"></div>
  <div class="sub" id="fileInfo" style="margin:4px 0 0">ยังไม่มีไฟล์ในเกจ</div>
  <div class="btns"><button class="dry" id="bClear" disabled>ล้างไฟล์ในเกจ</button></div>
  <div class="sub" id="idWarn" style="margin:4px 0 0;color:#ffb020;display:none"></div>
</div>

<div class="card" id="cGo">
  <h2>2 · เริ่มแฟลช</h2>
  <div class="warn">⚠ แฟลชผิดไฟล์/ไฟตกระหว่างเขียน อาจทำให้กล่องใช้ไม่ได้ ใช้ได้กับกล่องรุ่นเดียวกับที่โปรแกรมแฟลชเดิมใช้ (ตรวจ ID ในไฟล์ให้ตรงรุ่น)</div>
  <div class="btns"><button class="dry" id="bDry" disabled>ซ้อม (ไม่ส่งเข้า ECU)</button><button class="go" id="bGo" disabled>เริ่มแฟลชจริง</button></div>
  <div class="sub" style="margin-top:8px">หน้าแฟลชบนจอเกจจะขึ้นเองเฉพาะตอนกดแฟลชจากหน้านี้เท่านั้น</div>
  <div class="msg err hide" id="goErr"></div>
</div>

<div class="card" id="cRun">
  <div class="top"><h2 style="margin:0">สถานะ</h2><span class="chip" id="phase">IDLE</span></div>
  <div class="pct"><span id="pct">0</span><small>%</small></div>
  <div class="bar"><i id="fill"></i></div>
  <div class="row"><span>บล็อก</span><b id="rBlk">--</b></div>
  <div class="row"><span>ที่อยู่ที่กำลังเขียน</span><b class="mono" id="rAddr">--</b></div>
  <div class="row"><span>เช็คซัมบล็อกนี้</span><b class="mono" id="rCk">--</b></div>
  <div class="row"><span>เช็คซัมไฟล์ / CRC32</span><b class="mono" id="rSum">--</b></div>
  <div class="row"><span>Start Offset</span><b class="mono" id="rOff">--</b></div>
  <div class="row"><span>เวลา / เหลือ</span><b id="rTime">--</b></div>
  <div class="row"><span>ส่งซ้ำ</span><b id="rRetry">0</b></div>
  <div class="row"><span>สถานะ ECU</span><b class="mono" id="rSt">--</b></div>
  <div class="row"><span>แบตเตอรี่</span><b id="rBat">--</b></div>
  <div class="msg" id="rMsg">พร้อม</div>
  <div class="btns"><button id="bAbort" class="hide">ยกเลิก (ก่อนลบเท่านั้น)</button><button id="bAck" class="ok hide">ปิดผลลัพธ์</button></div>
  <div class="log" id="log"></div>
</div>

<script>/* ระบบสองภาษา EN / TH ของแอป (ไฟล์นี้ต้องโหลดก่อนไฟล์อื่น)
   - T("ข้อความไทย")  : โหมด EN คืนคำอังกฤษ , โหมด TH คืนข้อความเดิม
   - FW("ENGLISH")    : แปลข้อความภาษาอังกฤษที่เฟิร์มแวร์ส่งมา (สถานะแฟลช/รหัสเสีย/ข้อผิดพลาด) เป็นไทยเมื่ออยู่โหมด TH
   - ภาษาเก็บใน localStorage "nat.lang" ; เปลี่ยนภาษาแล้วเกจเปลี่ยนตาม (P lang) และถ้าเปลี่ยนที่เกจ แอปก็เปลี่ยนตาม */
const LANG = (() => { try { const v = localStorage.getItem("nat.lang"); if (v === "en" || v === "th") return v; } catch (e) {} return "th"; })();
const I18N_EN = {"  /  เหลือ ~":"  /  left ~"," · แบต ":" · batt "," ไบต์":" bytes"," ไบต์)":" bytes)","1 · ไฟล์ (.bin)":"1 · File (.bin)","2 · เริ่มแฟลช":"2 · Start flash","ECU ออนไลน์":"ECU online","ECU ไม่ได้ต่อ":"ECU not connected","การเชื่อมต่อขาดระหว่างอัปโหลด":"Connection lost during upload","กำลังอัปโหลด…":"Uploading…","กำลังเชื่อมต่อ":"Connecting","กำลังเชื่อมต่อเกจ…":"Connecting to gauge…","ขอยกเลิก":"Cancel requested","ค่า)NATFL"
R"NATFL(":"Value","ซ้อม (ไม่ส่งเข้า ECU)":"Dry run (nothing sent to ECU)","ตั้งค่า":"Settings","ต่อ Wi-Fi ":"Join Wi-Fi ","ที่อยู่ที่กำลังเขียน":"Address being written","บล็อก":"Block","ปิด":"Off","ปิดผลลัพธ์":"Dismiss result","พร้อม":"Ready","มือถือ":"Phone","ยกเลิก":"Cancel","ยกเลิก (ก่อนลบเท่านั้น)":"Cancel (before erase only)","ยังไม่มีไฟล์ในเกจ":"No file on the gauge yet","ลบ":"Delete","ว่าง":"Idle","สถานะ":"Status","สถานะ ECU":"ECU status","ส่งซ้ำ":"Resend","หน้าแฟลชบนจอเกจจะขึ้นเองเฉพาะตอนกดแฟลชจากหน้านี้เท่านั้น":"The flash page on the gauge screen appears by itself only when you start a flash from this page","อัตโนมัติ":"Auto","อัปโหลดสำเร็จ":"Upload successful","อัปโหลดไฟล์ ":"Upload file ","อัปโหลดไม่สำเร็จ: ":"Upload failed: ","เกจพร้อม":"Gauge ready","เชื่อมต่อเกจไม่ได้":"Cannot connect to the gauge","เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจแล้วหน้านี้จะต่อให้เอง":"Cannot connect to the gauge — join the gauge's Wi-Fi and this page will reconnect by itself","เช็คซัมบล็อกนี้":"This block's checksum","เช็คซัมไฟล์ / CRC32":"File checksum / CRC32","เริ่มซ้อม (ไม่ส่งเข้า ECU)":"Start dry run (nothing sent to ECU)","เริ่มแฟลชจริง":"Start real flash","เริ่มไม่ได้: ":"Cannot start: ","เวลา":"Time","เวลา / เหลือ":"Time / remaining","แตะเพื่อเลือกไฟล์ .bin จากมือถือ":"Tap to choose a .bin file from the phone","แบต":"Batt","แบตเตอรี่":"Battery","แฟลช ECU":"Flash ECU","แฟลช ECU ผ่าน Wi-Fi":"Flash ECU over Wi-Fi","โหมดซ้อม":"Dry run","ใหม่":"New","ไฟล์ในเกจ: ":"File on gauge: ","ไฟล์ใหญ่เกิน 512 KB":"File larger than 512 KB","ไม่":"No","ไม่สำเร็จ":"Failed","ไม่สำเร็จ: ":"Failed: ","← ตั้งค่า":"← Settings","⚠ แฟลชผิดไฟล์/ไฟตกระหว่างเขียน อาจทำให้กล่องใช้ไม่ได้ ใช้ได้กับกล่องรุ่นเดียวกับที่โปรแกรมแฟลชเดิมใช้ (ตรวจ ID ในไฟล์ให้ตรงรุ่น)":"⚠ Flashing the wrong file / power loss while writing can brick the ECU. Use only with the same ECU model your original flashing program uses (check the ID in the file matches the model)","⚡ แฟลช ECU ผ่าน Wi-Fi":"⚡ Flash ECU over Wi-Fi","ใช้ ":"Used ","ล้างไฟล์ในเกจ":"Clear file on gauge","ล้างไฟล์":"Clear file","ล้างไฟล์ในเกจแล้ว":"File on gauge cleared","ล้างไฟล์ไม่สำเร็จ":"Could not clear the file","ล้างไฟล์ที่อยู่ในเกจ? ต้องอัปโหลดใหม่ก่อนแฟลชครั้งต่อไป":"Clear the file on the gauge? Upload again before the next flash."};
const FW_TH = {"IDLE":"ว่าง","PREPARE":"เตรียม","ERASE":"ลบ","WRITE":"เขียน","FINISH":"ปิดงาน","DONE":"เสร็จ","ERROR":"ผิดพลาด","ABORTED":"ยกเลิก","FLASH ECU":"แฟลช ECU","BLOCK":"บล็อก","TIME":"เวลา","CLOSE":"ปิด","DRY RUN":"โหมดซ้อม","START OFFSET":"จุดเริ่ม (Offset)","CHECKSUM  CRC32":"เช็คซัม  CRC32","ADDR  BLOCK CK":"ที่อยู่  เช็คบล็อก","FILE  FILE ID":"ไฟล์  รหัสไฟล์","RETRY  ECU STATUS":"ส่งซ้ำ  สถานะ ECU","READY - START FROM PHONE":"พร้อม - สั่งเริ่มจากมือถือ","NO FILE - UPLOAD FROM PHONE":"ไม่มีไฟล์ - อัปโหลดจากมือถือ","DO NOT POWER OFF":"ห้ามปิดเครื่อง","PHONE: Wi-Fi > 192.168.4.1/flash":"มือถือ: ต่อ Wi-Fi > 192.168.4.1/flash","1  ECU MATCH":"1  ตรงกับ ECU","2  XML TABLE":"2  ตาราง XML","0  LED METER":"0  มิเตอร์ LED","AFR = 20 - 0.17857 x BYTE":"AFR = 20 - 0.17857 x ไบต์","O2 0-1.5 V (LED METER)":"O2 0-1.5 V (มิเตอร์ LED)","1 JOIN WI-FI":"1 ต่อ Wi-Fi","2 OPEN APP":"2 เปิดแอป","QR ERROR":"QR ผิดพลาด","AUTO GIORNO":"ออโต้ Giorno","REC ON":"บันทึก: เปิด","INJ TABLE":"ตาราง INJ","AF TABLE":"ตาราง AF","IGT TABLE":"ตาราง IGT","RECORDING ALL MAPS":"กำลังบันทึกทุกแมพ","NO DATA":"ไม่มีข้อมูล","READING":"กำลังอ่าน","READING...":"กำลังอ่าน...","PEAK":"พีค","STATUS":"สถานะ","UNKNOWN (see manual)":"ไม่ทราบ (ดูคู่มือ)","MAP LOW":"MAP ต่ำ","MAP HIGH":"MAP สูง","ECT LOW":"ECT ต่ำ","ECT HIGH":"ECT สูง","TPS LOW":"TPS ต่ำ","TPS HIGH":"TPS สูง","IAT LOW":"IAT ต่ำ","IAT HIGH":"IAT สูง","SPEED SENSOR":"เซนเซอร์ความเร็ว","INJECTOR #1":"หัวฉีด #1","BANK ANGLE LOW":"มุมล้มต่ำ","BANK ANGLE":"เซนเซอร์มุมล้ม","OVER HEATING":"เครื่องร้อนเกิน","MAP SENSOR":"เซนเซอร์ MAP","MAP PERFORMANCE":"สมรรถนะ MAP","BARO SENSOR":"เซนเซอร์ BARO","ECT SENSOR":"เซนเซอร์ ECT","TPS SENSOR":"เซนเซอร์ TPS","IAT SENSOR":"เซนเซอร์ IAT","CMP SIGNAL":"สัญญาณ CMP","CKP SIGNAL":"สัญญาณ CKP","O2 SENSOR":"เซนเซอร์ O2","O2 HEATER":"ฮีตเตอร์ O2","SERIAL COMM":"การสื่อสารอนุกรม","IGN COIL #1":"คอยล์จุดระเบิด #1","BUSY":"ไม่ว่าง","FAILED":"ล้มเหลว","STARTING":"กำลังเริ่ม","NO FILE":"ไม่มีไฟล์","NOT ENOUGH RAM":"หน่วยความจำไม่พอ","BAD RANGE / EMPTY":"ช่วงข้อมูลผิด / ว่าง","BAD RANGE / EMPTY FILE":"ช่วงข้อมูลผิด / ไฟล์ว่าง","BATTERY LOW (<9.5V)":"แบตต่ำ (<9.5V)","ENGINE MUST BE OFF":"ต้องดับเครื่องยนต์ก่อน","ECU ID NOT READ (CONNECT FIRST)":"ยังไม่ได้อ่านรหัส ECU (ต่อก่อน)","ECU NOT IN FLASH LIST":"ECU ไม่อยู่ในรายการแฟลช","START 0x0 ECU NOT SUPPORTED YET":"ECU เริ่ม 0x0 ยังไม่รองรับ","ECU FLASH SIZE UNCONFIRMED":"ยังไม่ยืนยันขนาดแฟลช ECU","NEED 64KB FILE @ START 8000":"ต้องใช้ไฟล์ 64KB เริ่มที่ 8000","ECU ARMED - START REAL FLASH OR IGN OFF":"ECU เตรียมแล้ว - เริ่มแฟลชจริงหรือปิดกุญแจ","ARM EXPIRED - IGN OFF 10s THEN ON":"หมดเวลาเตรียม - ปิดกุญแจ 10 วิ แล้วเปิด","ARMING - UNLOCK ECU":"กำลังเตรียม - ปลดล็อก ECU","ARMED - PRESS START":"เตรียมแล้ว - กดเริ่ม","CONNECT (DRY)":"ต่อ (ซ้อม)","ERASE (DRY)":"ลบ (ซ้อม)","WRITING (DRY)":"เขียน (ซ้อม)","FINALIZE (DRY)":"ปิดงาน (ซ้อม)","DRY RUN OK - NOTHING SENT":"ซ้อมสำเร็จ - ไม่ได้ส่งอะไร","FILE OUT OF ECU RANGE (OFFSET/BASE?)":"ไฟล์เกินช่วง ECU (Offset/Base?)","CONNECT ECU":"กำลังต่อ ECU","ERASING... WAIT":"กำลังลบ... รอ","WRITING":"กำลังเขียน","WAIT ECU RESTART":"รอ ECU รีสตาร์ท","DONE - IGN OFF 10s THEN ON":"เสร็จ - ปิดกุญแจ 10 วิ แล้วเปิด","DONE - IGN OFF 10s THEN ON (NO STATUS REPLY)":"เสร็จ - ปิดกุญแจ 10 วิ แล้วเปิด (ไม่มีสถานะตอบกลับ)","ABORTED (ECU NOT ERASED)":"ยกเลิก (ECU ยังไม่ถูกลบ)","NO ECU REPLY (CHECK K-LINE)":"ECU ไม่ตอบ (เช็คสาย K-Line)","FINALIZE FAILED (DATA WRITTEN)":"ปิดงานไม่สำเร็จ (เขียนข้อมูลแล้ว)","ECU not connected":"ยังไม่ได้ต่อ ECU","Reading codes...":"กำลังอ่านรหัส...","Clearing codes...":"กำลังลบรหัส...","Codes cleared OK":"ลบรหัสสำเร็จ","Clear failed":"ลบไม่สำเร็จ","Resetting ECU...":"กำลังรีเซ็ต ECU...","ECU reset OK":"รีเซ็ต ECU สำเร็จ","Reset failed":"รีเซ็ตไม่สำเร็จ","Read failed (no ECU reply)":"อ่านไม่สำเร็จ (ECU ไม่ตอบ)","NOT CONFIRMED":"ยังไม่ได้ยืนยัน","UPLOAD FAILED (TOO BIG / FS FULL?)":"อัปโหลดไม่สำเร็จ (ไฟล์ใหญ่เกิน / หน่วยความจำเต็ม?)","UPLOAD FAILED (WRONG SIZE / FS FULL?)":"อัปโหลดไม่สำเร็จ (ขนาดไม่ตรง / หน่วยความจำเต็ม?)","BUSY (FLASHING ECU)":"ไม่ว่าง (กำลังแฟลช ECU)","ERR":"ผิดพลาด","Bank Angle Sensor Low":"เซนเซอร์มุมล้ม ต่ำ","ECU Memory (EPROM) Error":"หน่วยความจำ ECU (EPROM) ผิดพลาด","Engine Coolant Temp Sensor Circuit High":"วงจรเซนเซอร์อุณหภูมิน้ำหล่อเย็น สูง","Engine Coolant Temp Sensor Circuit Low":"วงจรเซนเซอร์อุณหภูมิน้ำหล่อเย็น ต่ำ","Idle Air Control Valve (IACV)":"วาล์วควบคุมอากาศรอบเดินเบา (IACV)","Injector #1 Circuit":"วงจรหัวฉีด #1","Intake Air Temp Sensor Circuit High":"วงจรเซนเซอร์อุณหภูมิอากาศไอดี สูง","Intake Air Temp Sensor Circuit Low":"วงจรเซนเซอร์อุณหภูมิอากาศไอดี ต่ำ","MAP Sensor Circuit High":"วงจรเซนเซอร์ MAP สูง","MAP Sensor Circuit Low":"วงจรเซนเซอร์ MAP ต่ำ","Over )NATFL"
R"NATFL(Heating":"เครื่องร้อนเกิน","Throttle Position Sensor Circuit High":"วงจรเซนเซอร์ตำแหน่งลิ้นเร่ง สูง","Throttle Position Sensor Circuit Low":"วงจรเซนเซอร์ตำแหน่งลิ้นเร่ง ต่ำ","Vehicle Speed Sensor":"เซนเซอร์ความเร็วรถ","NO SD CARD":"ไม่พบการ์ด SD","SD BUSY":"SD ไม่ว่าง (ลองใหม่)","SD READ ERROR":"อ่านการ์ด SD ไม่ได้","BAD NAME":"ชื่อไฟล์ไม่ถูกต้อง","FILE NOT FOUND":"ไม่พบไฟล์","DELETE FAILED":"ลบไม่สำเร็จ","RENAME FAILED":"เปลี่ยนชื่อไม่สำเร็จ","NAME ALREADY EXISTS":"มีชื่อนี้อยู่แล้ว","EMPTY FILE":"ไฟล์ว่าง","FILE TOO BIG (>512KB)":"ไฟล์ใหญ่เกิน 512 KB","GAUGE STORAGE ERROR":"หน่วยเก็บของเกจผิดพลาด","COPY TO GAUGE FAILED":"คัดลอกเข้าเกจไม่สำเร็จ","BAD FILE (NOT AN ECU ROM?)":"ไฟล์ไม่ใช่รอมของ ECU?","CANNOT CREATE FILE":"สร้างไฟล์ในการ์ดไม่ได้","UPLOAD ABORTED":"อัปโหลดถูกยกเลิก","WRITE FAILED (TOO BIG OR CARD FULL)":"เขียนไม่สำเร็จ (ไฟล์ใหญ่เกินหรือการ์ดเต็ม)"};
const FW_PAT = [["UNLOCK - WAIT ECU *","ปลดล็อก - รอ ECU *"],["UNLOCK FAILED (*)","ปลดล็อกไม่สำเร็จ (*)"],["PREP FAILED * - RETRY","เตรียมไม่สำเร็จ * - ลองใหม่"],["STAGE * NOT REACHED","ไปไม่ถึงขั้น *"],["BLOCK * FAILED - REFLASH NOW","บล็อก * ล้มเหลว - แฟลชซ้ำทันที"],["FINALIZING *","กำลังปิดงาน *"],["Read OK: *","อ่านสำเร็จ: *"],["ERROR * PX","ผิดพลาด * พิกเซล"],["O2 BYTE *","ไบต์ O2 *"],["NOW  *","ตอนนี้  *"],["*  RECOVERY OK","*  กู้คืนสำเร็จ"],["*  RECOVERY ERR","*  กู้คืนผิดพลาด"]];
const UI_TH = {"Battery":"แบตเตอรี่","Fuel Pump":"ปั๊มน้ำมัน","Sensors":"เซนเซอร์","Fuel Trim":"ค่าชดเชยน้ำมัน (Fuel Trim)","Home":"หน้าหลัก","GPS Speed":"ความเร็ว GPS","TPS Graph":"กราฟ TPS","RPM Graph":"กราฟ RPM","O2 Graph":"กราฟ O2","O2 Sensor":"เซนเซอร์ O2","AF Map":"แมพ AF","AF Table":"ตาราง AF","3D Map":"แมพ 3 มิติ","ONLINE":"ออนไลน์","IDLE":"ว่าง","MODE":"โหมด","PEAK":"พีค","ECU : Offline":"ECU : ออฟไลน์","ECU : Online":"ECU : ออนไลน์"};
function T(s) { if (LANG !== "en") return s; const v = I18N_EN[s]; return v === undefined ? s : v; }
function FW(s) {
  if (LANG !== "th" || !s || typeof s !== "string") return s;
  const v = FW_TH[s]; if (v !== undefined) return v;
  for (const p of FW_PAT) {
    const i = p[0].indexOf("*"), pre = p[0].slice(0, i), suf = p[0].slice(i + 1);
    if (s.length >= pre.length + suf.length && s.startsWith(pre) && s.endsWith(suf)) {
      const mid = s.slice(pre.length, s.length - suf.length), j = p[1].indexOf("*");
      return p[1].slice(0, j) + FWMID(mid) + p[1].slice(j + 1);
    }
  }
  return s;
}
function FWMID(m) { return m.replace(/\bnow\b/g, "ปัจจุบัน").replace(/\bhistory\b/g, "ประวัติ"); }
/* แปลข้อความใน HTML (โหมด EN) : ข้อความ + aria-label/placeholder/title ; ดักข้อความที่ถูกเพิ่มภายหลังด้วย */
const I18N_TH = /[\u0E00-\u0E7F]/;
function i18nNode(n) {
  if (n.nodeType === 3) {
    const v = n.nodeValue;
    if (LANG === "en") { if (!I18N_TH.test(v)) return; const k = v.trim(), e = I18N_EN[k]; if (e !== undefined) n.nodeValue = v.replace(k, e); }
    else { const k = v.trim(), e = UI_TH[k]; if (e !== undefined) n.nodeValue = v.replace(k, e); }     // โหมด TH : ป้ายอังกฤษทั่วไปของแอป -> ไทย (คำเทคนิค RPM/TPS/AFR คงเดิม)
  } else if (n.nodeType === 1) {
    if (LANG === "en") for (const a of ["aria-label", "placeholder", "title", "alt"]) { const v = n.getAttribute(a); if (v && I18N_TH.test(v)) { const e = I18N_EN[v.trim()]; if (e !== undefined) n.setAttribute(a, e); } }
    const tg = n.nodeName; if (tg === "SCRIPT" || tg === "STYLE") return;
    for (let c = n.firstChild; c; c = c.nextSibling) i18nNode(c);
  }
}
function i18nBoot() {
  document.documentElement.lang = LANG;
  document.title = T(document.title);
  i18nNode(document.body);
  new MutationObserver(ms => { for (const m of ms) { m.addedNodes.forEach(i18nNode); if (m.type === "characterData") i18nNode(m.target); } })
    .observe(document.body, { childList: true, subtree: true, characterData: true });
}
</script>
<script>
"use strict";
const $=s=>document.querySelector(s), $$=s=>Array.from(document.querySelectorAll(s));
const hex=(v,n)=>"0x"+Number(v).toString(16).toUpperCase().padStart(n||4,"0");
const mmss=ms=>{ms=Math.max(0,Math.round(ms/1000));return String(Math.floor(ms/60)).padStart(2,"0")+":"+String(ms%60).padStart(2,"0")};
let S=null, info=null, lastPhase="", lastMsg="", busy=false;
async function jf(u,o){const r=await fetch(u,o);return r.json()}
function log(t){const l=$("#log");l.textContent+=new Date().toTimeString().slice(0,8)+"  "+t+"\n";l.scrollTop=l.scrollHeight}
function paramQ(){return ""}   // Start Offset / Base = อัตโนมัติเสมอ (เกจคำนวณเอง)
function showInfo(i){
  info=i; const ok=i&&i.loaded;
  $("#fileInfo").textContent=ok?T("ไฟล์ในเกจ: ")+i.size.toLocaleString("en-US")+T(" ไบต์")+((i.fid&&i.fid!=="--")?" · "+i.fid:""):T("ยังไม่มีไฟล์ในเกจ");
  updGo();
}
function updGo(){
  const act=S&&["prep","erase","write","finish"].includes(S.phase);
  const ok=info&&info.loaded&&info.blocks>0&&(info.ok!==0);
  $("#bGo").disabled=!(ok&&!act&&!busy); $("#bDry").disabled=!(ok&&!act&&!busy);
  $("#bClear").disabled=!(info&&info.loaded&&!act&&!busy);
  $("#cUp").style.opacity=$("#cGo").style.opacity=act?.45:1;
}
async function calc(){ try{ showInfo(await jf("/flash/info")); }catch(e){ $("#upMsg").textContent=T("เชื่อมต่อเกจไม่ได้"); } }
$("#file").onchange=()=>{
  const f=$("#file").files[0]; if(!f)return;
  if(f.size>524288){$("#upMsg").textContent=T("ไฟล์ใหญ่เกิน 512 KB");return}
  $("#fileLbl").textContent=f.name+"  ("+f.size.toLocaleString("en-US")+T(" ไบต์)");
  const fd=new FormData(); fd.append("file",f,"flash.bin");
  const x=new XMLHttpRequest(); x.open("POST","/flash/upload");
  $("#upBar").classList.remove("hide"); $("#upFill").style.width="0";
  x.upload.onprogress=e=>{ if(e.lengthComputable)$("#upFill").style.width=(e.loaded*100/e.total)+"%" };
  x.onload=async()=>{ let r={}; try{r=JSON.parse(x.responseText)}catch(e){}
    $("#upMsg").textContent=r.ok?T("อัปโหลดสำเร็จ"):T("อัปโหลดไม่สำเร็จ: ")+(FW(r.err)||x.status); if(r.ok){ log(T("อัปโหลดไฟล์ ")+f.name); await calc();} };
  x.onerror=()=>{$("#upMsg").textContent=T("การเชื่อมต่อขาดระหว่างอัปโหลด")};
  $("#upMsg").textContent=T("กำลังอัปโหลด…"); x.send(fd);
};
$("#bClear").onclick=async()=>{
  if(!confirm(T("ล้างไฟล์ที่อยู่ในเกจ? ต้องอัปโหลดใหม่ก่อนแฟลชครั้งต่อไป")))return;
  busy=true; updGo();
  try{ await jf("/flash/delete",{method:"POST"}); const i=await jf("/flash/info"); showInfo(i);
    if(!i.loaded){ $("#file").value=""; $("#fileLbl").textContent=T("แตะเพื่อเลือกไฟล์ .bin จากมือถือ"); $("#upBar").classList.add("hide"); $("#idWarn").style.display="none"; log(T("ล้างไฟล์ในเกจแล้ว")); }
    $("#upMsg").textContent=i.loaded?T("ล้างไฟล์ไม่สำเร็จ"):T("ล้างไฟล์ในเกจแล้ว"); }
  catch(e){ $("#upMsg").textContent=T("เชื่อมต่อเกจไม่ได้"); }
  busy=false; poll(true);
};
async function start(dry){
  busy=true; updGo(); $("#goErr").classList.add("hide");
  const q=paramQ(); const body="confirm=FLASH&dry="+(dry?1:0)+(q?"&"+q:"");
  try{ const r=await jf("/flash/start",{method:"POST",headers:{"Content-Type":"application/x-www-form-urlencoded"},body});
    if(!r)NATFL"
R"NATFL(.ok){$("#goErr").textContent=T("เริ่มไม่ได้: ")+FW(r.err);$("#goErr").classList.remove("hide")} else log(dry?T("เริ่มซ้อม (ไม่ส่งเข้า ECU)"):T("เริ่มแฟลชจริง")); }
  catch(e){$("#goErr").textContent=T("เชื่อมต่อเกจไม่ได้");$("#goErr").classList.remove("hide")}
  busy=false; poll(true);
}
$("#bGo").onclick=()=>start(false); $("#bDry").onclick=()=>start(true);
$("#bAbort").onclick=async()=>{await jf("/flash/abort",{method:"POST"});log(T("ขอยกเลิก"))};
$("#bAck").onclick=async()=>{await jf("/flash/ack",{method:"POST"});poll(true)};
function render(s){
  if(s.lang!==undefined){ const gl=s.lang?"th":"en"; if(gl!==LANG){ try{localStorage.setItem("nat.lang",gl);localStorage.setItem("nat.gl",s.lang?"1":"0")}catch(e){} location.reload(); return } }
  S=s; const act=["prep","erase","write","finish"].includes(s.phase), fin=["done","error","abort"].includes(s.phase);
  { const PN={"01033E0D01":"38770-K73-TC1","0102580D01":"38770-K73-T32","0106270D01":"38770-K3F-T41","0101B30D01":"38770-KYZ-T41","0102AD1801":"38770-K73-M41","01034F1801":"38770-K3F-T01","01047B0D01":"38770-K3F-T01","0105550D01":"38770-K2J-TH1","01040F0D01":"38770-K2J-T01","01034C0D01":"38770-K58-TC2","0102B90D01":"38770-K58-T81/TC0","0101880D01":"38770-K03-H01","01034C0D11":"38770-K58M-TC1","01062C0D01":"38770-K2J-TQ1","0101C60D01":"K16-B61","0101B00D01":"38770-K16-B61","0105EB0D01":"38770-K2E-T31","01047E0D01":"38770-K2E-T11","01030E0501":"38770-K0G-962","0102B50D01":"38770-K76-T62","0102130D01":"38770-K26-B02","0102130501":"38770-K26-B13","0102570501":"38770-K26-C31","0103250F11":"38770-K45-NA1","0103420D01":"38770-K45-NA1","0101B10F01":"38770-K45-N01","0102040F01":"38770-K45-N42","0103250F01":"38770-K45-NA1","0101DA0F01":"38770-K15-921","0103130F01":"38770-K15-601","0103130F11":"38770-K15-888","0102B70401":"38770-K0A-A01","0102620D01":"38770-K33-N02","0105260D01":"38770-K1M-T31","0103FA0D01":"38770-K1M-T01","0101BA0D01":"38770-KZV-A61","01029E1801":"38770-K76-M02","0101C90F01":"38770-K56-N01","0101A10F01":"38770-K46-N01","0101400D01":"30400-K20-T01","0102DD0501":"38770-K28-A62","0103141101":"38770-K73-V42","0103920F01":"38770-K56-NJ1","0102681101":"38770-G90/K90-V02","0103591101":"38770-K56-V51","0102E40F01":"38770-K58-N41","0102E70F01":"38770-K18-961","0101CA0F01":"38770-K56-N11","0101CB1101":"38770-K56-V01","01018B0F01":"38770-K41-N01","0102A22101":"38770-K0A-R11","0103620D01":"38770-K15M-888","0102D10D01":"38770-KYK-D12","0102DE0501":"38770-KYK-D12","0102320F01":"38770-K84-901","0103261801":"38770-K47-M01","0103900D01":"38770-K90-V03","0101870F02":"38770-K03-N32","0102D71F01":"38770-KPG-H01","0101CD1801":"38770-K56-M01","0103931801":"38770-K56-M91","0101F30F01":"38770-K18-941"}; const f=(s.fid||"").toUpperCase(), p=PN[(s.ecuId||"").toUpperCase()], w=$("#idWarn");
    if(f&&f!=="--"&&p&&f.slice(0,3)&&p.toUpperCase().indexOf(f.slice(0,3))<0){ w.textContent=T("⚠ ไฟล์ ")+f+T(" อาจไม่ตรงรุ่น ECU (")+p+T(") ตรวจก่อนกดแฟลช"); w.style.display=""; } else w.style.display="none"; }
  $("#top").textContent=(s.online?T("ECU ออนไลน์"):T("ECU ไม่ได้ต่อ"))+" · ID "+s.ecuId+T(" · แบต ")+(s.bat>0?s.bat.toFixed(1)+" V":"--")+" · "+(s.dry&&act?T("โหมดซ้อม"):T("เกจพร้อม"));
  const ph=$("#phase"); ph.textContent=s.phase.toUpperCase()+(s.dry&&s.phase!=="idle"?" (DRY)":""); ph.className="chip "+s.phase;
  $("#pct").textContent=s.pct; $("#fill").style.width=s.pct+"%";
  $("#rBlk").textContent=s.blocks?s.done+" / "+s.blocks:"--";
  $("#rAddr").textContent=s.cur?hex(s.cur,5):"--"; $("#rCk").textContent=s.cur?hex(s.curck,4):"--";
  $("#rSum").textContent=s.loaded?Number(s.sum).toString(16).toUpperCase()+"  /  CRC "+s.crc:"--"; $("#rOff").textContent=s.loaded?(Number(s.base)+Number(s.off)).toString(16).toUpperCase():"--";
  const eta=s.done>3&&s.blocks>s.done?(s.ms/s.done)*(s.blocks-s.done):0;
  $("#rTime").textContent=(act||fin)?mmss(s.ms)+(act&&s.phase==="write"&&eta?T("  /  เหลือ ~")+mmss(eta):""):"--";
  $("#rRetry").textContent=s.retry; $("#rSt").textContent=s.ecuSt===255?"--":hex(s.ecuSt,2); $("#rBat").textContent=s.bat>0?s.bat.toFixed(1)+" V":"--";
  const m=$("#rMsg"); m.textContent=FW(s.msg)||(act?"…":T("พร้อม")); m.className="msg"+(s.phase==="error"||s.phase==="abort"?" err":s.phase==="done"?" ok":"");
  $("#bAbort").classList.toggle("hide",!(act&&s.phase==="prep")); $("#bAck").classList.toggle("hide",!fin);
  if(s.phase!==lastPhase){ log("["+s.phase+"] "+FW(s.msg)); lastPhase=s.phase; lastMsg=s.msg; if(s.phase==="idle"||fin)calc(); }
  else if(s.msg!==lastMsg&&act){ lastMsg=s.msg; log(FW(s.msg)); }
  if(s.loaded&&!info)showInfo({loaded:1,ok:1,size:s.size,off:s.off,base:s.base,first:s.first,last:s.last,sum:s.sum,crc:s.crc,blocks:s.blocks,fid:s.fid});
  updGo();
}
let pt=null;
async function poll(now){ clearTimeout(pt);
  try{ const s=await jf("/flash/status"); render(s); const act=["prep","erase","write","finish"].includes(s.phase); pt=setTimeout(poll,act?350:1500); }
  catch(e){ $("#top").textContent=T("เชื่อมต่อเกจไม่ได้ — ต่อ Wi-Fi ของเกจแล้วหน้านี้จะต่อให้เอง"); pt=setTimeout(poll,1500); } }
poll(); calc();
</script>
<script>i18nBoot()</script>
</body>
</html>
)NATFL";
