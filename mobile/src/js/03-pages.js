/* ============================================================
   ไล่รถ (Drive log) + วิเคราะห์อาการ, ตั้งค่า, การนำทาง, เริ่มระบบ
   ============================================================ */
const DV = { tab: "run", viewId: null, sel: { rpm: 1, tps: 1, af: 1, spd: 1, eot: 0, lt: 0, st: 0, bat: 0, map: 0, spk: 0 }, sumT: 0 };
function driveView() {                                  // {rows, running, title}
  if (Rec.on) return { rows: Rec.rows, running: true };
  const ss = sessions();
  if (DV.viewId) { const x = ss.find(s => s.id === DV.viewId); if (x) return { rows: x.rows, running: false, sess: x }; }
  if (ss.length) return { rows: ss[0].rows, running: false, sess: ss[0] };
  return { rows: [], running: false };
}
function renderDrive() {
  const V = driveView(), rows = V.rows, st = calcStats(rows);
  $("#recPill").className = "recPill " + (Rec.on ? "on" : "idle");
  if (DV.tab === "run") {
    put("dMaxSpd", rows.length ? String(Math.round(st.maxSpd)) : "--"); put("dMaxRpm", rows.length ? Math.round(st.maxRpm).toLocaleString("en-US") : "--");
    put("dAvgAf", st.avgAf ? fx(st.avgAf, 1) : "--"); put("dMaxT", rows.length ? String(Math.round(st.maxT)) : "--");
    const dur = st.dur, xmax = Math.max(40, Math.ceil(Math.min(dur, 1e5) / 10) * 10), win = Math.min(xmax, 120), xmin = xmax > 120 ? xmax - 120 : 0;
    const rmax = Math.max(10000, Math.ceil(st.maxRpm / 2000) * 2000);
    const pts = f => rows.map(r => [r[0], f(r)]);
    drawChart($("#drvCv"), { xmin, xmax: xmin + win, xticks: tk(xmin, xmin + win, win > 60 ? 20 : 10, v => v + "s"),
      axes: [{ min: 0, max: rmax, ticks: tk(0, rmax, 2000, v => v === 0 ? "0" : v / 1000 + "k"), color: "#ff2a3a" }, { min: 0, max: 100, ticks: tk(0, 100, 20), color: "#ffe500" }],
      series: [{ pts: pts(r => r[1]), color: "#ff1a1a", ax: 0 }, { pts: pts(r => r[2]), color: "#ffe500", ax: 1 }, { pts: pts(r => r[3] * 3), color: "#1e9bff", ax: 1, w: 2.6 }],
      legend: [["RPM", "#ff1a1a"], ["AF", "#1e9bff"], ["TPS", "#ffe500"]] });
  } else if (DV.tab === "graph") renderDrvGraph(rows);
  else if (DV.tab === "sum" && nowMs() - DV.sumT > 1500) { DV.sumT = nowMs(); renderSummary(V); }
}
const GS = [["rpm", "RPM", "#ff1a1a", 1, r => r[1], 0, () => Math.max(10000, cfg.rpmMax * .8)], ["tps", "TPS", "#ffe500", 1, r => r[2], 0, () => 100], ["af", "AF", "#1e9bff", 1, r => r[3], 8, () => 20],
  ["spd", T("ความเร็ว"), "#ffffff", 1, r => r[5], 0, () => 200], ["eot", T("อุณหภูมิ"), "#ff7a00", 1, r => r[4], 0, () => 130], ["lt", "LTFT", "#36f902", 1, r => r[7], -25, () => 25],
  ["st", "STFT", "#39cdfc", 1, r => r[8], -25, () => 25], ["bat", T("แบต"), "#d608f7", 1, r => r[6], 8, () => 16], ["map", "MAP", "#37dbff", 1, r => r[9], 0, () => 110], ["spk", T("จุดระเบิด"), "#ffdd01", 1, r => r[10], 0, () => 45]];
function buildGTgl() {
  $("#gTgl").innerHTML = GS.map(g => '<button class="chip' + (DV.sel[g[0]] ? " on" : "") + '" data-g="' + g[0] + '" style="flex:0 0 auto;padding:0 12px;min-width:0;border-color:' + g[2] + '">' + g[1] + "</button>").join("");
}
function renderDrvGraph(rows) {
  const st = calcStats(rows), xmax = Math.max(40, Math.ceil(st.dur / 10) * 10), xmin = xmax > 300 ? xmax - 300 : 0;
  const series = GS.filter(g => DV.sel[g[0]]).map(g => ({ pts: rows.map(r => [r[0], (g[4](r) - g[5]) / (g[6]() - g[5]) * 100]), color: g[2], ax: 0, w: 2.8 }));
  drawChart($("#drvCv2"), { xmin, xmax, xticks: tk(xmin, xmax, (xmax - xmin) > 100 ? 60 : 10, v => v + "s"), axes: [{ min: 0, max: 100, ticks: tk(0, 100, 25, v => v + "%"), color: "#cfd8ea" }], series, pad: { l: 70, r: 24, t: 64 } });
}
function sev(level, title, text) { return '<div class="sumcard ' + level + '"><div class="dot"></div><div><h5>' + title + "</h5><p>" + text + "</p></div></div>"; }
function analyze(rows) {
  const out = [], st = S.st || {}, avg = (a, f) => a.length ? a.reduce((s, r) => s + f(r), 0) / a.length : null, sd = (a, f) => { if (a.length < 3) return 0; const m = avg(a, f); return Math.sqrt(avg(a, r => (f(r) - m) ** 2)); };
  const valid = rows.filter(r => r[3] > 5);
  if (rows.length < 20) return [sev("info", T("ข้อมูลยังน้อย"), T("ต้องมีข้อมูลอย่างน้อยประมาณ 10 วินาทีขึ้นไป — กด REC ที่แท็บ \"ไล่รถ\" แล้วขับหรือเร่งเครื่องตามปกติ จากนั้นกด หยุด"))];
  const wot = valid.filter(r => r[2] >= 70 && r[1] > 3000), cru = valid.filter(r => r[2] >= 5 && r[2] <= 35 && r[1] >= 2000 && r[1] <= 6000), idl = valid.filter(r => r[1] >= 900 && r[1] <= 2200 && r[2] < 6);
  if (wot.length >= 3) { const a = avg(wot, r => r[3]); out.push(a > 13.8 ? sev("bad", T("เปิดคันเร่งมาก: ผสมบาง (AF ") + a.toFixed(1) + ")", T("ช่วงคันเร่ง ≥70% ผสมบางกว่าเป้าหมาย 12.2–13.2 เสี่ยงร้อน/น็อค/กำลังตก ควรเติมน้ำมันที่ช่วงรอบนี้ หรือตรวจรั่วอากาศ/หัวฉีด/ปั๊ม")) :
    a < 11.5 ? sev("warn", T("เปิดคันเร่งมาก: ผสมหนา (AF ") + a.toFixed(1) + ")", T("น้ำมันหนาเกินไป เปลืองและอาจทำให้รอบแรงไม่ไป/หัวเทียนดำ ลองลดน้ำมันช่วงนี้")) : sev("ok", T("เปิดคันเร่งมาก: AF ") + a.toFixed(1) + T(" ปกติ"), T("อยู่ในช่วงที่เหมาะกับการเร่งเต็ม (ประมาณ 11.5–13.8)"))); }
  else out.push(sev("info", T("ยังไม่มีช่วงเร่งเต็ม"), T("ไม่พบข้อมูลช่วงคันเร่ง ≥70% และรอบ >3000 — ลองเร่งช่วงที่ปลอดภัยแล้วบันทึกใหม่")));
  if (cru.length >= 5) { const a = avg(cru, r => r[3]); out.push(a > 16 ? sev("bad", T("ช่วงเดินทาง: บางเกิน (AF ") + a.toFixed(1) + ")", T("อาจมีอาการสะอึก/เร่งไม่ขึ้น/ร้อน — เช็กรั่วอากาศ ท่อไอดี และค่าน้ำมันช่วงคันเร่งน้อย")) : a < 13.2 ? sev("warn", T("ช่วงเดินทาง: หนา (AF ") + a.toFixed(1) + ")", T("ช่วงคันเร่งน้อยหนากว่าปกติ อาจเปลืองน้ำมัน")) : sev("ok", T("ช่วงเดินทาง: AF ") + a.toFixed(1) + T(" ปกติ"), T("ผสมอยู่ในช่วงประหยัด/ลื่น (ประมาณ 13.2–16)"))); }
  if (idl.length >= 5) { const s = sd(idl, r => r[3]); out.push(s > 1.2 ? sev("warn", T("รอบเดินเบา: AF แกว่ง (±") + s.toFixed(1) + ")", T("เดินเบาไม่นิ่ง/สะดุด — ตรวจหัวเทียน หัวฉีด รั่วอากาศ และสายเซ็นเซอร์ O2")) : sev("ok", T("รอบเดินเบา: นิ่งดี"), T("AF แกว่งเพียง ±") + s.toFixed(1))); }
  const lt = avg(rows, r => Math.abs(r[7])), sts = sd(rows, r => r[8]);
  out.push(lt > 8 ? sev("bad", T("ค่าชดเชยระยะยาว (LTFT) สูง: เฉลี่ย ±") + lt.toFixed(1) + "%", T("ECU ต้องชดเชยมาก แปลว่าการจ่ายน้ำมัน/อากาศผิดจากแมพ — ตรวจรั่วอากาศ หัวฉีดตัน ปั๊มอ่อน หรือรีเซ็ตค่าเรียนรู้")) : lt > 4 ? sev("warn", T("LTFT ค่อนข้างสูง ±") + lt.toFixed(1) + "%", T("เริ่มชดเชยมากกว่าปกติ ควรติดตามต่อ")) : sev("ok", T("ค่าชดเชย (LTFT) ปกติ"), T("เฉลี่ย ±") + lt.toFixed(1) + "%"));
  if (sts > 6) out.push(sev("warn", T("STFT แกว่งมาก (σ ") + sts.toFixed(1) + "%)", T("ค่าชดเชยระยะสั้นแกว่ง อาจเป็นเซ็นเซอร์ O2 เริ่มเสื่อม/โหมดเด้ง (ยังไม่ล็อกโหมด)")));
  const bn = rows.filter(r => r[12]).length; if (bn > rows.length * .2) out.push(sev("warn", T("โหมดเด้ง ") + Math.round(bn / rows.length * 100) + T("% ของเวลา"), T("ECU ยังไม่ล็อกโหมด — ควรล็อกโหมดด่วนก่อนไล่รถเพื่อให้ผลแม่นยำ")));
  const mt = Math.max.apply(null, rows.map(r => r[4])), lim = st.tC || 110;
  out.push(mt >= lim ? sev("bad", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C (เกินที่ตั้งเตือน ") + lim + "°C)", T("เครื่องร้อน — ตรวจน้ำหล่อเย็น/น้ำมันเครื่อง พัดลม และอย่าเร่งต่อเนื่อง")) : mt >= lim - 12 ? sev("warn", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C ใกล้ค่าเตือน"), T("ควรระวังการเร่งหนักต่อเนื่อง")) : sev("ok", T("อุณหภูมิสูงสุด ") + mt.toFixed(0) + T("°C ปกติ"), T("ต่ำกว่าค่าเตือน ") + lim + "°C"));
  const mr = Math.max.apply(null, rows.map(r => r[1])), sr = st.sR || 9000, over = rows.filter(r => r[1] >= sr).length;
  if (over) out.push(sev("info", T("รอบเกินจุดเปลี่ยนเกียร์ ") + over + T(" ตัวอย่าง"), T("รอบสูงสุด ") + Math.round(mr).toLocaleString("en-US") + T(" rpm (ตั้งเตือนไว้ที่ ") + sr + ")"));
  const bmin = Math.min.apply(null, rows.map(r => r[6]).filter(v => v > 1)); if (isFinite(bmin) && bmin < cfg.battLow) out.push(sev("warn", T("แบตเตอรี่ต่ำสุด ") + bmin.toFixed(1) + " V", T("แรงดันต่ำขณะวิ่ง ตรวจชุดชาร์จ/แบตเตอรี่")));
  if (S.dtc && S.dtc.valid && S.dtc.cur.length) out.push(sev("bad", T("พบ DTC ") + S.dtc.cur.length + T(" รายการ"), S.dtc.cur.map(d => { const x = dtcInfo(d); return x.code + " " + x.desc; }).join(" , ") + T(" — ดูที่หน้า DTC")));
  return out;
}
function renderSummary(V) {
  const ss = sessions(); let h = analyze(V.rows).join("");
  h += T('<div class="sessions"><h5>การไล่รถที่บันทึกไว้') + "</h5>" + (ss.length ? ss.map(s => '<div class="srow"><div class="grow"><b>' + new Date(s.t0).toLocaleString("th-TH", { dateStyle: "short", timeStyle: "short" }) + "</b> — " + fmtDur(s.st.dur) + T(" นาที<small>เร็วสุด ") + Math.round(s.st.maxSpd) + " km/h • " + Math.round(s.st.maxRpm) + T(" rpm • AF เฉลี่ย ") + fx(s.st.avgAf, 1) + " • " + Math.round(s.st.maxT) + "°C</small></div>" +
    '<button class="btn sm" data-sopen="' + s.id + T('">ดู</button><button class="btn sm ghost" data-scsv="') + s.id + '">CSV</button><button class="btn sm red" data-sdel="' + s.id + T('">ลบ</button></div>')).join("") : T('<div class="note">ยังไม่มีข้อมูล — กด REC ที่แท็บ "ไล่รถ"</div>')) + "</div>";
  $("#sumWrap").innerHTML = h;
}
function setDvTab(t) {
  DV.tab = t; $$("#drvTabs .tabb").forEach(b => b.classList.toggle("on", b.dataset.dv === t));
  ["run", "graph", "sum"].forEach(k => $("#dv-" + k).classList.toggle("on", k === t)); DV.sumT = 0; S.dirty = true;
}
function initDrive() {
  $$("#drvTabs .tabb").forEach(b => b.onclick = () => setDvTab(b.dataset.dv));
  $("#recPill").onclick = () => { if (Rec.on) return; if (S.link !== "on") toast(T("ยังไม่ได้เชื่อมต่อเกจ — จะบันทึกเมื่อมีข้อมูล")); recStart(); };
  $("#recStop").onclick = () => { if (Rec.on) recStop(); else toast(T("ยังไม่ได้เริ่มบันทึก (กด REC)")); };
  buildGTgl();
  $("#gTgl").onclick = e => { const b = e.target.closest("button"); if (!b) return; DV.sel[b.dataset.g] = DV.sel[b.dataset.g] ? 0 : 1; b.classList.toggle("on"); S.dirty = true; };
  $("#sumWrap").onclick = async e => {
    const b = e.target.closest("button"); if (!b) return; const ss = sessions();
    if (b.dataset.sopen) { DV.viewId = +b.dataset.sopen; DV.sumT = 0; toast(T("แสดงการไล่รถที่เลือก")); setDvTab("run"); }
    else if (b.dataset.scsv) { const s = ss.find(x => x.id === +b.dataset.scsv); if (s) exportCsv(s.rows, "nat-drive-" + s.id + ".csv"); }
    else if (b.dataset.sdel && await confirmBox(T("ลบการไล่รถนี้?"), T("ลบ"))) { LS.set("nat.sess", JSON.stringify(ss.filter(x => x.id !== +b.dataset.sdel))); if (DV.viewId === +b.dataset.sdel) DV.viewId = null; DV.sumT = 0; S.dirty = true; }
  };
  window.onSessions = () => { DV.sumT = 0; DV.viewId = null; S.dirty = true; };
}

/* ============================================================
   ตั้งค่า
   ============================================================ */
const SETT = { theme: T("สีหน้าจอเกจ"), ui: T("ตั้งค่าการแสดงผล (UI)"), log: T("ตั้งค่าการเก็บข้อมูล / Log"), veh: T("เลือกโมเดลรถ / โปรโตคอล"), conn: T("การเชื่อมต่อ ECU / เกจ (Wi-Fi)"), alert: T("แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)"), flash: T("แฟลช ECU ผ่าน Wi-Fi"), sdfiles: T("ไฟล์ในการ์ด SD"), logo: T("เปลี่ยนโลโก้หน้าบูตของเกจ"), wifi: T("เปลี่ยนชื่อ / รหัส Wi-Fi ของเกจ"), about: T("เกี่ยวกับแอป") };
let setSub = null;
const oh = (t, sub, right) => '<div class="opt"><div class="t">' + t + (sub ? "<small>" + sub + "</small>" : "") + '</div><div class="r">' + (right || "") + "</div></div>";
const osw = (id, on) => '<div class="sw' + (on ? " on" : "") + '" data-sw="' + id + '"></div>';
const oseg = (id, arr, cur) => '<div class="seg">' + arr.map(a => '<button data-seg="' + id + '" data-v="' + a[0] + '" class="' + (String(a[0]) === String(cur) ? "on" : "") + '">' + a[1] + "</button>").join("") + "</div>";
const ostep = (id, val, unit) => '<button class="stepbtn" data-st="' + id + '" data-d="-1">−</button><span class="val num">' + val + (unit || "") + '</span><button class="stepbtn" data-st="' + id + '" data-d="1">+</button>';
const obtn = (act, label, cls) => '<button class="btn sm ' + (cls || "") + '" data-act="' + act + '">' + label + "</button>";
const okv = (k, v) => '<div class="kv"><span>' + k + "</span><b>" + v + "</b></div>";
function fmtUp(s) { return pad2(Math.floor(s / 3600)) + ":" + pad2(Math.floor(s / 60 % 60)) + ":" + pad2(Math.floor(s % 60)); }
const GPSTXT = { off: T("ปิด"), ok: T("ได้สัญญาณ"), wait: T("รอสัญญาณ…"), denied: T("ไม่ได้รับอนุญาต"), nosupport: T("ใช้ไม่ได้ในหน้าเว็บนี้ (ต้องใช้แอป)") };
function renderSetSub() {
  if (setSub === "flash" || setSub === "sdfiles" || setSub === "logo" || setSub === "theme" || setSub === "wifi") return;   // หน้าแฟลช/โลโก้/ธีมมีกล่องของตัวเอง ไม่วาดซ้ำ
  const st = S.st || {}, box = $("#setOpts"); let h = "";
  switch (setSub) {
    case "rot": {
      const on = S.link === "on" && st.rot != null, cur = st.rot ? 1 : 0;
      const card = (v, name) => '<button data-rot="' + v + '" style="flex:1;padding:14px;border-radius:16px;background:#070b12;color:#fff;border:3px solid ' + (on && cur === v ? "#2f8dff" : "#1b3a6e") + '"><img src="' + ROT.img + '" alt="หน้าโฮม" style="display:block;width:100%;height:230px;object-fit:contain;margin-bottom:8px;transform:rotate(' + v * 180 + 'deg)"><div style="font-size:27px;font-weight:700">' + (on && cur === v ? "● " : "○ ") + name + '</div></button>';
      const btn = (v, t) => '<button data-rot="' + v + '" class="opt" style="justify-content:center;color:inherit;font-size:24px">' + t + '</button>';
      h = '<div style="display:flex;gap:12px">' + card(0, "ปกติ (0°)") + card(1, "กลับหัว (180°)") + '</div>';
      if (!on) h += oh("กรุณาเชื่อมต่อเกจก่อน", "", "");
      else if (st.calp) h += oh("รอเช็คทัชที่จอเกจ", "แตะ 5 จุดภายใน 60 วินาที", "") + btn("x", "ยกเลิก กลับเป็นค่าเดิม");
      else if (ROT.ask != null && ROT.ask !== cur) h += oh("เกจจะรีสตาร์ท แล้วให้เช็คทัช 1 ครั้ง", "เปลี่ยนตอนจอดรถเท่านั้น ถ้าเกจไม่รีสตาร์ท ให้ตรวจว่ารถไม่ได้วิ่งและไม่ได้แฟลช ECU", "") + btn("ok", "ยืนยัน");
      break;
    }
    case "ui":
      h = oh(T("โหมดกลางวัน"), T("พื้นสว่าง อ่านง่ายกลางแดด — แอปและหน้าจอเกจเปลี่ยนพร้อมกัน"), osw("day", cfg.day)) +
        oh(T("ความสว่างหน้าจอเกจ"), T("ปรับที่ตัวเกจ (บันทึกในเกจ)"), '<input type="range" min="10" max="255" value="' + (st.bri || 200) + '" data-rng="bri">') +
        oh(T("ภาษา / Language"), T("เปลี่ยนทั้งแอปและหน้าจอเกจพร้อมกัน"), oseg("lang", [[0, "English"], [1, "ไทย"]], LANG === "th" ? 1 : 0)) +
        oh(T("ค้างหน้าจอแอปไว้"), T("ไม่ให้จอมือถือดับขณะใช้งาน"), osw("wake", cfg.wake)) +
        oh(T("เริ่มโซนสีแดงของวงรอบ"), T("สีของวงรอบบนหน้า Home"), ostep("redStart", cfg.redStart)) +
        oh(T("รอบสูงสุดของวงรอบ"), "", oseg("rpmMax", [[10000, "10,000"], [11000, "11,000"], [12000, "12,000"], [14000, "14,000"]], cfg.rpmMax)) +
        oh(T("แสดงเต็มจอ"), "", obtn("fs", T("เต็มจอ"))) +
        oh(T("รีเซ็ตทัชหน้าจอเกจ"), T("ปรับทัช 5 จุดที่ตัวเกจ (ตั้งค่า > DISPLAY > TOUCH) ; ถ้าปรับแล้วกดไม่ตรง กดนี่เพื่อกลับค่าโรงงาน"), obtn("touchrst", T("รีเซ็ตทัช"), "red"));
      break;
    case "log":
      h = oh(T("อัตราเก็บข้อมูลขณะ REC"), T("ครั้งต่อวินาที"), oseg("logHz", [[1, "1 Hz"], [2, "2 Hz"], [5, "5 Hz"]], cfg.logHz)) +
        oh(T("เวลาสูงสุดต่อรอบ"), T("หยุดบันทึกอัตโนมัติเมื่อครบ"), oseg("logMax", [[5, T("5 นาที")], [10, "10"], [20, "20"], [30, "30"]], cfg.logMax)) +
        oh(T("เริ่ม/หยุด REC อัตโนมัติ"), T("เริ่มเมื่อเครื่องติด หยุดเมื่อดับเกิน 10 วินาที"), osw("autoRec", cfg.autoRec)) +
        oh(T("บันทึกตารางแมพ AF ที่เกจ"), T("เกจบันทึก AF/INJ/IGT ตามรอบ×TPS ตลอดเวลา"), osw("rec", st.rec)) +
        oh(T("เซฟ / ล้างตารางแมพที่เกจ"), T("จำนวนช่องที่มีข้อมูล ") + (st.cells || 0), obtn("msave", T("เซฟแมพ")) + obtn("mclr", T("ล้างแมพ"), "red")) +
        oh(T("การไล่รถที่เก็บในแอป"), sessions().length + T(" รายการ"), obtn("csvlast", T("ส่งออก CSV"), "ghost") + obtn("clrsess", T("ล้างทั้งหมด"), "red"));
      break;
    case "veh":
      h = oh(T("รุ่นรถ (วิธีอ่านอุณหภูมิเครื่อง ECT)"), T("เลือกให้ตรงกับรถ มีผลกับค่าอุณหภูมิ"), oseg("veh", [[1, T("ออโต้")], [2, T("ออโต้ (Giorno)")], [0, T("เกียร์")]], st.veh != null ? st.veh : 1)) +
        oh(T("โปรโตคอล"), "Honda PGM-FI K-Line 10400 baud 8N1", '<b style="color:#ffd400;font-size:22px">K-Line</b>') +
        oh(T("เปิดอ่าน ECU"), T("ปิดเพื่อหยุดสื่อสาร K-Line"), osw("ecuOn", st.ecuOn));
      break;
    case "conn": {
      const L = S.live, es = S.link !== "on" ? "—" : !L ? "—" : [T("ปิด"), T("กำลังเชื่อมต่อ"), T("เชื่อมต่อแล้ว"), T("โหมดทดลอง")][L.s];
      h = oh(T("สถานะเกจ"), S.link === "on" ? T("ต่อ Wi-Fi {0} แล้ว").replace("{0}", st.ssid || "NAT-GAUGE") : T("ยังไม่ได้เชื่อมต่อ"), '<b style="color:' + (S.link === "on" ? "#2cf53a" : "#ff3b3b") + ';font-size:24px">' + (S.link === "on" ? "ONLINE" : "OFFLINE") + "</b>") +
        oh(T("สถานะ ECU"), T("จำนวนมือถือที่ต่อเกจ: ") + (st.cl != null ? st.cl : "--"), '<b style="color:#ffd400;font-size:24px">' + es + "</b>") +
        oh(T("ที่อยู่เกจ (IP)"), T("ค่าเริ่มต้น 192.168.4.1 — Wi-Fi: ") + (st.ssid || cfg.wifiName || "NAT-GAUGE"), '<input type="text" id="ipIn" inputmode="decimal" autocomplete="off" autocapitalize="off" spellcheck="false" placeholder="192.168.4.1" value="' + (cfg.ip || "") + '">' + obtn("reconn", T("เชื่อมต่อใหม่"))) +
        oh(T("ต่อ ECU ใหม่"), T("เริ่มเซสชัน K-Line อีกครั้ง"), obtn("ecure", T("ต่อ ECU ใหม่"))) +
        oh(T("ใช้ GPS มือถือวัดความเร็ว"), T("สถานะ: ") + (GPSTXT[S.gps.state] || "--"), osw("gps", cfg.gps)) +
        oh(T("แหล่งความเร็ว (เกจและแอป)"), T("อัตโนมัติ = โมดูล GPS > มือถือ > ECU"), oseg("spd", [[0, T("อัตโนมัติ")], [1, "ECU"], [2, T("มือถือ")], [3, T("โมดูล GPS")]], st.spd || 0)) +
        oh(T("โมดูล GPS ที่เกจ (NEO-6M)"), T("ต่อ TX ของโมดูลเข้า IO35 ของเกจ"), '<b style="color:' + (st.gfx ? "#2cf53a" : st.gok ? "#ffd400" : "#ff3b3b") + ';font-size:22px">' + (st.gfx ? T("ล็อกแล้ว · ") + st.gsat + T(" ดาว") : st.gok ? T("กำลังหาดาว…") : T("ไม่พบโมดูล")) + "</b>");
    } break;
    case "alert":
      h = oh(T("เตือนเครื่องร้อน"), T("เกจเตือนที่จอด้วย"), osw("tOn", st.tOn)) + oh(T("อุณหภูมิที่เตือน"), "", ostep("tC", st.tC != null ? st.tC : 110, "°C")) +
        oh(T("เตือนเปลี่ยนเกียร์"), "", osw("sOn", st.sOn)) + oh(T("รอบที่เตือน"), "", ostep("sR", st.sR != null ? st.sR : 9000)) +
        oh(T("เตือนผสมบาง (AF สูง)"), T("ตอนคันเร่ง ≥60% ในแอป"), osw("afLeanOn", cfg.afLeanOn)) + oh(T("AF บางกว่า"), "", ostep("afLean", cfg.afLean.toFixed(1))) +
        oh(T("เตือนน้ำมันหนา (AF ต่ำ)"), "", osw("afRichOn", cfg.afRichOn)) + oh(T("AF หนากว่า"), "", ostep("afRich", cfg.afRich.toFixed(1))) +
        oh(T("เตือนแบตเตอรี่ต่ำ"), "", osw("battOn", cfg.battOn)) + oh(T("แรงดันต่ำกว่า"), "", ostep("battLow", cfg.battLow.toFixed(1), " V")) +
        oh(T("สั่นเมื่อเตือน"), "", osw("vib", cfg.vib)) + oh(T("เสียงบี๊บเมื่อเตือน"), "", osw("beep", cfg.beep)) + oh(T("ทดสอบการแจ้งเตือน"), "", obtn("testal", T("ทดสอบ")));
      break;
    case "about":
      h = '<div class="about"><svg class="logo" style="height:64px" viewBox="0 0 270 52">' + $(".logo").innerHTML + T('</svg><div style="font-size:24px;font-weight:700">NAT Smart Gauge</div><div class="note">เวอร์ชันแอป 2.0.0 — เกจส่งเฉพาะค่า หน้าจอวาดบนมือถือ</div></div>') +
        '<div class="box">' + okv(T("รหัส ECU"), (st.id || "--") + (st.mdl ? "  (" + st.mdl + ")" : "")) + okv(T("จำนวนแฟลช ECU"), st.fl >= 0 && st.fl != null ? st.fl : "--") + okv(T("อัตราอ่าน ECU"), st.rate != null ? fx(st.rate, 1) + " Hz" : "--") + okv(T("ข้อผิดพลาดการอ่าน"), st.err != null ? st.err : "--") +
        okv(T("หน่วยความจำว่างของเกจ"), st.heap ? Math.round(st.heap / 1024) + " KB" : "--") + okv(T("เกจเปิดมานาน"), st.up != null ? fmtUp(st.up) : "--") + okv(T("Wi-Fi เกจ"), st.ssid || "--") + okv(T("ตัวอย่างแมพที่เกจ"), st.pts != null ? st.pts : "--") + "</div>" +
        T('<div class="note">ค่า MAP / IAT / ความเร็วจาก ECU แสดงเมื่อเกจส่งมา; ความเร็วบนแอปใช้ GPS มือถือ</div>');
      break;
  }
  if (box._h !== h) { box.innerHTML = h; box._h = h; injectIcons(box); }
}
const ROT = { ask: null, img: "data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAzMjAgMjQwIiBmb250LWZhbWlseT0ic2Fucy1zZXJpZiIgZm9udC13ZWlnaHQ9ImJvbGQiPjxyZWN0IHdpZHRoPSIzMjAiIGhlaWdodD0iMjQwIiBmaWxsPSIjMDUwNzBjIi8+PHBhdGggZD0iTTI5LjcgOTcuMyBMMzIuMyA3OC41IEw0Ny44IDgzLjAgTDQ1LjggOTcuM1oiIGZpbGw9IiMwMDQ0YWMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMjMuMyA5Ny4yIEwyNi4yIDc2LjggTDMwLjYgNzguMCBMMjcuOSA5Ny4zWiIgZmlsbD0iIzAwNDRhYyIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik0zMy4zIDc1LjQgTDQxLjcgNTguNSBMNTUuMCA2Ny42IEw0OC42IDgwLjZaIiBmaWxsPSIjMDAwMDdiIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTI3LjIgNzMuNCBMMzYuNCA1NC45IEw0MC4yIDU3LjUgTDMxLjYgNzQuOVoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNNDMuNiA1NS45IEw1Ny4wIDQyLjUgTDY2LjcgNTUuMyBMNTYuNSA2NS41WiIgZmlsbD0iIzAwMDg3YiIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik0zOC41IDUyLjAgTDUzLjEgMzcuNCBMNTUuOSA0MS4wIEw0Mi4yIDU0LjhaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTU5LjYgNDAuNSBMNzYuNSAzMi4wIEw4MS43IDQ3LjMgTDY4LjcgNTMuOFoiIGZpbGw9IiMwMDE0ODMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNNTYuMCAzNS4zIEw3NC40IDI2LjAgTDc1LjkgMzAuMyBMNTguNiAzOS4xWiIgZmlsbD0iIzAwMWNmZiIgb3BhY2l0eT0iMSIvPjxwYXRoIGQ9Ik03OS42IDMxLjAgTDk4LjMgMjguMyBMOTguNCA0NC40IEw4NC4xIDQ2LjVaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTc3LjggMjQuOSBMOTguMiAyMS45IEw5OC4zIDI2LjUgTDc5LjEgMjkuM1oiIGZpbGw9IiMwMDQ0YWMiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMTA1LjYgMjguMCBMMTMzLjEgMjguMCBMMTI4LjYgNDQuMCBMMTAxLjEgNDQuMFoiIGZpbGw9IiMwMDAwN2IiIG9wYWNpdHk9IjEiLz48cGF0aCBkPSJNMTA3LjMgMjIuMCBMMTM0LjggMjIuMCBMMTMzLjYgMjYuMCBMMTA2LjEgMjYuMFoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjEiLz48dGV4dCB4PSIxMTguMSIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjU8L3RleHQ+PHBhdGggZD0iTTEzNS4zIDI4LjAgTDE2Mi44IDI4LjAgTDE1OC4zIDQ0LjAgTDEzMC44IDQ0LjBaIiBmaWxsPSIjMDAwODdiIiBvcGFjaXR5PSIxIi8+PHBhdGggZD0iTTEzNy4wIDIyLjAgTDE2NC41IDIyLjAgTDE2My40IDI2LjAgTDEzNS45IDI2LjBaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIxIi8+PHRleHQgeD0iMTQ3Ljg1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+NjwvdGV4dD48cGF0aCBkPSJNMTY1LjEgMjguMCBMMTkyLjYgMjguMCBMMTg4LjEgNDQuMCBMMTYwLjYgNDQuMFoiIGZpbGw9IiMwMDE0ODMiIG9wYWNpdHk9IjAuMjIiLz48cGF0aCBkPSJNMTY2LjggMjIuMCBMMTk0LjMgMjIuMCBMMTkzLjEgMjYuMCBMMTY1LjYgMjYuMFoiIGZpbGw9IiMwMDFjZmYiIG9wYWNpdHk9IjAuMjIiLz48dGV4dCB4PSIxNzcuNiIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjc8L3RleHQ+PHBhdGggZD0iTTE5NC44IDI4LjAgTDIyMi4zIDI4LjAgTDIxNy44IDQ0LjAgTDE5MC4zIDQ0LjBaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTE5Ni41IDIyLjAgTDIyNC4wIDIyLjAgTDIyMi45IDI2LjAgTDE5NS40IDI2LjBaIiBmaWxsPSIjMDA0NGFjIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjA3LjM1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+ODwvdGV4dD48cGF0aCBkPSJNMjI0LjYgMjguMCBMMjUyLjEgMjguMCBMMjQ3LjYgNDQuMCBMMjIwLjEgNDQuMFoiIGZpbGw9IiMwMDAwN2IiIG9wYWNpdHk9IjAuMjIiLz48cGF0aCBkPSJNMjI2LjMgMjIuMCBMMjUzLjggMjIuMCBMMjUyLjYgMjYuMCBMMjI1LjEgMjYuMFoiIGZpbGw9IiMwMDA0N2IiIG9wYWNpdHk9IjAuMjIiLz48dGV4dCB4PSIyMzcuMSIgeT0iMTQiIGZvbnQtc2l6ZT0iNyIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjk8L3RleHQ+PHBhdGggZD0iTTI1NC4zIDI4LjAgTDI4MS44IDI4LjAgTDI3Ny40IDQ0LjAgTDI0OS44IDQ0LjBaIiBmaWxsPSIjMDAwODdiIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTI1Ni4wIDIyLjAgTDI4My41IDIyLjAgTDI4Mi40IDI2LjAgTDI1NC45IDI2LjBaIiBmaWxsPSIjMDAxMDYyIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjY2Ljg1IiB5PSIxNCIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTA8L3RleHQ+PHBhdGggZD0iTTI4NC4xIDI4LjAgTDMxMS42IDI4LjAgTDMwNy4xIDQ0LjAgTDI3OS42IDQ0LjBaIiBmaWxsPSIjMDAxNDgzIiBvcGFjaXR5PSIwLjIyIi8+PHBhdGggZD0iTTI4NS44IDIyLjAgTDMxMy4zIDIyLjAgTDMxMi4xIDI2LjAgTDI4NC42IDI2LjBaIiBmaWxsPSIjMDAxY2ZmIiBvcGFjaXR5PSIwLjIyIi8+PHRleHQgeD0iMjk2LjYiIHk9IjE0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xMTwvdGV4dD48dGV4dCB4PSIxMy4zMDA1MjE1MDQ0OTMxNDgiIHk9Ijk3LjIwMTIwMDIzODg1Njg0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4wPC90ZXh0Pjx0ZXh0IHg9IjE3Ljc3MTAyNDEwMzE3OTQ3IiB5PSI3MC4xOTcwODMxMjQwODUyMiIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTwvdGV4dD48dGV4dCB4PSIzMC41MzY4MDAzMzk5NTE3NCIgeT0iNDUuOTg0NjM0MDE4MTg0NjY0IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4yPC90ZXh0Pjx0ZXh0IHg9IjUwLjI5MjU3NTQyMzQ1NDU0IiB5PSIyNy4wMzk1MjY4NTM0NTE3OSIgZm9udC1zaXplPSI3IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MzwvdGV4dD48dGV4dCB4PSI3NS4wMTgzNjEzMjMwNDE5NyIgeT0iMTUuMjk4ODYwNTA2MDUzNjg2IiBmb250LXNpemU9IjciIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj40PC90ZXh0PjxyZWN0IHg9IjYiIHk9IjExOCIgd2lkdGg9Ijc0IiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iMTEiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5TUEVFRDwvdGV4dD48dGV4dCB4PSI3NSIgeT0iMTU2IiBmb250LXNpemU9IjE5IiBmaWxsPSIjZmZmIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+ODY8L3RleHQ+PHJlY3QgeD0iODQiIHk9IjExOCIgd2lkdGg9Ijc0IiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iODkiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5BRlI8L3RleHQ+PHRleHQgeD0iMTUzIiB5PSIxNTYiIGZvbnQtc2l6ZT0iMTkiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xNC4yPC90ZXh0PjxyZWN0IHg9IjE2MiIgeT0iMTE4IiB3aWR0aD0iNzQiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWxsPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSIxNjciIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5FQ1QgQzwvdGV4dD48dGV4dCB4PSIyMzEiIHk9IjE1NiIgZm9udC1zaXplPSIxOSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjg4PC90ZXh0PjxyZWN0IHg9IjI0MCIgeT0iMTE4IiB3aWR0aD0iNzQiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWxsPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSIyNDUiIHk9IjEyNyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5UUFMgJTwvdGV4dD48dGV4dCB4PSIzMDkiIHk9IjE1NiIgZm9udC1zaXplPSIxOSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjM1PC90ZXh0PjxyZWN0IHg9IjYiIHk9IjE3OCIgd2lkdGg9IjYwIiBoZWlnaHQ9IjU0IiByeD0iNSIgZmlsbD0iIzBiMTAxOCIgc3Ryb2tlPSIjMmE1YTljIi8+PHRleHQgeD0iMTEiIHk9IjE4NyIgZm9udC1zaXplPSI4IiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj5CQVQgVjwvdGV4dD48dGV4dCB4PSI2MSIgeT0iMjE2IiBmb250LXNpemU9IjE1IiBmaWxsPSIjZmZmIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+MTQuMjwvdGV4dD48cmVjdCB4PSI2OCIgeT0iMTc4IiB3aWR0aD0iNjAiIGhlaWdodD0iNTQiIHJ4PSI1IiBmaWxsPSIjMGIxMDE4IiBzdHJva2U9IiMyYTVhOWMiLz48dGV4dCB4PSI3MyIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPklOSiBtczwvdGV4dD48dGV4dCB4PSIxMjMiIHk9IjIxNiIgZm9udC1zaXplPSIxNSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjIuNDU8L3RleHQ+PHJlY3QgeD0iMTMwIiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjEzNSIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPklHTjwvdGV4dD48dGV4dCB4PSIxODUiIHk9IjIxNiIgZm9udC1zaXplPSIxNSIgZmlsbD0iI2ZmZiIgdGV4dC1hbmNob3I9ImVuZCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjE4LjU8L3RleHQ+PHJlY3QgeD0iMTkyIiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjE5NyIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPk1BUCBrUGE8L3RleHQ+PHRleHQgeD0iMjQ3IiB5PSIyMTYiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xMDE8L3RleHQ+PHJlY3QgeD0iMjU0IiB5PSIxNzgiIHdpZHRoPSI2MCIgaGVpZ2h0PSI1NCIgcng9IjUiIGZpbGw9IiMwYjEwMTgiIHN0cm9rZT0iIzJhNWE5YyIvPjx0ZXh0IHg9IjI1OSIgeT0iMTg3IiBmb250LXNpemU9IjgiIGZpbGw9IiNmZmU1MDAiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPk1PREU8L3RleHQ+PHRleHQgeD0iMzA5IiB5PSIyMTYiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJlbmQiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj4xPC90ZXh0Pjx0ZXh0IHg9IjgiIHk9IjgiIGZvbnQtc2l6ZT0iOCIgZmlsbD0iIzJjZjUzYSIgdGV4dC1hbmNob3I9InN0YXJ0IiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+T05MSU5FPC90ZXh0Pjx0ZXh0IHg9IjgiIHk9IjIwIiBmb250LXNpemU9IjgiIGZpbGw9IiM4YTkzYTYiIHRleHQtYW5jaG9yPSJzdGFydCIgZG9taW5hbnQtYmFzZWxpbmU9ImNlbnRyYWwiPjAwOjAzPC90ZXh0Pjx0ZXh0IHg9IjE4OCIgeT0iODIiIGZvbnQtc2l6ZT0iNDAiIGZpbGw9IiNmZmYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGRvbWluYW50LWJhc2VsaW5lPSJjZW50cmFsIj42LDg1MDwvdGV4dD48dGV4dCB4PSIzMTciIHk9IjEwMyIgZm9udC1zaXplPSI4IiBmaWxsPSIjOGE5M2E2IiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+UlBNPC90ZXh0Pjx0ZXh0IHg9IjIzMiIgeT0iNTIiIGZvbnQtc2l6ZT0iOCIgZmlsbD0iIzhhOTNhNiIgdGV4dC1hbmNob3I9InN0YXJ0IiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+UEVBSzwvdGV4dD48dGV4dCB4PSIzMTIiIHk9IjUyIiBmb250LXNpemU9IjEyIiBmaWxsPSIjZmZlNTAwIiB0ZXh0LWFuY2hvcj0iZW5kIiBkb21pbmFudC1iYXNlbGluZT0iY2VudHJhbCI+NywyMDA8L3RleHQ+PC9zdmc+" };   // รูปหน้าโฮมของเกจ
document.addEventListener("click", e => {
  const b = e.target.closest("[data-rot]"); if (!b) return;
  const v = b.dataset.rot;
  if (S.link !== "on") return toast("กรุณาเชื่อมต่อเกจก่อน");
  if (v === "x") send("O x");
  else if (v === "ok") { send("O " + ROT.ask); ROT.ask = null; }
  else ROT.ask = +v;
  renderSetSub();
});
function openSet(k) {
  ROT.ask = null; SETT.rot = "กลับหัวหน้าจอ 180°";
  setSub = k; $("#setList").style.display = k ? "none" : "flex"; $("#setOpts").style.display = k && k !== "flash" && k !== "sdfiles" && k !== "logo" && k !== "theme" && k !== "wifi" ? "flex" : "none";
  $("#thPane").style.display = k === "theme" ? "flex" : "none"; if (k === "theme" && typeof thOpen === "function") thOpen();
  $("#fpPane").style.display = k === "flash" ? "flex" : "none"; fpOpen(k === "flash");
  $("#sdPane").style.display = k === "sdfiles" ? "flex" : "none"; if (k === "sdfiles") sdOpen();
  $("#lgPane").style.display = k === "logo" ? "flex" : "none"; lgOpen(k === "logo");
  $("#wlPane").style.display = k === "wifi" ? "flex" : "none"; wlOpen(k === "wifi");
  $("#setOpts")._h = null; if (k) renderSetSub(); updateTitle(); S.dirty = true;
}
const STEPS = { redStart: [500, 3000, null], tC: [1, 60, 150], sR: [100, 3000, 12000], afLean: [.5, 13, 20], afRich: [.5, 8, 13], battLow: [.2, 9, 13] };
function initSettings() {
  $$("[data-set]").forEach(b => b.onclick = () => openSet(b.dataset.set));
  const gt = $("#goTuner");   // หน้าจูนแมพ : เปิดจากเว็บของเกจ -> /tuner (ฝังในเฟิร์มแวร์) ; ในแอป -> tuner.html
  if (gt) gt.onclick = () => { const h = location.hostname; location.href = (/^\d+\.\d+\.\d+\.\d+$/.test(h) && h !== "127.0.0.1") ? "/tuner" : "tuner.html"; };
  const daySync = () => { $("#daySw").classList.toggle("on", !!cfg.day); };
  $("#dayRow").onclick = () => { setDay(!cfg.day); daySync(); $("#setOpts")._h = null; if (setSub === "ui") renderSetSub(); toast(cfg.day ? T("เปิดโหมดกลางวัน (เกจเปลี่ยนตาม)") : T("ปิดโหมดกลางวัน (เกจเปลี่ยนตาม)")); };
  daySync();
  initFlashPane();
  initSdPane();
  initLogoPane();
  initWifiPane();
  const box = $("#setOpts");
  box.addEventListener("click", async e => {
    const t = e.target.closest("[data-sw],[data-seg],[data-st],[data-act]"); if (!t) return;
    if (t.dataset.sw) {
      const k = t.dataset.sw, G = ["rec", "tOn", "sOn", "ecuOn"];
      if (G.includes(k)) { const nv = S.st[k] ? 0 : 1; S.st[k] = nv; send("P " + (k === "ecuOn" ? "ecu" : k) + " " + nv); }
      else if (k === "day") { setDay(!cfg.day); toast(cfg.day ? T("เปิดโหมดกลางวัน (เกจเปลี่ยนตาม)") : T("ปิดโหมดกลางวัน (เกจเปลี่ยนตาม)")); }
      else { cfg[k] = !cfg[k]; saveCfg(); if (k === "wake") wakeKick(); if (k === "gps") { cfg.gps ? gpsKick() : gpsStop(); } }
    } else if (t.dataset.seg) {
      const k = t.dataset.seg, v = +t.dataset.v;
      if (k === "lang") { i18nSet(+v ? "th" : "en"); return; } if (["veh", "spd"].includes(k)) gset(k, v); else { cfg[k] = v; saveCfg(); if (k === "rpmMax") { buildDial(); } }
    } else if (t.dataset.st) {
      const k = t.dataset.st, d = +t.dataset.d, sp = STEPS[k], isG = ["tC", "sR"].includes(k), cur = isG ? (S.st[k] || 0) : cfg[k], mx = sp[2] == null ? cfg.rpmMax : sp[2];
      const nv = clamp(+(cur + d * sp[0]).toFixed(2), sp[1], mx);
      if (isG) gset(k, nv); else { cfg[k] = nv; saveCfg(); if (k === "redStart") buildDial(); }
    } else if (t.dataset.act) {
      const a = t.dataset.act;
      if (a === "fs") { const d = document.documentElement; try { (d.requestFullscreen || d.webkitRequestFullscreen).call(d); } catch (x) {} }
      else if (a === "msave") { send("P ms 1"); toast(T("สั่งเกจเซฟแมพแล้ว")); }
      else if (a === "mclr") { if (await confirmBox(T("ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?"), T("ล้างแมพ"))) { gset("mc", 1); toast(T("ล้างแมพแล้ว")); } }
      else if (a === "csvlast") { const v = driveView(); if (v.rows.length) exportCsv(v.rows); else toast(T("ยังไม่มีข้อมูลไล่รถ")); }
      else if (a === "clrsess") { if (await confirmBox(T("ลบการไล่รถที่เก็บไว้ทั้งหมด?"), T("ลบทั้งหมด"))) { LS.del("nat.sess"); DV.viewId = null; toast(T("ลบแล้ว")); } }
      else if (a === "reconn") { cfg.ip = ($("#ipIn").value || "").trim(); saveCfg(); connect(); toast(T("กำลังเชื่อมต่อใหม่…")); }
      else if (a === "touchrst") { if (S.link !== "on") toast(T("ยังไม่ได้เชื่อมต่อเกจ")); else if (await confirmBox(T("กลับไปใช้ค่าทัชหน้าจอเกจจากโรงงาน? (ลบค่าที่ปรับ 5 จุดไว้)"), T("รีเซ็ตทัช"))) { send("C t"); toast(T("สั่งเกจรีเซ็ตทัชแล้ว")); } }
      else if (a === "ecure") { if (S.link === "on") { send("C n"); toast(T("สั่งต่อ ECU ใหม่")); } else toast(T("ยังไม่ได้เชื่อมต่อเกจ")); }
      else if (a === "testal") { const o = { s: 3, rpm: 9500, tps: 70, eot: 118, bat: 13, lt: 1, st: 1, md: 1, ta: 1, sa: 1, bn: 0, af: 13, o2: .5, spk: 20, inj: 3, duty: 10, tv: 3 }; alertCheck(o, nowMs()); setTimeout(() => { $("#alertbar").innerHTML = ""; $("#alertbar").style.display = "none"; AL.act = {}; }, 2500); }
    }
    $("#setOpts")._h = null; renderSetSub(); S.dirty = true;
  });
  box.addEventListener("change", e => { const r = e.target.dataset.rng; if (r) gset(r, +e.target.value); });
  window.onStatus = () => { if (S.page === "settings" && setSub === "flash" && !FP.t) fpPoll(); if (S.page === "settings" && setSub && !(document.activeElement && document.activeElement.tagName === "INPUT")) renderSetSub(); S.dirty = true; };
}

/* ============================================================
   การนำทาง + วาดหน้าจอ
   ============================================================ */
const TITLES = { home: "", rpages: T("หน้า R0 – R12 (เหมือนบนเกจ)"), afmap: T("ตารางเก็บค่า AF รายละเอียด"), dtc: T("DTC และสถานะเซ็นเซอร์"), sensors: T("Sensors และข้อมูลเครื่อง"), gps: "GPS", lap: "จับเวลาแดร็ก 5 รอบ", drive: T("ไล่รถตามมอก & วิเคราะห์อาการ"), settings: T("ตั้งค่าต่างๆ") };
function updateTitle() { $("#ttl").textContent = S.page === "settings" && setSub ? SETT[setSub] : TITLES[S.page]; }
function go(p) {
  if (p !== S.page) setFs(false, true);
  if (p === S.page && p === "settings" && setSub) { openSet(null); return; }
  S.page = p; document.body.dataset.page = p;
  $$(".view").forEach(v => v.classList.toggle("on", v.id === "v-" + p));
  $$("#nav .nb").forEach(b => b.classList.toggle("on", b.dataset.go === p));
  if (p === "settings") openSet(null);
  updateTitle();
  if (p === "afmap") { buildAfTableIfNeeded(); setAfTab(AFS.tab); send("Q m"); }
  if (p === "dtc") send("Q d");
  if (p === "rpages") setRTab(RP.tab);
  if (p === "gps") gpsSeenNew();
  S.dirty = true; setTimeout(() => { S.dirty = true; }, 60);
}
function render() {
  const now = new Date(); put("clock", pad2(now.getHours()) + ":" + pad2(now.getMinutes()));
  const lapDg = lapTick();                       // บันทึกผลแม้อยู่หน้าอื่น
  switch (S.page) {
    case "home": renderHome(); break;
    case "rpages": renderRpages(); break;
    case "lap": renderLap(lapDg); break;
    case "afmap": renderAf(); break;
    case "dtc": renderDtc(); break;
    case "sensors": renderSensors(); break;
    case "gps": renderGps(); break;
    case "drive": renderDrive(); break;
  }
  if (S.page !== "dtc") renderDtcList();
  if (S.page !== "home") renderHomeStatusOnly();
}
function renderHomeStatusOnly() { /* ป้ายตัวเลข DTC ถูกอัปเดตใน renderDtcList */ }
let lastR = 0;
function loop(t) { requestAnimationFrame(loop); if (t - lastR < 45) return; if (!S.dirty && t - lastR < 400) return; lastR = t; S.dirty = false; try { render(); } catch (e) { console.error(e); } }

/* ---------- แตะ 2 ครั้ง = เต็มจอ (Home / เกจ R / AF Map / GPS / ไล่รถ) : ซ่อนแถบบนกับเมนูล่าง ; แตะ 2 ครั้งอีกที = กลับ ---------- */
const FS_PAGES = ["home", "rpages", "afmap", "gps", "drive"];
function setFs(on, quiet) {
  on = !!on; if (document.body.classList.contains("fs") === on) return;
  document.body.classList.toggle("fs", on);
  try {
    const d = document.documentElement;
    if (on && (d.requestFullscreen || d.webkitRequestFullscreen)) { const r = (d.requestFullscreen || d.webkitRequestFullscreen).call(d); if (r && r.catch) r.catch(() => {}); }
    else if (!on && (document.fullscreenElement || document.webkitFullscreenElement)) { const r = (document.exitFullscreen || document.webkitExitFullscreen).call(document); if (r && r.catch) r.catch(() => {}); }
  } catch (e) {}
  if (!quiet) toast(on ? T("เต็มจอ — แตะ 2 ครั้งเพื่อกลับ") : T("ออกจากเต็มจอ"), 1600);
  layout(); S.dirty = true; setTimeout(() => { S.dirty = true; }, 80);
}
function initFullscreen() {
  let last = null;
  $("#views").addEventListener("pointerdown", e => {
    if (!FS_PAGES.includes(S.page) || e.target.closest("button,input,select,label,.sw,.seg,.chip,.opts")) { last = null; return; }
    const t = performance.now();
    if (last && t - last.t < 380 && Math.hypot(e.clientX - last.x, e.clientY - last.y) < 50) { last = null; setFs(!document.body.classList.contains("fs")); }
    else last = { t, x: e.clientX, y: e.clientY };
  });
  document.addEventListener("fullscreenchange", () => { if (!document.fullscreenElement && document.body.classList.contains("fs")) setFs(false, true); });
}

/* ---------- เริ่มระบบ ---------- */
injectIcons(document);
layout();
buildDial(); initAf(); initDtc(); initDrive(); initRpages(); initLap(); initSettings(); initGps(); initFullscreen();
$$("[data-go]").forEach(b => b.onclick = () => go(b.dataset.go));
$("#btnBack").onclick = () => { if (S.page === "settings" && setSub) openSet(null); else go("home"); };
window.onRelayout = () => { S.dirty = true; setTimeout(() => { S.dirty = true; }, 80); };
go(QS.get("page") || "home");
if (QS.get("sub")) setTimeout(() => { go("settings"); openSet(QS.get("sub")); }, 0);   // รอให้ไฟล์ js ที่โหลดทีหลังประกาศตัวแปรครบก่อน
if (QS.get("tab") && S.page === "afmap") setAfTab(QS.get("tab"));
if (QS.get("dv")) setDvTab(QS.get("dv"));
if (QS.get("dt")) setDtTab(QS.get("dt"));
i18nBoot(); connect(); wakeKick(); gpsKick();
requestAnimationFrame(loop);
window.NAT = { S, cfg, go, onMsg };
