#!/usr/bin/env python3
"""สร้าง include/sg_page.h : พื้นหลัง + ฟอนต์ + สไปรต์ของหน้า R1+ (320x240)
พื้นหลังบีบอัด RLE ทีละแถว (ประหยัดแฟลช) ; ส่วนที่ขยับ (ช่องรอบ ตัวเลข เข็ม A/F คำ RICH/IDEAL/LEAN) เฟิร์มแวร์วาดทับ
ใช้:  python3 tools/build_sg_page.py     (รันที่โฟลเดอร์โปรเจกต์ ; ต้องมี numpy pillow playwright)
"""
import base64, io, math, sys
import numpy as np
from PIL import Image, ImageFont
from playwright.sync_api import sync_playwright
sys.path.insert(0, "tools")
from gen_r_font import build

TTF = "fonts/Oxanium-Bold.ttf"
b64 = lambda p: base64.b64encode(open(p, "rb").read()).decode()
FONT = b64(TTF)
CX, CY, K = 225.0, 96.0, 0.93                       # ศูนย์กลางหน้าปัดบนจอ / สเกลจากแบบร่าง

def T(x, y, s, size, fill="#fff", anchor="start"):
    return f'<text transform="translate({x:.2f},{y:.2f}) skewX(-10)" font-size="{size:.2f}" fill="{fill}" text-anchor="{anchor}">{s}</text>'
def P(r, a):
    t = math.radians(a); return (CX + K * r * math.cos(t), CY + K * r * math.sin(t))
def poly(pts, fill, stroke="none", w=0):
    return '<polygon points="%s" fill="%s" stroke="%s" stroke-width="%s"/>' % (" ".join("%.2f,%.2f" % p for p in pts), fill, stroke, w)
def seg(i):
    a0, a1, n = 130, 410, 44
    b = a0 + (a1 - a0) * i / n + .7; e = a0 + (a1 - a0) * (i + 1) / n - .7
    return [P(96, b), P(96, e), P(83, e), P(83, b)]
def seg_col(i, day=False):
    v = i * 11 / 44
    if v >= 8.5: return (222, 24, 12) if day else (255, 42, 26)
    f = v / 8.5
    st = [(0, (240, 188, 0)), (.55, (242, 150, 0)), (1, (236, 96, 0))] if day else [(0, (255, 238, 60)), (.55, (255, 205, 30)), (1, (255, 122, 20))]
    for (p, c), (q, d) in zip(st, st[1:]):
        if p <= f <= q: return tuple(int(c[k] + (d[k] - c[k]) * (f - p) / (q - p)) for k in range(3))

def day_flag():                                       # ลายธงสำหรับพื้นสว่าง : ช่องสว่างของภาพเดิม -> ช่องเทาบนพื้นขาว
    lum = np.asarray(Image.open("assets/sg_flag.png").convert("L")).astype(np.float32)
    al = np.clip(lum / max(1.0, np.percentile(lum, 98)), 0, 1)[..., None] * .55
    out = np.array([232, 235, 241.]) * (1 - al) + np.array([138, 147, 164.]) * al
    bio = io.BytesIO(); Image.fromarray(out.astype(np.uint8)).save(bio, "PNG")
    return base64.b64encode(bio.getvalue()).decode()

def static_svg(day):
    BG, CARD, EDGE, LBL, INK, FACE, RING = (("#e8ebf1", "#ffffff", "#5c6577", "#3f4757", "#11141a", "#ffffff", "#5c6577") if day
                                           else ("#000", "#0d0f13", "#8b93a1", "#c4cad4", "#fff", "#000", "#8b93a1"))
    s = [f'<rect width="320" height="240" fill="{BG}"/>',
         f'<image href="data:image/png;base64,{day_flag()}" width="320" height="240"/>' if day else
         f'<image href="data:image/png;base64,{b64("assets/sg_flag.png")}" width="320" height="240" opacity=".3"/>']
    ic = 'fill="none" stroke="#ff5a2a" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"'
    icons = ['<path d="M7 13V3a2 2 0 014 0v10a4 4 0 11-4 0zM9 7v9M13 4h4M13 8h3"/>',
             '<path d="M6 1h7v3H6zM7 4v2M12 4v2M5 6h9v6l-2 2H7l-2-2zM8 14h3v3H8zM14 8h3v3h-3M7 19l-1 1.5M9.5 19v2M12 19l1 1.5"/>',
             '<path d="M1 5h17v12H1zM4 5V2.5h3V5M12 5V2.5h3V5M4 11h4M11.5 11h4M13.5 9v4"/>',
             '<path d="M6 2L1 18M12 2l5 16M9 3v3M9 9v3M9 15v3"/>']
    for i, (n, u) in enumerate([("ECT", "°C"), ("INJ", "ms"), ("BATT", "V"), ("TRIP", "km")]):
        y, h = 3 + i * 47, 43
        s.append(poly([(6, y), (115, y), (109, y + h), (10, y + h), (4, y + h - 6), (4, y + 6)], CARD, EDGE, 1.25))
        s.append(f'<path d="M5.8 {y+6}V{y+h-6}" stroke="#ff3b1f" stroke-width="2.6"/><path d="M11 {y+h-2}H107" stroke="#ff3b1f" stroke-width=".9" opacity=".8"/>')
        s.append(f'<g transform="translate(11,{y+16}) scale(1.05)" {ic}>{icons[i]}</g>')
        s.append(T(37, y + 16, n, 13, LBL))
        s.append(T(105, y + 38, u, 12, LBL, "end"))
    # A/F
    s.append(poly([(6, 191), (115, 191), (127, 237), (8, 237), (4, 231), (4, 197)], CARD, EDGE, 1.25))
    s.append(T(12, 211, "A/F", 15, INK))
    for i, c in enumerate(["#1f7dff", "#12c4c0", "#2fd45a", "#9fe02f", "#ffa21a", "#ff3b1f"]):
        s.append(f'<rect x="{11+i*18}" y="219" width="17" height="11" fill="{c}"/>')
    # หน้าปัด
    s.append(f'<circle cx="{CX}" cy="{CY}" r="{100*K}" fill="{FACE}" stroke="{RING}" stroke-width="{3.2*K}"/>')
    for i in range(44):
        s.append(poly(seg(i), ("#f4b4ad" if i * 11 / 44 >= 8.5 else "#cfd4dd") if day else ("#6e1712" if i * 11 / 44 >= 8.5 else "#2a2e35")))
    a, b = P(80, 130), P(80, 50)                      # เส้นแดงเปิดช่องล่างไว้ให้ตัวเลขรอบพีค
    s.append(f'<path d="M{a[0]} {a[1]}A{80*K} {80*K} 0 1 1 {b[0]} {b[1]}" fill="none" stroke="#ff4a1f" stroke-width="{1.1*K}"/>')
    for n in range(12):
        x, y = P(69, 130 + 280 * n / 11)
        s.append(T(x, y + 4.5, n, 13.5 * K, ("#d51a0a" if day else "#ff4a2a") if n >= 9 else INK, "middle"))
    s.append(f'<circle cx="{CX}" cy="{CY}" r="{55*K}" fill="{FACE}" stroke="#8b93a1" stroke-width="{K}"/>')
    a, b = P(50, 200), P(50, 340)
    s.append(f'<path d="M{a[0]} {a[1]}A{50*K} {50*K} 0 0 1 {b[0]} {b[1]}" fill="none" stroke="#ff3b1f" stroke-width="{1.4*K}"/>')
    s.append(T(CX, CY - 30 * K, "RPM", 11 * K, "#d8420c" if day else "#ff6a3a", "middle"))
    s.append(T(CX, CY + 42 * K, "km/h", 11 * K, INK, "middle"))
    s.append(T(CX, 163, "RPM MAX", 9.5, "#d8420c" if day else "#ff9a3a", "middle"))
    # TPS
    s.append(poly([(166, 194), (289, 194), (283, 237), (170, 237), (164, 231), (164, 200)], CARD, EDGE, 1.25))
    s.append('<path d="M165.8 200V231" stroke="#ff3b1f" stroke-width="2.6"/><path d="M171 235H281" stroke="#ff3b1f" stroke-width=".9"/>')
    s.append(T(175, 221, "TPS", 16, LBL))
    s.append(T(275, 228, "%", 13, LBL, "end"))
    return "".join(s)

def render(pg, body, transparent=False):
    pg.set_content(f'<style>@font-face{{font-family:ox;src:url(data:font/ttf;base64,{FONT})}}html,body{{margin:0;background:transparent}}text{{font-family:ox;font-weight:700}}</style><svg width="320" height="240">{body}</svg>')
    pg.evaluate("document.fonts.ready")
    im = Image.open(io.BytesIO(pg.screenshot(omit_background=transparent))).convert("RGBA")
    return im

def sprite(im4):                                   # อัลฟา 4x -> สไปรต์ 4bpp ที่ขนาดจอ
    a = np.asarray(im4)[..., 3].astype(np.float32).reshape(240, 4, 320, 4).mean(axis=(1, 3)) / 255
    q = np.clip(np.round(a * 15), 0, 15).astype(np.uint8)
    ys, xs = np.where(q)
    x, y, x1, y1 = xs.min(), ys.min(), xs.max() + 1, ys.max() + 1
    out = bytearray()
    for row in q[y:y1, x:x1]:
        r = list(row) + ([0] if len(row) & 1 else [])
        out += bytes((r[i] << 4) | r[i + 1] for i in range(0, len(r), 2))
    return (int(x), int(y), int(x1 - x), int(y1 - y)), bytes(out)

def c565(r, g, b): return (round(r * 31 / 255) << 11) | (round(g * 63 / 255) << 5) | round(b * 31 / 255)

with sync_playwright() as p:
    br = p.chromium.launch()
    pg = br.new_page(viewport={"width": 320, "height": 240}, device_scale_factor=4)
    bigs = [render(pg, static_svg(d)).convert("RGB") for d in (False, True)]
    sprites = [sprite(render(pg, poly(seg(i), "#fff"), True)) for i in range(44)]
    words = [sprite(render(pg, T(117, 210, w, 10.5, "#fff", "end"), True)) for w in ("RICH", "IDEAL", "LEAN")]
    br.close()

def rle(big):
    a = np.asarray(big.resize((320, 240), Image.LANCZOS))
    v = [[c565(*map(int, a[y, x])) for x in range(320)] for y in range(240)]
    runs, rows = [], []
    for row in v:
        rows.append(len(runs) // 2)
        x = 0
        while x < 320:
            n = 1
            while x + n < 320 and row[x + n] == row[x]: n += 1
            runs += [n, row[x]]; x += n
    return runs, rows

(runs, rows), (runsd, rowsd) = rle(bigs[0]), rle(bigs[1])

with open("include/sg_page.h", "w") as f:
    f.write('#pragma once\n#include <Arduino.h>\n#include "num_font.h"\n\n// หน้า R1+ สร้างด้วย tools/build_sg_page.py (อย่าแก้ด้วยมือ)\n\n')
    def arr(t, name, vals, fmt, per=16):
        f.write("static const %s %s[] PROGMEM = {\n" % (t, name))
        for i in range(0, len(vals), per): f.write("  " + ",".join(fmt % x for x in vals[i:i + per]) + ",\n")
        f.write("};\n")
    arr("uint16_t", "SG_ROW", rows, "%d")
    arr("uint16_t", "SG_RLE", runs, "0x%04X")
    arr("uint16_t", "SG_ROWD", rowsd, "%d")
    arr("uint16_t", "SG_RLED", runsd, "0x%04X")
    f.write("struct SgSprite { int16_t x, y, w, h; uint16_t off; };\n")
    for name, lst in (("SG_SEG", sprites), ("SG_WORD", words)):
        data, items = bytearray(), []
        for (x, y, w, h), b in lst:
            items.append("{%d,%d,%d,%d,%d}" % (x, y, w, h, len(data))); data += b
        arr("uint8_t", name + "_BMP", list(data), "0x%02X", 24)
        f.write("static const SgSprite %s[] = {%s};\n" % (name, ",".join(items)))
    arr("uint16_t", "SG_SEG_COL", [c565(*seg_col(i)) for i in range(44)], "0x%04X")
    arr("uint16_t", "SG_SEG_COLD", [c565(*seg_col(i, True)) for i in range(44)], "0x%04X")
    f0 = ImageFont.truetype(TTF, 400, layout_engine=ImageFont.Layout.BASIC)
    h = -f0.getbbox("8", anchor="ls")[1] / 400          # ความสูงตัวเลขต่อขนาดฟอนต์
    for name, size in (("SPD", 52 * K), ("RPM", 21 * K), ("CARD", 25), ("AF", 17), ("TPS", 30), ("PK", 19)):
        g, bmp, asc = build(TTF, size * h, math.tan(math.radians(10)), 0)
        arr("uint8_t", "SGF_%s_BMP" % name, list(bmp), "0x%02X", 24)
        f.write("static const NfGlyph SGF_%s_G[] PROGMEM = {%s};\n" % (name, ",".join("{%d,%d,%d,%d,%d,%d}" % t for t in g)))
        f.write("static const NumFont SGF_%s = {SGF_%s_BMP, SGF_%s_G, %d};\n" % (name, name, name, asc))
print("RLE bytes", len(runs) * 2 + 480, "day", len(runsd) * 2 + 480, " sprites", sum(len(b) for _, b in sprites + words))
