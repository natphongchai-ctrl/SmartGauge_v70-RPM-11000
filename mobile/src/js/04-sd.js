/* ============================================================
   การ์ด SD ของเกจ : เก็บไฟล์ .bin ของแฟลช ECU (อัปโหลดจากมือถือ) แล้วเลือกคัดลอกเข้าเกจเพื่อแฟลช
   คุยกับเกจที่ http://<ip>/sd/*  (list / upload / load / delete / rename)  — ไฟล์แฟลชเดิมของหน้านี้ (fp*) ใช้ต่อได้ตามปกติ
   ============================================================ */
const SD = { busy: false, files: [], loaded: "", dir: "", dirs: [] };        // dir = โฟลเดอร์ที่เปิดอยู่ ("" = หน้าแรกของการ์ด)
const sdPath = n => SD.dir ? SD.dir + "/" + n : n;
const sdSize = b => b < 1024 ? b + " B" : Math.round(b / 1024).toLocaleString("en-US") + " KB";
const sdMsg = (t, bad) => { const m = $("#sdMsg"); if (!m) return; m.textContent = t || ""; m.style.color = bad ? "#ff6b7a" : ""; };
const sdBusy = on => { SD.busy = on; ["#sdRefresh", "#sdNewDir", "#sdDirBtn", "#sdFileIn"].forEach(s => { const e = $(s); if (e) e.disabled = on; }); $$("#sdList button").forEach(b => b.disabled = on); };
async function sdPost(path, body) {
  const ac = new AbortController(), t = setTimeout(() => ac.abort(), 15000);          // เกจอาจใช้เวลาอ่านการ์ดครึ่งวินาที
  try {
    const r = await fetch(fpBase() + path, { method: "POST", signal: ac.signal, headers: { "Content-Type": "application/x-www-form-urlencoded" }, body });
    return await r.json();
  } finally { clearTimeout(t); }
}
const sdEnc = o => Object.keys(o).map(k => encodeURIComponent(k) + "=" + encodeURIComponent(o[k])).join("&");
function sdRender(d) {
  const chip = $("#sdChip"), list = $("#sdList"); list.textContent = "";
  if (!d || !d.ok) {
    chip.textContent = "NO SD"; chip.className = "fpchip error"; $("#sdFill").style.width = "0";
    $("#sdInfo").textContent = d && d.err ? FW(d.err) : T("เชื่อมต่อเกจไม่ได้");
    return;
  }
  const used = Math.max(0, d.total - d.free);
  chip.textContent = "SD OK"; chip.className = "fpchip done";
  $("#sdFill").style.width = (d.total ? Math.min(100, used * 100 / d.total) : 0) + "%";
  $("#sdInfo").textContent = T("ใช้ ") + (used / 1024).toFixed(1) + " / " + Math.round(d.total / 1024) + " MB · " + d.files.length + T(" ไฟล์ .bin");
  SD.files = d.files;
  const mkRow = (title, sub, cur, buttons) => {
    const row = document.createElement("div"); row.className = "sdrow" + (cur ? " cur" : "");
    const n = document.createElement("div"); n.className = "sdn"; n.textContent = title;
    const s = document.createElement("div"); s.className = "sds"; s.textContent = sub;
    const bt = document.createElement("div"); bt.className = "fpbtns";
    buttons.forEach(a => { const b = document.createElement("button"); b.className = a[1]; b.textContent = a[0]; b.onclick = a[2]; bt.appendChild(b); });
    row.append(n, s, bt); list.appendChild(row);
  };
  if (d.dirs && !SD.dir) SD.dirs = d.dirs;
  if (SD.dir) mkRow("📂 " + sdLabel(SD.dir), T("ไฟล์ที่เพิ่มตอนนี้จะเก็บในโฟลเดอร์นี้"), false, [[T("◀ กลับ"), "btn", () => sdGo("")]]);
  const dirs = (d.dirs || []).slice().sort((a, b) => (a.l || a.n).localeCompare(b.l || b.n));
  dirs.forEach(x => mkRow("📁 " + (x.l || x.n), T("โฟลเดอร์"), false, [[T("เปิด"), "btn", () => sdGo(x.n)], [T("เปลี่ยนชื่อ"), "btn ghost", () => sdRenDir(x.n)], [T("ลบโฟลเดอร์"), "btn red", () => sdRmDir(x.n)]]));
  d.files.forEach(f => {
    const p = sdPath(f.n), cur = p === SD.loaded;
    mkRow(f.l || f.n, (f.l ? f.n + "  ·  " : "") + sdSize(f.s) + (cur ? T("  ·  อยู่ในเกจแล้ว") : ""), cur,
      [["load", T("เลือกแฟลช"), "btn"], ["ren", T("เปลี่ยนชื่อ"), "btn ghost"], ["del", T("ลบ"), "btn red"]].map(a => [a[1], a[2], () => sdAct(a[0], p)]));
  });
  if (!d.files.length && !dirs.length) { const e = document.createElement("div"); e.className = "fpsub"; e.textContent = T("ยังไม่มีไฟล์ .bin ในการ์ด"); list.appendChild(e); }
}
function sdGo(dir) { if (SD.busy) return; SD.dir = dir; sdMsg(""); sdRefresh(); }
const sdLabel = n => { const x = SD.dirs.find(d => d.n === n); return (x && x.l) || n; };
async function sdDirOp(path, args, okText, failText) {
  sdBusy(true);
  try { const r = await sdPost(path, sdEnc(args)); sdMsg(r.ok ? okText : failText + FW(r.err), !r.ok); }
  catch (e) { sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false); sdRefresh();
}
function sdNewDir() {
  if (SD.busy) return;
  const dir = (window.prompt(T("ชื่อโฟลเดอร์ใหม่ (ภาษาไทย/อังกฤษได้)"), "") || "").trim();
  if (dir) { SD.dir = ""; sdDirOp("/sd/mkdir", { dir }, T("สร้างโฟลเดอร์แล้ว"), T("สร้างโฟลเดอร์ไม่สำเร็จ: ")); }
}
function sdRenDir(dir) {
  if (SD.busy) return;
  const cur = sdLabel(dir), label = (window.prompt(T("ชื่อโฟลเดอร์ (ภาษาไทย/อังกฤษได้)"), cur) || "").trim();
  if (label && label !== cur) sdDirOp("/sd/labeldir", { dir, label }, T("เปลี่ยนชื่อเป็น ") + label, T("เปลี่ยนชื่อไม่สำเร็จ: "));
}
async function sdRmDir(dir) {
  if (SD.busy) return;
  let n; sdBusy(true);
  try { n = (await fpJson("/sd/list?" + sdEnc({ dir }))).files.length; } catch (e) { sdBusy(false); return sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false);
  if (!(await confirmBox(T("ลบโฟลเดอร์ ") + sdLabel(dir) + T(" และไฟล์ทั้งหมดข้างใน? กู้คืนไม่ได้ (ไฟล์ .bin: ") + n + ")", T("ลบ")))) return;
  sdDirOp("/sd/rmdir", { dir, all: 1 }, T("ลบแล้ว"), T("ลบไม่สำเร็จ: "));
}
async function sdRefresh() {
  if (SD.busy || fpAct(FP.st)) return;                                                  // แฟลชอยู่ไม่แตะการ์ด (เกจปฏิเสธอยู่แล้ว)
  sdBusy(true); $("#sdInfo").textContent = T("กำลังอ่านการ์ด…");
  try {
    let d = await fpJson("/sd/list" + (SD.dir ? "?" + sdEnc({ dir: SD.dir }) : ""));
    if (SD.dir && d.err === "FOLDER NOT FOUND") { SD.dir = ""; d = await fpJson("/sd/list"); }
    sdRender(d);
  } catch (e) { sdRender(null); }
  sdBusy(false);
}
function sdOpen() { if (!$("#sdCard")) return; sdMsg(""); sdRefresh(); }
async function sdAct(a, name) {
  if (SD.busy) return; sdMsg("");
  try {
    if (a === "load") {
      if (!(await confirmBox(T("คัดลอก ") + name + T(" เข้าเกจ? ไฟล์แฟลชเดิมในเกจจะถูกแทนที่ (ยังไม่แฟลชจนกว่าจะกดเริ่มแฟลช)"), T("คัดลอก")))) return;
      sdBusy(true); sdMsg(T("กำลังคัดลอกเข้าเกจ…"));
      const r = await sdPost("/sd/load", sdEnc({ name }));
      if (r.ok) { SD.loaded = name; sdMsg(T("คัดลอกแล้ว — ใช้ขั้นตอน \"2 · เริ่มแฟลช\" ด้านล่าง (ซ้อมก่อนได้)")); fpLog(T("โหลดจาก SD: ") + name); await fpCalc(); }
      else sdMsg(T("คัดลอกไม่สำเร็จ: ") + FW(r.err), true);
    } else if (a === "del") {
      if (!(await confirmBox(T("ลบ ") + name + T(" ออกจากการ์ด SD? กู้คืนไม่ได้"), T("ลบ")))) return;
      sdBusy(true);
      const r = await sdPost("/sd/delete", sdEnc({ name }));
      sdMsg(r.ok ? T("ลบแล้ว") : T("ลบไม่สำเร็จ: ") + FW(r.err), !r.ok);
    } else if (a === "ren") {
      const cur = (SD.files.find(x => sdPath(x.n) === name) || {}).l || name.replace(/^.*\//, "").replace(/\.bin$/i, "");
      const to = (window.prompt(T("ชื่อใหม่ (ภาษาไทย/อังกฤษได้ ไม่เกิน 55 ตัวอักษร)"), cur) || "").trim();
      if (!to || to === cur) return;
      sdBusy(true);
      const r = await sdPost("/sd/rename", sdEnc({ from: name, to }));
      if (r.ok) { if (SD.loaded === name) SD.loaded = sdPath(r.name); sdMsg(T("เปลี่ยนชื่อเป็น ") + r.name); } else sdMsg(T("เปลี่ยนชื่อไม่สำเร็จ: ") + FW(r.err), true);
    }
  } catch (e) { sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false); sdRefresh();
}
function sdUploadOne(f, label, dir) {                       // ส่ง 1 ไฟล์ ; คืน { ok, name } หรือ { ok:0, err, lost }
  return new Promise(done => {
    if (f.size > 524288) return done({ ok: 0, err: T("ไฟล์ใหญ่เกิน 512 KB") });
    if (f.size === 0) return done({ ok: 0, err: T("ไฟล์ว่าง") });
    const fd = new FormData(); fd.append("file", f, f.name);
    const x = new XMLHttpRequest(); x.open("POST", fpBase() + "/sd/upload" + (dir ? "?" + sdEnc({ dir }) : ""));
    x.timeout = 30000;
    $("#sdUpFill").style.width = "0";
    x.upload.onprogress = e => { if (e.lengthComputable) $("#sdUpFill").style.width = (e.loaded * 100 / e.total) + "%"; };
    x.onload = () => {
      let r = {}; try { r = JSON.parse(x.responseText); } catch (e) {}
      done(r.ok ? r : { ok: 0, err: FW(r.err) || x.status });
    };
    x.onerror = x.ontimeout = () => done({ ok: 0, lost: true, err: T("เชื่อมต่อเกจไม่ได้ / การเชื่อมต่อขาดระหว่างอัปโหลด") });
    sdMsg(T("กำลังอัปโหลดลงการ์ด SD…") + " " + label); x.send(fd);
  });
}
async function sdUpload(files, dir = SD.dir) {                        // ทีละไฟล์ตามลำดับ (เกจรับได้ครั้งละไฟล์)
  if (!files.length || SD.busy) return;
  sdBusy(true); $("#sdFileIn").disabled = true; $("#sdUpBar").classList.remove("hide");
  let good = 0; const bad = [];
  for (let i = 0; i < files.length; i++) {
    const f = files[i], r = await sdUploadOne(f, (i + 1) + "/" + files.length + " · " + f.name, dir);
    if (r.ok) { good++; continue; }
    bad.push(f.name + " (" + r.err + ")");
    if (r.lost) { files.slice(i + 1).forEach(x => bad.push(x.name)); break; }   // การเชื่อมต่อขาด : ไม่ส่งต่อ
  }
  $("#sdUpBar").classList.add("hide"); $("#sdFileIn").disabled = false; sdBusy(false);
  sdMsg(T("เก็บลงการ์ดสำเร็จ ") + good + "/" + files.length + (bad.length ? " · " + T("ไม่สำเร็จ: ") + bad.join(", ") : ""), bad.length > 0);
  sdRefresh();
}
async function sdUploadFolder(name, bins) {          // สร้าง (หรือใช้ต่อ) โฟลเดอร์ชื่อเดียวกัน แล้วอัปโหลดเข้าไป
  if (SD.busy) return;
  sdBusy(true); let r;
  try { r = await sdPost("/sd/mkdir", sdEnc({ dir: name, reuse: 1 })); } catch (e) { sdBusy(false); return sdMsg(T("เชื่อมต่อเกจไม่ได้"), true); }
  sdBusy(false);
  if (!r.ok) return sdMsg(T("สร้างโฟลเดอร์ไม่สำเร็จ: ") + FW(r.err), true);
  SD.dir = r.name; SD.dirs = SD.dirs.filter(d => d.n !== r.name).concat({ n: r.name, l: name }); sdUpload(bins, r.name);
}
function initSdPane() {
  if (!$("#sdCard")) return;
  $("#sdFileIn").onchange = e => { sdUpload(Array.from(e.target.files)); e.target.value = ""; };
  $("#sdRefresh").onclick = sdRefresh;
  $("#sdNewDir").onclick = sdNewDir;
  const di = $("#sdDirIn");
  if (!("webkitdirectory" in di) || matchMedia("(pointer:coarse)").matches) $("#sdDirBtn").classList.add("hide");   // มือถือส่วนใหญ่เลือกทั้งโฟลเดอร์ไม่ได้
  $("#sdDirBtn").onclick = () => di.click();
  di.onchange = e => {                                  // ทั้งโฟลเดอร์ : สร้างโฟลเดอร์ชื่อเดียวกันบนการ์ด (ไฟล์ในโฟลเดอร์ย่อยรวมมาด้วย)
    const all = Array.from(e.target.files), bins = all.filter(f => /\.bin$/i.test(f.name));
    e.target.value = "";
    if (!bins.length) return sdMsg(T("โฟลเดอร์นี้ไม่มีไฟล์ .bin"), true);
    sdUploadFolder(bins[0].webkitRelativePath.split("/")[0], bins);
  };
}
