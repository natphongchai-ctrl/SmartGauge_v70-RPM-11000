/* ============================================================
   หน้า R1 - R4 (เกจกลม · การ์ด+หน้าปัด · A/F ครึ่งวง · DRAG) — ชื่อที่เห็นเรียงใหม่ ; รหัสภายในยังเป็น r1 / r1p / r3 / r4 — วาดตามภาพต้นแบบเดียวกับที่เกจ
   ค่ามาจากค่าสดของเกจ (L) ; ความเร็วใช้ GPS มือถือ ; สีเปลี่ยนตามโหมดกลางวันของแอป (ตัวแปร --r* ใน app.css)
   หน้าเกจ: R1=17  R3=21  (ปุ่ม T("ดูบนเกจ") ส่งคำสั่ง G)
   ============================================================ */
const RNAME = { r0: "R0", r1: "R1", r1p: "R2", r3: "R3", r4: "R4", r5: "R5", r6: "R6", r7: "R7", r8: "R8", r9: "R9", r10: "R10", r11: "R11", r12: "R12" };
const RP = { tab: "r1", els: {}, built: {} };
const R_RED = 8500;                                      // เรดไลน์เดียวกับเฟิร์มแวร์ (RPM_REDLINE)
const R_GAUGE_PAGE = { r0: 0, r1: 17, r1p: 25, r3: 21, r4: 23 };
const RTABS = ["r0", "r1", "r1p", "r3", "r4"];                      // แท็บทั้งหมด (02z-zpages.js เพิ่ม r5..r12)
const rE = id => RP.els[id] || (RP.els[id] = { el: document.getElementById(id) });
function rTxt(id, t) { const e = rE(id); if (e.el && e.v !== t) { e.el.textContent = t; e.v = t; } }
function rAttr(id, a, v) { const e = rE(id), k = "a_" + a; if (e.el && e[k] !== v) { e.el.setAttribute(a, v); e[k] = v; } }
const rRad = d => d * Math.PI / 180;
const rPt = (cx, cy, r, deg) => [cx + r * Math.cos(rRad(deg)), cy + r * Math.sin(rRad(deg))];
const r1f = n => n.toFixed(1);
function rArc(cx, cy, r, a0, a1) {                       // เส้นโค้งตามเข็มนาฬิกาบนจอ (องศาวัดจากแกน +x ลงล่างเป็นบวก)
  const p = rPt(cx, cy, r, a0), q = rPt(cx, cy, r, a1);
  return "M" + r1f(p[0]) + " " + r1f(p[1]) + "A" + r + " " + r + " 0 " + (a1 - a0 > 180 ? 1 : 0) + " 1 " + r1f(q[0]) + " " + r1f(q[1]);
}
function rRing(cx, cy, r0, r1, a0, a1) {                 // ชิ้นวงแหวนทึบ
  const a = rPt(cx, cy, r1, a0), b = rPt(cx, cy, r1, a1), c = rPt(cx, cy, r0, a1), d = rPt(cx, cy, r0, a0), L = a1 - a0 > 180 ? 1 : 0;
  return "M" + r1f(a[0]) + " " + r1f(a[1]) + "A" + r1 + " " + r1 + " 0 " + L + " 1 " + r1f(b[0]) + " " + r1f(b[1]) + "L" + r1f(c[0]) + " " + r1f(c[1]) + "A" + r0 + " " + r0 + " 0 " + L + " 0 " + r1f(d[0]) + " " + r1f(d[1]) + "Z";
}
const rN = v => Math.round(v).toLocaleString("en-US");
const rSpeed = L => {                                    // แหล่งความเร็วเดียวกับเกจ : 0 AUTO (โมดูล GPS > มือถือ > ECU) 1 ECU 2 มือถือ 3 โมดูล GPS
  const src = S.st && S.st.spd, ecu = L && isNum(L.spd) && L.spd > 0 ? L.spd : null, g = gpsKmh();
  if (src === 1) return ecu;
  if (src === 2) return (S.gps.kmh != null && nowMs() - S.gps.t < 3500) ? S.gps.kmh : null;
  if (src === 3) return (L && L.gs != null && S.link === "on" && nowMs() - S.liveT < 2000) ? L.gs : null;
  return g != null ? g : ecu;
};
const rRpmCol = r => r >= R_RED ? "#ff2a3a" : r >= 8000 ? "#ff9a1f" : "";                                  // สีตัวเลข RPM เหมือน colRpm ของเกจ
const rInj = v => isNum(v) ? (v < 10 ? v.toFixed(2) : v.toFixed(1)) : "--";                              // INJ : < 10 ms 2 ทศนิยม , อื่น ๆ 1 ทศนิยม
const rEctHot = L => !!L && (!!L.ta || (isNum(L.ect) ? L.ect : L.eot) >= 125);                           // เกจ : sEot >= EOT_CRIT (125) หรือเตือนอุณหภูมิ
const rAfrCol = a => !(a > 1) ? "" : a < 11 ? "#00c8ff" : a <= 16 ? "" : a <= 17.5 ? "#ffdc00" : "#fe9002";   // สี AFR หน้า R1 เหมือน rAfrCol ของเกจ
let r1Peak = 0;                                                                                          // รอบพีคใต้วง R1 : เกจรีเซ็ตเมื่อเข้าหน้า
const RCHECK = '';

/* ---------- R0 : หน้า HOME ของเกจ (ตำแหน่งตาม homeEnter/homeUpdate ใน src/ui.cpp , แถบ RPM ตาม gauge_pages5.inc) ---------- */
const R0_STRIP = ["#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2f8cff", "#2fbf5a", "#ffc21a", "#ff4040", "#ff4040", "#ff4040"];
const R0_BODY = ["#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#0f4fb0", "#17893b", "#b9810a", "#be2024", "#be2024", "#be2024"];
const R0_CARDS = [["Spd", 6, 118, 74, "SPEED"], ["Af", 84, 118, 74, "AFR"], ["Ect", 162, 118, 74, "ECT C"], ["Tps", 240, 118, 74, "TPS %"],
  ["Bat", 6, 178, 60, "BAT V"], ["Inj", 68, 178, 60, "INJ ms"], ["Ign", 130, 178, 60, "IGN"], ["Map", 192, 178, 60, "MAP kPa"], ["Mode", 254, 178, 60, "MODE"]];
let r0Peak = 0;
function r0Arc(r0, r1, a0, a1) {
  const p = (r, a) => (98.875 + r * Math.sin(a * Math.PI / 180)).toFixed(2) + " " + (97.5 - r * Math.cos(a * Math.PI / 180)).toFixed(2);
  return "M" + p(r1, a0) + "A" + r1 + " " + r1 + " 0 0 1 " + p(r1, a1) + "L" + p(r0, a1) + "A" + r0 + " " + r0 + " 0 0 0 " + p(r0, a0) + "Z";
}
function r0Join(r0, r1, a0) {                              // ช่องโค้งสุดท้าย (4-5) : ตัดปลายตามแนวเฉียงของช่อง 5 ให้ห่างเท่าช่องอื่น (ตรงกับ r2Cov บนเกจ)
  const cx = 98.875, cy = 97.5, X = 101.075 - 2.25 + 0.28 * 44, u = X - cx, A = 1 + 0.28 * 0.28, B = -2 * (cy + 0.28 * u);
  const end = r => { const y = (-B - Math.sqrt(B * B - 4 * A * (u * u + cy * cy - r * r))) / (2 * A); return (X - 0.28 * y).toFixed(2) + " " + y.toFixed(2); };
  const p = r => (cx + r * Math.sin(a0 * Math.PI / 180)).toFixed(2) + " " + (cy - r * Math.cos(a0 * Math.PI / 180)).toFixed(2);
  return "M" + p(r1) + "A" + r1 + " " + r1 + " 0 0 1 " + end(r1) + "L" + end(r0) + "A" + r0 + " " + r0 + " 0 0 0 " + p(r0) + "Z";
}
function r0Bar(k, y0, y1, from, to) {                       // ช่องตรงเอียง ; from/to = สัดส่วนความกว้าง (ช่องคร่อมเรดไลน์แบ่งครึ่ง)
  const l = y => 101.075 + 29.75 * (k - 5) + 0.28 * (44 - y);
  return "M" + (l(y0) + 27.5 * from) + " " + y0 + "L" + (l(y0) + 27.5 * to) + " " + y0 + "L" + (l(y1) + 27.5 * to) + " " + y1 + "L" + (l(y1) + 27.5 * from) + " " + y1 + "Z";
}
function buildR0() {
  let s = '';
  for (let k = 0; k < 12; k++) {
    const a = -89.8 + 18.4 * k;
    const halves = k === 8 ? [[0, .5, "a", R0_STRIP[8], R0_BODY[8]], [.5, 1, "b", R0_STRIP[11], R0_BODY[11]]] : [[0, 1, "a", R0_STRIP[k], R0_BODY[k]]];
    halves.forEach(h => {
      const strip = k === 4 ? r0Join(71, 75.625, a) : k < 5 ? r0Arc(71, 75.625, a, a + 15.7) : r0Bar(k, 22, 26, h[0], h[1]);
      const body = k === 4 ? r0Join(53.125, 69.25, a) : k < 5 ? r0Arc(53.125, 69.25, a, a + 15.7) : r0Bar(k, 28, 44, h[0], h[1]);
      s += '<g id="r0K' + k + h[2] + '" opacity=".22"><path d="' + strip + '" fill="' + h[3] + '"/><path d="' + body + '" fill="' + h[4] + '"/></g>';
    });
  }
  for (let k = 0; k < 12; k++) {
    const a = (-89.8 + 18.4 * k) * Math.PI / 180;
    const x = k <= 4 ? 98.875 + 85.6 * Math.sin(a) : 101.075 + 29.75 * (k - 5) + 13.75 + 3.1, y = k <= 4 ? 97.5 - 85.6 * Math.cos(a) : 14;
    s += '<text x="' + x.toFixed(1) + '" y="' + (y + 3) + '" class="rt rTx2" text-anchor="middle" font-size="8">' + k + '</text>';
  }
  s += '<text id="r0Stat" x="8" y="12" class="rt rTx2" font-size="8.5">ECU OFFLINE</text><text id="r0Up" x="8" y="24" class="rt rTx2" font-size="8.5">00:00</text>';
  s += '<text x="232" y="55" class="rt rTx2" font-size="8">RPM MAX</text><text id="r0Peak" x="312" y="58" class="rt rTx" text-anchor="end" font-size="15">--</text>';
  s += '<text id="r0Rpm" x="188" y="102" class="rt rTx" text-anchor="middle" font-size="48">0</text><text x="317" y="108" class="rt rTx2" text-anchor="end" font-size="8">RPM</text>';
  R0_CARDS.forEach(c => {
    s += '<rect id="r0C' + c[0] + '" x="' + c[1] + '" y="' + c[2] + '" width="' + c[3] + '" height="54" rx="8" class="rCard"/>';
    s += '<text x="' + (c[1] + 5) + '" y="' + (c[2] + 13) + '" class="rt rLbl" font-size="9">' + c[4] + '</text>';
    s += '<text id="r0' + c[0] + '" x="' + (c[1] + c[3] - 5) + '" y="' + (c[2] + 46) + '" class="rt rTx" text-anchor="end" font-size="' + (c[3] > 60 ? 24 : 19) + '">--</text>';
  });
  s += '<rect x="226" y="44" width="94" height="18" fill="transparent" id="r0Hit"/>';
  return s;
}
function renderR0(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L), hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  for (let k = 0; k < 12; k++) {
    const on = rpm >= k * 1000 + (k === 0 ? 1 : 0);
    rAttr("r0K" + k + "a", "opacity", on ? "1" : ".22");
    if (k === 8) rAttr("r0K8b", "opacity", rpm >= R_RED ? "1" : ".22");
  }
  if (rpm > r0Peak) r0Peak = rpm;
  rTxt("r0Peak", r0Peak >= 1 ? zRpmTxt(r0Peak) : "--"); rE("r0Peak").el.style.fill = r0Peak >= 1 ? rRpmCol(r0Peak) || "" : "";
  rTxt("r0Rpm", zRpmTxt(rpm)); rE("r0Rpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  rTxt("r0Stat", ok ? "ONLINE" : "ECU OFFLINE"); rE("r0Stat").el.style.fill = ok ? "#2cf564" : "";
  const m = S.st && S.st.up != null ? Math.floor(S.st.up / 60) : 0, p2 = n => String(n).padStart(2, "0");
  rTxt("r0Up", p2(Math.floor(m / 60) % 100) + ":" + p2(m % 60));
  rTxt("r0Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r0Af", ok && L.af > 1 ? fx(L.af, 1) : "--"); rE("r0Af").el.style.fill = ok ? rAfrCol(L.af) : "";
  rTxt("r0Ect", ok ? String(Math.round(ect)) : "--"); rE("r0Ect").el.style.fill = hot ? "#ff2a3a" : ""; rE("r0CEct").el.style.stroke = hot ? "#ff2a3a" : "";
  rTxt("r0Tps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r0Bat", ok ? fx(L.bat, 1) : "--");
  rTxt("r0Inj", ok ? rInj(L.inj) : "--");
  rTxt("r0Ign", ok ? fx(L.spk, 1) : "--"); rE("r0Ign").el.style.fill = ok && L.bn ? "#ff2a3a" : "";
  rTxt("r0Map", ok && isNum(L.map) ? String(Math.round(L.map)) : "--");
  rTxt("r0Mode", ok && L.md != null ? String(L.md) : "--"); rE("r0Mode").el.style.fill = ok && L.bn ? "#ff2a3a" : "";
}

/* ---------- R1 : เกจกลม ---------- */
const R1C = { cx: 160, cy: 120, R: 112 };
const r1Ang = v => 135 + 270 * clamp(v, 0, 11000) / 11000;
function buildR1() {
  const { cx, cy, R } = R1C;
  let s = '<defs>' + RCHECK + '</defs>';
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="' + R + '" class="r1Ring"/>';
  s += '<path d="' + rArc(cx, cy, R - 3.5, r1Ang(R_RED), r1Ang(11000)) + '" fill="none" stroke="#e8192c" stroke-width="5.5"/>';
  for (let v = 0; v <= 11000; v += 250) {
    const maj = v % 1000 === 0, a = r1Ang(v), p0 = rPt(cx, cy, maj ? R * 0.80 : R * 0.865, a), p1 = rPt(cx, cy, R * 0.935, a);
    s += '<line x1="' + r1f(p0[0]) + '" y1="' + r1f(p0[1]) + '" x2="' + r1f(p1[0]) + '" y2="' + r1f(p1[1]) + '" stroke="#16161a" stroke-width="' + (maj ? 2.3 : 0.9) + '"/>';
    if (maj) { const q = rPt(cx, cy, R * 0.705, a); s += '<text x="' + r1f(q[0]) + '" y="' + r1f(q[1] + 3.4) + '" class="rn r1Num" text-anchor="middle" font-size="10">' + (v / 1000) + '</text>'; }
  }
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="' + (R * 0.60).toFixed(1) + '" class="r1In"/>';
  s += '<g id="r1Needle"><polygon points="' + (R * 0.58) + ',-3.4 ' + (R * 0.95) + ',-0.9 ' + (R * 0.95) + ',0.9 ' + (R * 0.58) + ',3.4" fill="#e8192c"/></g>';
  s += '<text id="r1Spd" x="160" y="106" class="rn rTx" text-anchor="middle" font-size="34">--</text>';
  s += '<text x="160" y="122" class="rt rTx2" text-anchor="middle" font-size="9">km/h</text>';
  s += '<rect x="132" y="128" width="56" height="1.4" class="rTxF"/>';
  s += '<text id="r1Rpm" x="160" y="148" class="rn rTx" text-anchor="middle" font-size="19">0</text>';
  s += '<text x="160" y="160" class="rt rTx2" text-anchor="middle" font-size="9">RPM</text>';
  s += '<text x="160" y="206" class="rt rTx2" text-anchor="middle" font-size="7.5">RPM MAX</text><text id="r1Peak" x="160" y="222" class="rn rTx" text-anchor="middle" font-size="14">0</text>';
  const col = (x, rows) => rows.map((r, i) => {
    const y = [26, 102, 178][i];
    return '<text x="' + x + '" y="' + y + '" class="rt rLbl" text-anchor="middle" font-size="9.5">' + r[0] + '</text><text id="' + r[1] + '" x="' + x + '" y="' + (y + 31) + '" class="rn rTx" text-anchor="middle" font-size="17">--</text><rect x="' + (x - 22) + '" y="' + (y + 43) + '" width="44" height="1" class="rLine"/>';
  }).join("");
  s += col(25, [["TPS %", "r1Tps"], ["AFR", "r1Afr"], ["ECT °C", "r1Ect"]]) + col(296, [["INJ ms", "r1Inj"], ["IGN °", "r1Ign"], ["BAT V", "r1Bat"]]);
  return s;
}
function renderR1(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L);
  rAttr("r1Needle", "transform", "translate(160 120) rotate(" + r1Ang(rpm).toFixed(1) + ")");
  rTxt("r1Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r1Rpm", zRpmTxt(rpm));
  rE("r1Rpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  if (rpm > r1Peak) r1Peak = rpm;
  rTxt("r1Peak", zRpmTxt(r1Peak)); rE("r1Peak").el.style.fill = r1Peak >= R_RED ? "#ff2a3a" : "";
  const hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  rTxt("r1Tps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r1Afr", ok && L.af > 1 ? fx(L.af, 1) : "--"); rE("r1Afr").el.style.fill = ok ? rAfrCol(L.af) : "";
  rTxt("r1Ect", ok ? String(Math.round(ect)) : "--"); rE("r1Ect").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r1Inj", ok ? rInj(L.inj) : "--");
  rTxt("r1Ign", ok ? fx(L.spk, 1) : "--");
  rTxt("r1Bat", ok ? fx(L.bat, 1) : "--");
}

/* ---------- R2 (รหัส r1p) : การ์ดซ้าย + หน้าปัดรอบ 44 ช่อง + TPS (พิกัดตาม tools/build_sg_page.py) ---------- */
const G2 = { cx: 225, cy: 96, k: 0.93 };
const g2P = (r, a) => rPt(G2.cx, G2.cy, G2.k * r, a).map(r1f).join(" ");
const g2T = (x, y, s, size, cls, al, id) => '<text ' + (id ? 'id="' + id + '" ' : "") + 'x="' + r1f(x) + '" y="' + r1f(y) + '" class="rn g2I ' + cls + '" font-size="' + size + '" text-anchor="' + (al || "start") + '">' + s + "</text>";
function buildR1p() {
  const k = G2.k, card = pts => '<polygon points="' + pts + '" class="g2Card"/>';
  const icons = ["M7 13V3a2 2 0 014 0v10a4 4 0 11-4 0zM9 7v9M13 4h4M13 8h3",
    "M6 1h7v3H6zM7 4v2M12 4v2M5 6h9v6l-2 2H7l-2-2zM8 14h3v3H8zM14 8h3v3h-3M7 19l-1 1.5M9.5 19v2M12 19l1 1.5",
    "M1 5h17v12H1zM4 5V2.5h3V5M12 5V2.5h3V5M4 11h4M11.5 11h4M13.5 9v4", "M6 2L1 18M12 2l5 16M9 3v3M9 9v3M9 15v3"];
  let s = "";
  [["ECT", "°C", "r1pEct", 89], ["INJ", "ms", "r1pInj", 87], ["BATT", "V", "r1pBat", 94], ["TRIP", "km", "r1pTrip", 86]].forEach((c, i) => {
    const y = 3 + i * 47;
    s += card("6," + y + " 115," + y + " 109," + (y + 43) + " 10," + (y + 43) + " 4," + (y + 37) + " 4," + (y + 6));
    s += '<path d="M5.8 ' + (y + 6) + "V" + (y + 37) + '" stroke="#ff3b1f" stroke-width="2.6"/>';
    s += '<path transform="translate(11 ' + (y + 16) + ') scale(1.05)" d="' + icons[i] + '" fill="none" stroke="#ff5a2a" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"/>';
    s += g2T(37, y + 16, c[0], 13, "g2L") + g2T(105, y + 38, c[1], 12, "g2L", "end") + g2T(c[3], y + 38, "--", 25, "rTx", "end", c[2]);
  });
  s += card("6,191 115,191 127,237 8,237 4,231 4,197") + g2T(12, 211, "A/F", 15, "rTx") + g2T(80, 211, "--", 17, "rTx", "end", "r1pAfr") + g2T(117, 210, "", 10.5, "", "end", "r1pWord");
  ["#1f7dff", "#12c4c0", "#2fd45a", "#9fe02f", "#ffa21a", "#ff3b1f"].forEach((c, i) => s += '<rect x="' + (11 + i * 18) + '" y="219" width="17" height="11" fill="' + c + '"/>');
  s += '<rect id="r1pPtr" x="9" y="216" width="4" height="16" class="rTxF" stroke="var(--rin)"/>';
  s += '<circle cx="' + G2.cx + '" cy="' + G2.cy + '" r="' + 100 * k + '" class="g2Face" stroke-width="' + 3.2 * k + '"/>';
  for (let i = 0; i < 44; i++) {
    const b = 130 + 280 * i / 44 + 0.7, e = 130 + 280 * (i + 1) / 44 - 0.7;
    s += '<path id="r1pS' + i + '" d="M' + g2P(96, b) + "L" + g2P(96, e) + "L" + g2P(83, e) + "L" + g2P(83, b) + 'Z"/>';
  }
  s += '<path d="' + rArc(G2.cx, G2.cy, 80 * k, 130, 410) + '" fill="none" stroke="#ff4a1f" stroke-width="1"/>';
  for (let n = 0; n < 12; n++) { const a = 130 + 280 * n / 11, q = rPt(G2.cx, G2.cy, 69 * k, a); s += g2T(q[0], q[1] + 4.5, n, 12.5, n >= 9 ? "g2Red" : "rTx", "middle"); }
  s += '<circle cx="' + G2.cx + '" cy="' + G2.cy + '" r="' + 55 * k + '" class="g2Face" stroke-width="1"/>';
  s += g2T(225, 68, "RPM", 10, "g2Red", "middle") + g2T(225, 83, "0", 19, "rTx", "middle", "r1pRpm") + g2T(223, 123, "--", 48, "rTx", "middle", "r1pSpd") + g2T(225, 135, "km/h", 10, "rTx", "middle");
  s += g2T(225, 163, "RPM MAX", 9.5, "g2Red", "middle") + g2T(225, 180, "--", 19, "rTx", "middle", "r1pPk");
  s += card("166,194 289,194 283,237 170,237 164,231 164,200") + g2T(175, 221, "TPS", 16, "g2L") + g2T(262, 228, "--", 30, "rTx", "end", "r1pTps") + g2T(275, 228, "%", 13, "g2L", "end");
  s += '<rect id="r1pTripHit" x="4" y="144" width="111" height="43" fill="transparent"/><circle id="r1pDialHit" cx="225" cy="96" r="93" fill="transparent"/>';
  return s;
}
function renderR1p(L) {
  const ok = !!L, rpm = ok ? L.rpm : 0, sp = rSpeed(L), af = ok && L.af > 1 ? L.af : 0;
  if (L) pkTick(L);
  const lit = Math.min(44, Math.max(0, Math.ceil(rpm / 250))), pk = PK.rpm > 0 ? Math.min(44, Math.ceil(PK.rpm / 250)) - 1 : -1;
  for (let i = 0; i < 44; i++) {
    const v = i * 11 / 44, red = v >= 8.5;
    rAttr("r1pS" + i, "fill", i < lit ? (red ? "#ff2a1a" : v < 4.7 ? "#ffd42a" : v < 7 ? "#ffaa1c" : "#ff7a14") : i === pk ? "var(--rtx)" : red ? "var(--g2offr)" : "var(--g2off)");
  }
  rTxt("r1pRpm", zRpmTxt(rpm)); rE("r1pRpm").el.style.fill = ok ? rRpmCol(rpm) : "";
  rTxt("r1pSpd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r1pPk", PK.rpm > 0 ? zRpmTxt(PK.rpm) : "--");
  const hot = rEctHot(L), ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null, trip = ok && isNum(L.trip) ? L.trip : null;
  rTxt("r1pEct", ok ? String(Math.round(ect)) : "--"); rE("r1pEct").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r1pInj", ok ? rInj(L.inj) : "--");
  rTxt("r1pBat", ok ? fx(L.bat, 1) : "--");
  rTxt("r1pTrip", trip == null ? "--" : trip < 100 ? fx(trip, 1) : String(Math.round(trip)));
  rTxt("r1pTps", ok ? String(Math.round(tpsShown(L))) : "--");
  rTxt("r1pAfr", af ? fx(af, 1) : "--");
  const w = !af ? -1 : af < 12.5 ? 0 : af <= 16 ? 1 : 2;
  rTxt("r1pWord", w < 0 ? "" : ["RICH", "IDEAL", "LEAN"][w]); rE("r1pWord").el.style.fill = w < 0 ? "" : ["#1fa0ff", "#22b04a", "#ff5028"][w];
  const a = clamp(af || 10, 10, 20), x = a < 12.5 ? 11 + (a - 10) * 36 / 2.5 : a <= 16 ? 47 + (a - 12.5) * 36 / 3.5 : 83 + (a - 16) * 35 / 4;
  rAttr("r1pPtr", "x", r1f(x - 2));
}

/* ---------- R3 (รหัส r3) : A/F ครึ่งวง ---------- */
const R3C = { cx: 143.97, cy: 157.02 };                                                                                                    // = จุดกลางของเกจ (159.97 , 174.47) x 0.9
const R3Z = [[180, 227.4, "#ff1a26", T("หนา")], [227.4, 260.5, "#ffa30d", T("กำลังดี")], [260.5, 309.2, "#18d84a", T("สมบูรณ์ / เหมาะสม")], [309.2, 360, "#2b8cf0", T("บาง")]];   // มุมบนจอ
const R3MAP = [[10, 180], [12.5, 132.6], [13, 99.5], [16, 50.8], [20, 0]];                                                                                                // A/F -> มุมครึ่งวง (180 = ซ้าย , 0 = ขวา)
function r3Deg(af) {
  const a = clamp(af, 10, 20);
  for (let i = 1; i < R3MAP.length; i++) if (a <= R3MAP[i][0]) { const A = R3MAP[i - 1], B = R3MAP[i], t = (a - A[0]) / (B[0] - A[0]); return A[1] + (B[1] - A[1]) * t; }
  return 0;
}
function buildR3() {
  const { cx, cy } = R3C, g = 0.9;
  let s = '<defs>' + RCHECK + '<filter id="r3glow" filterUnits="userSpaceOnUse" x="0" y="0" width="288" height="216"><feGaussianBlur stdDeviation="2.2" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>';
  s += '<rect width="288" height="23" class="r2Top"/>';
  s += '<g class="rIco" transform="translate(126 5)" fill="none" stroke-width="1.5"><rect x="0" y="3" width="16" height="9" rx="2"/><path d="M4 1.4v1.6M12 1.4v1.6M4 7.5h3M10 7.5h3M11.5 6v3"/></g>';
  s += '<text id="r3Bat" x="146" y="17" class="rt rTx" font-size="13">-- V</text>';
  s += '<g class="rIco" transform="translate(196 3)" fill="none" stroke-width="1.5"><path d="M5 13V3a1.8 1.8 0 013.6 0v10a3.6 3.6 0 11-3.6 0z"/><path d="M11 4h3M11 7h2"/></g>';
  s += '<text id="r3Ect" x="216" y="17" class="rt rTx" font-size="13" text-anchor="start">-- °C</text>';
  R3Z.forEach(z => {
    s += '<path d="' + rRing(cx, cy, 86, 111, z[0] + g, z[1] - g) + '" fill="' + z[2] + '"/>';
    s += '<path d="' + rArc(cx, cy, 113.6, z[0] + g, z[1] - g) + '" stroke="' + z[2] + '" stroke-width="1.4" fill="none"/>';
    const mid = (z[0] + z[1]) / 2, th = 360 - mid, p = rPt(cx, cy, 98.5, mid);
    s += '<text transform="translate(' + r1f(p[0]) + " " + r1f(p[1]) + ") rotate(" + (90 - th).toFixed(1) + ')" text-anchor="middle" dy="3" font-size="' + (z[3].length > 8 ? 8.2 : 10.5) + '" font-weight="800" fill="#000" fill-opacity=".42">' + z[3] + '</text>';
  });
  [[10, "10.0"], [12, "12.0"], [12.5, "12.5"], [13, "13.0"], [14.7, "14.7"], [16, "16.0"], [18, "18.0"], [20, "20.0"]].forEach(l => {
    const m = r3Deg(l[0]), p = rPt(cx, cy, 124, 360 - m), end = l[0] === 10 || l[0] === 20;
    s += '<text x="' + r1f(end ? (l[0] === 10 ? cx - 113 : cx + 113) : p[0]) + '" y="' + r1f(end ? cy + 12 : p[1] + 3.4) + '" class="rt rTx" text-anchor="middle" font-size="9.5">' + l[1] + '</text>';
  });
  s += '<g id="r3Ptr" style="display:none" transform="rotate(270 ' + cx + " " + cy + ')"><line x1="' + (cx + 86.1) + '" y1="' + cy + '" x2="' + (cx + 111.5) + '" y2="' + cy + '" class="r3PtrO" stroke-width="5.4" stroke-linecap="round"/><line x1="' + (cx + 86.1) + '" y1="' + cy + '" x2="' + (cx + 111.5) + '" y2="' + cy + '" class="r3PtrI" stroke-width="3.1" stroke-linecap="round" filter="url(#r3glow)"/></g>';
  s += '<text id="r3Af" x="144" y="147" class="rt rTx" text-anchor="middle" font-size="62">--</text>';
  s += T('<text x="144" y="166" class="rt rTx2" text-anchor="middle" font-size="12.5">อัตราส่วน A/F</text>');
  const card = (x, w, th, en, id, unit) =>
    '<rect x="' + x + '" y="174" width="' + w + '" height="35" rx="6" class="rCard"/><text x="' + (x + 7) + '" y="186" class="rt rTx2" font-size="8">' + th + '</text><text x="' + (x + w - 7) + '" y="186" class="rt rTx2" text-anchor="end" font-size="7">' + en + '</text>' +
    '<text id="' + id + '" x="' + (x + 7) + '" y="204" class="rt rTx" font-size="19">--</text>' + (unit ? '<text id="' + id + 'U" x="' + (x + 56) + '" y="204" class="rt rTx2" font-size="9">' + unit + '</text>' : "");
  s += card(7, 88, T("องศาลิ้นเร่ง"), "TPS", "r3Tps") + card(100, 88, T("รอบเครื่องยนต์"), "RPM", "r3Rpm") + card(192.5, 88, T("ค่าหัวฉีด"), "INJECTOR", "r3Inj", "ms");
  return s;
}
function renderR3(L) {
  const ok = !!L, af = ok ? L.af : 0, has = ok && af > 1, now = new Date();
  const ptr = rE("r3Ptr").el;
  if (ptr) { const d = has ? "" : "none"; if (ptr.style.display !== d) ptr.style.display = d; if (has) rAttr("r3Ptr", "transform", "rotate(" + (360 - r3Deg(af)).toFixed(1) + " " + R3C.cx + " " + R3C.cy + ")"); }
  rTxt("r3Af", has ? fx(af, 1) : "--");
  rTxt("r3Bat", ok ? fx(L.bat, 1) + " V" : "-- V");
  const ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null, hot = rEctHot(L);
  rTxt("r3Ect", ok ? Math.round(ect) + " °C" : "-- °C"); rE("r3Ect").el.style.fill = hot ? "#ff2a3a" : "";
  rTxt("r3Tps", ok ? Math.round(tpsShown(L)) + "%" : "--");
  rTxt("r3Rpm", ok ? zRpmTxt(L.rpm) : "--"); rE("r3Rpm").el.style.fill = ok ? rRpmCol(L.rpm) : "";
  rTxt("r3Inj", ok ? rInj(L.inj) : "--");
}

/* ---------- R4 (รหัส r4) : DRAG จับเวลาแข่ง (ตรรกะจับเวลาอยู่ที่เกจ แอปแสดงผล + สั่ง ARM) ---------- */
const R4_STAT = [[T("รอสัญญาณ GPS…"), "#ffae05"], [T("แตะ = ARM พร้อมออกตัว"), ""], [T("พร้อม · ออกตัวได้เลย"), "#2cf58a"], [T("กำลังวิ่ง"), "#ff4646"], [T("จบรอบ · แตะ = รอบใหม่"), "#2cf58a"]];
function buildR4() {
  let s = '<rect width="320" height="24" class="r2Top"/>';
  s += '<text x="8" y="18" class="rt rLbl" font-size="15">DRAG</text><text id="r4Stat" x="147" y="17" class="rt rTx" text-anchor="middle" font-size="12.5">--</text>';
  s += '<text x="246" y="18" class="rt rTx2" font-size="10">GPS</text><circle id="r4Dot" cx="240" cy="12" r="4" fill="#ff3c3c"/><text id="r4Sat" x="312" y="18" class="rt rTx2" text-anchor="end" font-size="11">--</text>';
  s += '<rect x="6" y="28" width="308" height="94" rx="14" class="rCard"/><rect x="122" y="36" width="1" height="78" class="rLine"/>';
  s += '<text x="14" y="43" class="rt rLbl" font-size="9.5">SPEED</text><text x="52" y="43" class="rt rTx2" font-size="9.5">km/h</text><text x="132" y="43" class="rt rLbl" font-size="9.5">TIME</text><text x="160" y="43" class="rt rTx2" font-size="9.5">s</text>';
  s += '<text id="r4Spd" x="114" y="98" class="rt rTx" text-anchor="end" font-size="45">--</text><text id="r4Time" x="308" y="98" class="rt rTx" text-anchor="end" font-size="60">0.00</text>';
  s += '<text x="14" y="117" class="rt rTx2" font-size="8.5">MAX</text><text id="r4Max" x="64" y="117" class="rt rLbl" text-anchor="end" font-size="12">--</text><text x="67" y="117" class="rt rTx2" font-size="8.5">km/h</text>';
  s += '<text x="132" y="117" class="rt rTx2" font-size="8.5">BEST</text><text id="r4Best" x="288" y="117" class="rt rTx" text-anchor="end" font-size="12">--.--</text><text x="293" y="117" class="rt rTx2" font-size="8.5">s</text>';
  s += '<rect x="6" y="126" width="308" height="36" rx="10" class="rCard"/>';
  s += T('<text id="r4Lb" x="12" y="146" class="rt rLbl" font-size="12">ระยะ</text><text id="r4Dist" x="138" y="151" class="rt rTx" text-anchor="end" font-size="17">0</text><text id="r4Un" x="142" y="146" class="rt rTx2" font-size="12">m</text>');
  s += '<rect x="198" y="138" width="108" height="10" rx="5" class="rLine" opacity=".35"/><rect id="r4Bar" x="198" y="138" width="0" height="10" rx="5" fill="#2da0ff"/><rect x="251.4" y="135" width="1.2" height="16" class="rTx2"/>';
  s += '<text x="198" y="159" class="rt rTx2" font-size="7">0</text><text x="252" y="159" class="rt rTx2" text-anchor="middle" font-size="7">201</text><text x="306" y="159" class="rt rTx2" text-anchor="end" font-size="7">402 m</text>';
  [[6, "0-60", "km/h"], [68, "0-100", "km/h"], [130, "201 m", "1/8 mile"], [192, "402 m", "1/4 mile"], [254, "1000 m", "1 km"]].forEach((c, i) => {
    s += '<rect x="' + c[0] + '" y="166" width="60" height="70" rx="10" class="rCard"/><text x="' + (c[0] + 6) + '" y="181" class="rt rLbl" font-size="11">' + c[1] + '</text>';
    s += '<text id="r4S' + i + '" x="' + (c[0] + 6) + '" y="209" class="rt rTx" font-size="15">--.--</text><text x="' + (c[0] + 52) + '" y="209" class="rt rTx2" font-size="9">s</text><text x="' + (c[0] + 6) + '" y="229" class="rt rTx2" font-size="8.5">' + c[2] + '</text>';
  });
  s += '<rect x="0" y="0" width="320" height="240" fill="transparent" id="r4Hit"/>';
  return s;
}
function renderR4(L) {
  const dg = L && L.dg, btn = $("#rDg");
  const st = dg ? dg[0] : 0, gps = dg ? dg[1] === 1 : false, el = dg ? dg[2] : 0, dist = dg ? dg[3] : 0, res = dg ? dg.slice(4, 8).concat(dg.length > 10 ? dg[10] : -1) : [-1, -1, -1, -1, -1], trap = dg ? dg[8] : -1, best = dg ? dg[9] : -1;
  const sidx = (st === 0 && !gps) ? 0 : st + 1, sp = rSpeed(L), grn = "#18c45a";
  const stat = dg ? R4_STAT[sidx] : [T("ต้องอัปเดตเฟิร์มแวร์เกจ"), "#ffae05"];
  const dl = S.st && Array.isArray(S.st.dl) ? S.st.dl.length : -1;              // ข้อความบันทึกรอบ เหมือนแผ่นป้ายบนเกจ
  let txt = stat[0], col = stat[1];
  if (dl >= 0 && st === 1) txt = dl >= 5 ? T("พร้อม · ทับรอบเก่าสุด") : T("พร้อม · รอบที่ ") + (dl + 1) + "/5";
  if (dl > 0 && st === 3 && dg[11] === 1) txt = T("บันทึกแล้ว ") + dl + "/5";
  rTxt("r4Stat", txt); rE("r4Stat").el.style.fill = col;
  rAttr("r4Dot", "fill", gps ? "#2cf564" : (S.link === "on" ? "#ffae05" : "#ff3c3c"));
  rTxt("r4Sat", S.st && S.st.gsat != null && S.st.gok ? String(S.st.gsat) : "--");
  rTxt("r4Spd", sp != null ? String(Math.round(sp)) : "--");
  rTxt("r4Max", PK.spd >= 0.5 ? String(Math.round(PK.spd)) : "--");     // MAX ความเร็วของเกจ (g_dgMax)
  rTxt("r4Time", (el >= 100 ? el.toFixed(0) : el.toFixed(2))); rE("r4Time").el.style.fill = st === 3 && res[3] >= 0 ? grn : (st === 0 || st === 1 ? "var(--rtx2)" : "");
  const f2 = v => v >= 100 ? v.toFixed(0) : v >= 0 ? v.toFixed(2) : "--.--";               // เหมือน dgNum ของเกจ : >= 100 วินาทีไม่มีทศนิยม
  rTxt("r4Best", f2(best));
  const done = st === 3 && trap > 0;
  rTxt("r4Lb", done ? T("ท้ายระยะ") : T("ระยะ")); rTxt("r4Dist", String(Math.round(done ? trap : dist))); rTxt("r4Un", done ? "km/h" : "m");
  for (let i = 0; i < 5; i++) { rTxt("r4S" + i, f2(res[i])); rE("r4S" + i).el.style.fill = res[i] >= 0 ? grn : "var(--rtx2)"; }
  const fr = Math.min(1, Math.max(0, (st === 3 && res[3] >= 0 ? 402.336 : dist) / 402.336));
  rAttr("r4Bar", "width", (108 * fr).toFixed(1)); rAttr("r4Bar", "fill", st === 3 && res[3] >= 0 ? grn : "#2da0ff");
  if (btn) { btn.textContent = st === 0 ? "ARM" : st === 3 ? T("ล้างผล") : T("ยกเลิก"); btn.disabled = !dg || (st === 0 && !gps); btn.classList.toggle("grn", st === 0 || st === 1); btn.classList.toggle("red", st === 2); }
}

/* ---------- ควบคุมแท็บ / วาดหน้า ---------- */
function rBuild(t) {
  if (RP.built[t]) return;
  const svg = document.getElementById("rSvg-" + t); if (!svg) return;
  svg.innerHTML = t === "r0" ? buildR0() : t === "r1" ? buildR1() : t === "r1p" ? buildR1p() : t === "r3" ? buildR3() : t === "r4" ? buildR4() : buildZ(t);
  RP.built[t] = true;
}
function setRTab(t) {
  if (!RTABS.includes(t)) t = "r1";
  if (t === "r1" && RP.tab !== "r1") { const L0 = live(); r1Peak = L0 ? L0.rpm : 0; }   // เกจรีเซ็ตรอบพีคตอนเข้าหน้า R1
  RP.tab = t; LS.set("nat.rtab", t); rBuild(t);
  $$("#rSide .sb").forEach(b => b.classList.toggle("on", b.dataset.r === t));
  $$(".rsvg").forEach(v => v.classList.toggle("on", v.id === "rSvg-" + t));
  $("#rDg").classList.toggle("hide", t !== "r4");
  S.dirty = true;
}
function renderRpages() {
  const L = live();
  if (RP.tab === "r0") renderR0(L);
  else if (RP.tab === "r1") renderR1(L); else if (RP.tab === "r1p") renderR1p(L); else if (RP.tab === "r3") renderR3(L); else if (RP.tab === "r4") renderR4(S.live && nowMs() - S.liveT < 2500 ? S.live : null); else renderZ(RP.tab, L);
}
function initRpages() {
  $$("#rSide .sb").forEach(b => b.onclick = () => setRTab(b.dataset.r));
  $("#rSvg-r1p").addEventListener("click", e => {
    if (e.target.closest("#r1pTripHit")) { if (S.link === "on") send("C p"); toast(T("รีเซ็ตทริปแล้ว")); }
    else if (e.target.closest("#r1pDialHit")) { PK.rpm = 0; if (S.link === "on") send("C q"); S.dirty = true; toast(T("รีเซ็ต RPM MAX แล้ว")); }
  });
  $("#rGo").onclick = () => { if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); send("G " + R_GAUGE_PAGE[RP.tab]); toast(T("สั่งเกจเด้งไปหน้า ") + ((RNAME[RP.tab]) || RP.tab.toUpperCase())); };
  $("#rDg").onclick = () => { if (S.link !== "on") return toast(T("ยังไม่ได้เชื่อมต่อเกจ")); send("D"); };
  setRTab(QS.get("r") || LS.get("nat.rtab") || "r1");
}
