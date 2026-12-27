#!/usr/bin/env python3
"""รวม mobile/src (index.html + app.css + js/*.js) เป็นไฟล์เดียว mobile/www/index.html
แล้วสร้าง src/web_index.h (ฝังหน้าเว็บในเฟิร์มแวร์ ให้เปิด http://192.168.4.1 ได้)
รัน:  python3 tools/build_web.py     (รันซ้ำทุกครั้งที่แก้ไฟล์ใน mobile/src)"""
import os, glob, subprocess, sys
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = os.path.join(root, "mobile", "src")
rd = lambda p: open(p, encoding="utf-8").read()
html = rd(os.path.join(src, "index.html"))
css = rd(os.path.join(src, "app.css"))
js = "\n".join(rd(p) for p in sorted(glob.glob(os.path.join(src, "js", "*.js"))))
if "</script" in js: sys.exit("js มี </script")
out = html.replace("/*@CSS@*/", css).replace("/*@JS@*/", js)
os.makedirs(os.path.join(root, "mobile", "www"), exist_ok=True)
open(os.path.join(root, "mobile", "www", "index.html"), "w", encoding="utf-8").write(out)
import shutil; shutil.copy(os.path.join(root, "mobile", "splash.jpg"), os.path.join(root, "mobile", "www"))
# หน้าจูนแมพ : อยู่ในแอป (www/tuner.html) และฝังในเฟิร์มแวร์ที่ /tuner (src/tuner_web.h)
shutil.copy(os.path.join(src, "tuner.html"), os.path.join(root, "mobile", "www", "tuner.html"))
# คลัง XDF (mobile/xdf/*.xdf) : แพ็กไปกับแอปเท่านั้น (www/xdf) ไม่ฝังในเฟิร์มแวร์ ไม่กินพื้นที่เกจ
import json as _json, re as _re
_xs = os.path.join(root, "mobile", "xdf"); _xd = os.path.join(root, "mobile", "www", "xdf")
if os.path.isdir(_xs):
    shutil.rmtree(_xd, ignore_errors=True); os.makedirs(_xd)
    _lst = []
    for _f in sorted(os.listdir(_xs)):
        if _f.lower().endswith(".xdf"):
            shutil.copy(os.path.join(_xs, _f), _xd)
            _lst.append({"file": _f, "name": " ".join(_re.sub(r"^38770-", "", _f[:-4]).split())})
    _json.dump(_lst, open(os.path.join(_xd, "index.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print("mobile/www/index.html", len(out.encode("utf-8")), "bytes")
subprocess.check_call([sys.executable, os.path.join(root, "tools", "embed_web.py")])
subprocess.check_call([sys.executable, os.path.join(root, "tools", "embed_tuner.py")])
