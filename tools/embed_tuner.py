#!/usr/bin/env python3
"""สร้าง src/tuner_web.h จาก mobile/src/tuner.html (หน้าจูนแมพ http://192.168.4.1/tuner ฝังในเฟิร์มแวร์)
รัน:  python3 tools/embed_tuner.py     (รันซ้ำทุกครั้งที่แก้ tuner.html ; build_web.py เรียกให้เอง)"""
import os, sys
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(root, "mobile", "src", "tuner.html"), encoding="utf-8").read()
if ')NATTN"' in src: sys.exit("tuner.html มี delimiter ชนกัน")
chunks = [src[i:i + 7000] for i in range(0, len(src), 7000)]
out = ["// สร้างอัตโนมัติจาก tools/embed_tuner.py — อย่าแก้ไฟล์นี้ตรง ๆ", "#pragma once", "#include <pgmspace.h>", "static const char TUNER_HTML[] PROGMEM ="]
for c in chunks: out.append('R"NATTN(' + c + ')NATTN"')
out[-1] += ";"
open(os.path.join(root, "src", "tuner_web.h"), "w", encoding="utf-8").write("\n".join(out) + "\n")
print("tuner_web.h", len(src.encode("utf-8")), "bytes")
