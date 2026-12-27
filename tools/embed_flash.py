#!/usr/bin/env python3
"""สร้าง src/flash_web.h จาก mobile/src/flash.html (หน้า http://192.168.4.1/flash ฝังในเฟิร์มแวร์)
รัน:  python3 tools/embed_flash.py     (รันซ้ำทุกครั้งที่แก้ flash.html)"""
import os, sys
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(root, "mobile", "src", "flash.html"), encoding="utf-8").read()
# ฝังระบบสองภาษา (จาก mobile/src/js/00-i18n.js) เฉพาะคำแปลที่หน้านี้ใช้
import re, json
i18n = open(os.path.join(root, "mobile", "src", "js", "00-i18n.js"), encoding="utf-8").read()
m = re.search(r"const I18N_EN = (\{.*?\});\n", i18n, re.S)
full = json.loads(m.group(1))
sub = {k: v for k, v in full.items() if k in src}
i18n = i18n.replace(m.group(1), json.dumps(sub, ensure_ascii=False, separators=(",", ":")))
i18n = i18n[:i18n.index("function i18nSet")] + i18n[i18n.index("/* แปลข้อความใน HTML"):]     # หน้านี้ไม่ต้องใช้ตัวสลับ (ภาษาตามเกจ)
src = src.replace("/*@I18N@*/", i18n)
if ')NATFL"' in src: sys.exit("flash.html มี delimiter ชนกัน")
chunks = [src[i:i + 7000] for i in range(0, len(src), 7000)]
out = ["// สร้างอัตโนมัติจาก tools/embed_flash.py — อย่าแก้ไฟล์นี้ตรง ๆ", "#pragma once", "#include <pgmspace.h>", "static const char FLASH_HTML[] PROGMEM ="]
for c in chunks: out.append('R"NATFL(' + c + ')NATFL"')
out[-1] += ";"
open(os.path.join(root, "src", "flash_web.h"), "w", encoding="utf-8").write("\n".join(out) + "\n")
print("flash_web.h", len(src.encode("utf-8")), "bytes")
