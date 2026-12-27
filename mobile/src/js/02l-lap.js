/* ---------- หน้าแดร็ก : เก็บผลจับเวลาอัตโนมัติของเกจ 5 รอบ แล้วเทียบรอบที่ดีที่สุด ----------
   กดเริ่ม (ARM) ที่จอเกจ ; เกจจับเวลา (L.dg = [สถานะ,มี GPS,เวลา,ระยะ,0-60,0-100,201m,402m,...]) ; แอปบันทึกผลเอง */
const LAP_N = 5, LAP_NAME = ["0-60", "0-100", "201 m", "402 m"];
const LAP = { runs: [], m: 2, prev: null, html: "", gauge: false };   // gauge = รายการมาจากที่เกจบันทึกไว้
function lapSave() { LS.set("nat.lap", JSON.stringify({ runs: LAP.runs, m: LAP.m, gauge: LAP.gauge })); }
function lapSync() {                             // เกจรุ่นใหม่ส่ง st.dl : ใช้รายการของเกจเป็นหลัก
  const dl = S.link === "on" && S.st && Array.isArray(S.st.dl) ? S.st.dl : null;
  if (!dl) return false;
  if (!LAP.gauge || JSON.stringify(dl) !== JSON.stringify(LAP.runs)) { LAP.runs = dl.slice(0, LAP_N); LAP.gauge = true; lapSave(); S.dirty = true; }
  return true;
}
function lapClear() {
  if (LAP.gauge) {
    if (S.link !== "on") return toast("ต้องต่อกับเกจก่อน จึงจะล้างรอบที่บันทึกในเกจได้");
    send("D c"); if (S.st) S.st.dl = [];
  }
  LAP.runs = []; lapSave(); S.dirty = true;
}
function lapTick() {
  const fromGauge = lapSync();
  const L = S.link === "on" && S.live && nowMs() - S.liveT < 2500 ? S.live : null, dg = L && L.dg;
  if (!dg) return null;                          // หลุดชั่วคราว : จำสถานะเดิมไว้
  const st = dg[0], prev = LAP.prev;
  LAP.prev = st;
  if (fromGauge) return dg;                      // เกจบันทึกเอง แอปไม่บันทึกซ้ำ
  LAP.gauge = false;
  // บันทึกเฉพาะรอบที่เห็นว่าเพิ่งจบ (ARM/วิ่ง -> จบ) : ผลเก่าที่ค้างบนเกจตอนเปิดแอปไม่นับ
  if (st === 3 && (prev === 1 || prev === 2)) {
    const res = dg.slice(4, 8);
    if (LAP.runs.length >= LAP_N) toast("ครบ " + LAP_N + " รอบแล้ว รอบนี้ไม่ได้บันทึก กดเริ่มชุดใหม่ก่อน");
    else if (res[LAP.m] >= 0) {
      LAP.runs.push(res); lapSave();
      toast("บันทึกรอบ " + LAP.runs.length + " : " + res[LAP.m].toFixed(2) + " วิ");
    } else toast("ไม่ถึง " + LAP_NAME[LAP.m] + " ไม่นับรอบนี้");
  }
  return dg;
}
function renderLap(dg) {
  const m = LAP.m, v = LAP.runs.map(r => r[m]).filter(x => x >= 0), best = v.length ? Math.min(...v) : null;
  const f = x => x >= 0 ? x.toFixed(2) : "--.--";
  const stat = !dg ? "ยังไม่ได้เชื่อมต่อเกจ" : dg[1] !== 1 ? "รอสัญญาณความเร็ว (GPS)" : dg[0] === 2 ? "กำลังจับเวลา…"
    : LAP.runs.length >= LAP_N && !LAP.gauge ? "ครบ " + LAP_N + " รอบแล้ว" : dg[0] === 1 ? "พร้อม ออกตัวได้" : "จอดนิ่ง แล้วแตะ ARM ที่จอเกจ";
  $("#lapStat").textContent = stat;
  $("#lapClock").textContent = dg && dg[0] >= 2 ? dg[2].toFixed(2) : "0.00";
  $("#lapGo").style.display = LAP.runs.length >= LAP_N ? "" : "none";
  $$("#lapTabs .tabb").forEach(b => b.classList.toggle("on", +b.dataset.m === m));
  let h = "";
  for (let i = 0; i < LAP_N; i++) {
    const r = LAP.runs[i], x = r ? r[m] : -1, top = x >= 0 && x === best;
    h += '<div class="lapRow' + (top ? " best" : "") + '"><div class="n">รอบ ' + (i + 1) + (top ? " ★ ดีที่สุด" : "") +
      '<small>' + (r ? LAP_NAME.map((n, k) => n + ": " + f(r[k])).join(" · ") : "ยังไม่มีผล") + '</small></div><div class="d">' +
      (x >= 0 && !top ? "+" + (x - best).toFixed(2) : "") + '</div><div class="t num">' + f(x) + '</div></div>';
  }
  if (h !== LAP.html) $("#lapList").innerHTML = LAP.html = h;
}
function initLap() {
  try {
    const d = JSON.parse(LS.get("nat.lap") || "null");
    if (d && Array.isArray(d.runs)) { LAP.runs = d.runs.slice(0, LAP_N); LAP.m = d.m >= 0 && d.m < 4 ? d.m : 2; LAP.gauge = !!d.gauge; }
  } catch (e) { }
  $$("#lapTabs .tabb").forEach(b => b.onclick = () => { LAP.m = +b.dataset.m; lapSave(); S.dirty = true; });
  $("#lapGo").onclick = async () => { if (await confirmBox("เริ่มชุดใหม่? ผลทั้ง " + LAP_N + " รอบจะถูกลบ", "เริ่มชุดใหม่")) lapClear(); };
  $("#lapClr").onclick = async () => { if (await confirmBox("ล้างผลทั้ง " + LAP_N + " รอบ?", "ล้างผล")) lapClear(); };
}
