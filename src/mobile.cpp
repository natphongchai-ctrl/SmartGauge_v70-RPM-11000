#include "mobile.h"
#include "ui.h"
#include "ecu.h"
#include "map.h"
#include "config.h"
#include "web_index.h"
#include "flash.h"
#include "flash_web.h"
#include "tuner_web.h"
#include "logo.h"
#include "sdcard.h"
#include "gps.h"
#include "touchcal.h"
#include "screenrot.h"
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <Preferences.h>
#include <stdarg.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

// ---------------- สถานะที่ใช้ร่วมกัน ----------------
static volatile int      g_clients = 0;       // จำนวนมือถือที่ต่ออยู่
static volatile bool     g_enabled = true;    // เปิด Wi-Fi ไว้ไหม (จำใน flash)
static volatile bool     g_idleOff = false;   // true = ปิด Wi-Fi อัตโนมัติเพราะไม่มีใครต่อนาน WIFI_IDLE_OFF_MS (เก็บใน RAM เท่านั้น ไม่จำใน flash -> รีเซ็ต/ปิดเปิดเครื่องแล้วเปิด Wi-Fi ตามเดิม)
static uint32_t          g_idleT = 0;         // เวลาล่าสุดที่ยังมีคนต่ออยู่ (หรือเวลาที่เปิด Wi-Fi)
static volatile float    g_kmh = 0;           // ความเร็ว GPS ล่าสุดจากมือถือ
static volatile uint32_t g_kmhT = 0;          // เวลาที่รับ (0 = ไม่มีสัญญาณ GPS)

enum EvType : uint8_t { EV_SET, EV_CMD, EV_THM, EV_THC, EV_THW, EV_ROT, EV_PAGE, EV_DRAG, EV_DRAGCLR };
struct Ev { uint8_t t; int16_t a, b; };
static QueueHandle_t g_evq = nullptr;         // มือถือ (task เครือข่าย) -> UI (loop)

static WebServer        g_http(80);
static WebSocketsServer g_ws(81);
static Preferences      g_pref;
static bool             g_netUp = false;
static char             g_ssid[33] = MOBILE_SSID;   // ชื่อ/รหัส Wi-Fi ที่ใช้จริง (โหลดจาก flash ตอนเปิดเครื่อง ถ้าไม่เคยตั้ง = ค่าใน config.h)
static char             g_pass[64] = MOBILE_PASS;
static volatile uint32_t g_wifiRev = 0;             // เพิ่มทุกครั้งที่ชื่อ/รหัสเปลี่ยน
static volatile bool     g_resetReq = false;        // หน้าจอเกจสั่งรีเซ็ต Wi-Fi (ทำใน task เครือข่าย)
static volatile uint32_t g_apApplyAt = 0;           // != 0 : รอเวลานี้แล้วค่อยรีสตาร์ท AP ด้วยชื่อ/รหัสใหม่ (ให้ HTTP ตอบกลับมือถือก่อน)
static bool             g_upOk = false;        // กำลังรับไฟล์แฟลชอยู่ และยังไม่มีข้อผิดพลาด
static bool             g_logoOk = false;      // กำลังรับรูปโลโก้อยู่ และยังไม่มีข้อผิดพลาด

static volatile bool g_rotCancel = false;
bool mobileRotCancel() { if (!g_rotCancel) return false; g_rotCancel = false; return true; }

// คีย์ตั้งค่าที่มือถือสั่งได้ (ลำดับต้องตรงกับที่ uiRemoteSet รู้จัก)
static const char* const KEYS[] = {"bri", "lang", "veh", "ecu", "tOn", "tC", "sOn", "sR", "rec", "spd", "mc", "ms", "day"};
constexpr int NKEYS = sizeof(KEYS) / sizeof(KEYS[0]);

static void escJson(char* dst, size_t cap, const char* src) {   // escape " และ \\ ให้ใส่ใน JSON ได้
  size_t n = 0;
  for (; *src && n + 3 < cap; src++) {
    if (*src == '"' || *src == '\\') dst[n++] = '\\';
    if ((uint8_t)*src >= 0x20) dst[n++] = *src;
  }
  dst[n] = 0;
}

// ---------------- API ----------------
void mobileWifiGet(char* ssid, size_t ns, char* pass, size_t np) {
  if (ssid && ns) { strncpy(ssid, g_ssid, ns - 1); ssid[ns - 1] = 0; }
  if (pass && np) { strncpy(pass, g_pass, np - 1); pass[np - 1] = 0; }
}
uint32_t mobileWifiRev() { return g_wifiRev; }
void mobileWifiReset() { g_resetReq = true; }
int  mobileClients() { return g_clients; }
bool mobileEnabled() { return g_enabled && !g_idleOff; }   // ปิดอัตโนมัติ = แสดงว่าปิด ; กดปุ่มเปิดที่หน้า PHONE เพื่อเปิดใหม่
void mobileSetEnabled(bool on) {
  g_enabled = on; g_idleOff = false;
  g_pref.putBool("on", on);
}
uint32_t mobileSpeedStamp() { const uint32_t t = g_kmhT; return (t && (int32_t)(millis() - t) <= 3000) ? t : 0; }
bool mobileSpeed(float& kmh) {
  uint32_t t = g_kmhT;
  if (!t || (int32_t)(millis() - t) > 3000) return false;
  kmh = g_kmh;
  return true;
}

static void postEv(uint8_t t, int a = 0, int b = 0) {
  if (!g_evq) return;
  Ev e = {t, (int16_t)a, (int16_t)b};
  xQueueSend(g_evq, &e, 0);
}

// ---------------- ตัวช่วยประกอบ JSON ----------------
static char g_tx[13312];                       // บัฟเฟอร์ส่งออก (ใช้เฉพาะใน task เครือข่าย)
struct Out {
  char* b; size_t cap, n;
  Out(char* buf, size_t c) : b(buf), cap(c), n(0) { b[0] = 0; }
  void f(const char* fmt, ...) {
    if (n + 1 >= cap) return;
    va_list ap; va_start(ap, fmt);
    int w = vsnprintf(b + n, cap - n, fmt, ap);
    va_end(ap);
    if (w < 0) return;
    n += ((size_t)w < cap - n) ? (size_t)w : (cap - n - 1);
  }
};

static int ecuStateCode() {
  switch (ecuState()) { case ECU_ONLINE: return 2; case ECU_CONNECTING: return 1; default: return 0; }
}

// ค่าสดจาก ECU (ส่งถี่)
static size_t buildLive(char* buf, size_t cap) {
  EcuData d; ecuGet(d);
  UiInfo u; uiGetInfo(u);
  Out o(buf, cap);
  o.f("{\"t\":\"d\",\"s\":%d,\"rpm\":%u,\"tps\":%.1f,\"tv\":%.2f,\"eot\":%.1f,\"bat\":%.1f,\"inj\":%.2f,\"duty\":%.1f,"
      "\"spk\":%.1f,\"lt\":%.3f,\"st\":%.3f,\"md\":%u,\"o2\":%.2f,\"af\":%.1f,\"nt\":%d,\"scs\":%d,\"pmp\":%d,"
      "\"bn\":%d,\"ta\":%d,\"sa\":%d",
      ecuStateCode(), (unsigned)d.rpm, d.tpsPct, d.tpsV, d.eotC, d.batt, d.injMs, d.injDuty,
      d.spark, d.ltft, d.stft, (unsigned)d.mode, d.o2V, d.afr, d.neutral ? 1 : 0, d.scsOn ? 1 : 0, d.pump ? 1 : 0,
      u.bounce ? 1 : 0, u.tempAct ? 1 : 0, u.shiftAct ? 1 : 0);
  if (d.hasIat)   o.f(",\"iat\":%.1f", d.iatC);
  if (d.hasMap)   o.f(",\"map\":%.1f", d.mapKpa);
  o.f(",\"d1\":%d", d.hasD1 ? 1 : 0);
  if (ecuProfile() == VEH_GIORNO) o.f(",\"belt\":1");
  if (d.hasSpeed) o.f(",\"spd\":%.0f", d.speed);
  { float gk; if (gpsSpeed(gk)) o.f(",\"gs\":%.0f", gk); }                  // ความเร็วจากโมดูล GPS ที่เกจ (ถ้ามี fix)
  { float pk[6]; uiPeakGet(pk);                                              // ค่าพีคของเกจ : [RPM, ความเร็ว, ECT, MAP, IGN, BAT ต่ำสุด]
    o.f(",\"pk\":[%.0f,%.0f,%.1f,%.0f,%.1f,%.1f]", pk[0], pk[1], pk[2], pk[3], pk[4], pk[5]); }
  o.f(",\"trip\":%.1f", uiTripKm());                                       // TRIP หน้า R2
  { UiDrag g; uiDragGet(g);                                                  // หน้า DRAG : [สถานะ,มี GPS,เวลา,ระยะ,0-60,0-100,201m,402m,ความเร็วท้าย,ดีที่สุด]
    o.f(",\"dg\":[%d,%d,%.2f,%.0f,%.2f,%.2f,%.2f,%.2f,%.0f,%.2f,%.2f,%d]", (int)g.st, g.gps ? 1 : 0, g.el, g.dist, g.res[0], g.res[1], g.res[2], g.res[3], g.trap, g.best, g.res[4], g.saved ? 1 : 0); }
  o.f("}");
  return o.n;
}

// สถานะ/ค่าตั้งของเกจ (ส่งทุก 1 วินาที)
static size_t buildStatus(char* buf, size_t cap) {
  EcuData d; ecuGet(d);
  UiInfo u; uiGetInfo(u);
  char id[16]; ecuIdHex(d, id, sizeof id);
  char mdl[72] = ""; { const char* m; const char* p; bool ap; if (ecuIdLookup(d, &m, &p, &ap)) snprintf(mdl, sizeof mdl, "%s%s / %s", ap ? "~" : "", m, p); }
  char ssidJ[72]; escJson(ssidJ, sizeof ssidJ, g_ssid);
  Out o(buf, cap);
  o.f("{\"rot\":%d,\"calp\":%d,\"t\":\"s\",\"rate\":%.1f,\"err\":%lu,\"id\":\"%s\",\"mdl\":\"%s\",\"fl\":%d,\"veh\":%u,\"lang\":%u,\"bri\":%u,"
      "\"tOn\":%d,\"tC\":%u,\"sOn\":%d,\"sR\":%u,\"rec\":%d,\"cells\":%lu,\"pts\":%lu,\"spd\":%u,"
      "\"ecuOn\":%d,\"day\":%d,\"gok\":%d,\"gfx\":%d,\"gsat\":%d,\"ghz\":%.1f,\"heap\":%lu,\"up\":%lu,\"cl\":%d,\"ssid\":\"%s\"}",
      screenRotFlipped() ? 1 : 0, screenRotPending() ? 1 : 0,
      ecuRateHz(), (unsigned long)ecuErrors(), d.hasId ? id : "--", mdl, d.hasFlash ? (int)d.flashCount : -1,
      (unsigned)ecuProfile(), (unsigned)u.lang, (unsigned)u.bri,
      u.tempOn ? 1 : 0, (unsigned)u.tempC, u.shiftOn ? 1 : 0, (unsigned)u.shiftRpm, u.rec ? 1 : 0,
      (unsigned long)mapCells(), (unsigned long)mapPoints(), (unsigned)u.spdSrc,
      ecuEnabled() ? 1 : 0, u.day ? 1 : 0, gpsSeen() ? 1 : 0, gpsFix() ? 1 : 0, (int)gpsSats(), gpsRateHz(), (unsigned long)ESP.getFreeHeap(), (unsigned long)(millis() / 1000),
      (int)g_clients, ssidJ);
  { float r[5][4]; const int n = uiDragLog(r);                       // รอบแดร็กที่บันทึกในเกจ : "dl":[[0-60,0-100,201m,402m],...]
    o.n--;                                                           // เปิด } ท้ายออกเพื่อต่อฟิลด์
    o.f(",\"dl\":[");
    for (int i = 0; i < n; i++) o.f("%s[%.2f,%.2f,%.2f,%.2f]", i ? "," : "", r[i][0], r[i][1], r[i][2], r[i][3]);
    o.f("]}"); }
  return o.n;
}


// ธีมสี (ตอบ "Q t") : 5 กลุ่มหน้า x {โหมด, ธีมสำเร็จรูป, 12 สี RGB565}
static size_t buildTheme(char* buf, size_t cap) {
  Out o(buf, cap);
  o.f("{\"t\":\"th\",\"g\":[");
  for (int g = 0; g < 5; g++) {
    ThemeInfo t; uiThemeGet(g, t);
    o.f("%s{\"m\":%u,\"p\":%u,\"c\":[", g ? "," : "", (unsigned)t.mode, (unsigned)t.preset);
    for (int i = 0; i < 12; i++) o.f("%s%u", i ? "," : "", (unsigned)t.role[i]);
    o.f("]}");
  }
  o.f("]}");
  return o.n;
}

// รหัสความผิดปกติ (ตอบ "Q d")
static void dtcArr(Out& o, const DtcList& L) {
  o.f("[");
  for (uint8_t i = 0; i < L.count; i++) {
    char code[8]; const char* desc = "";
    dtcFormat(L.code[i], code, &desc);
    o.f("%s{\"v\":%u,\"c\":\"%s\",\"d\":\"%s\"}", i ? "," : "", (unsigned)L.code[i], code, desc);
  }
  o.f("]");
}
static size_t buildDtc(char* buf, size_t cap) {
  DtcInfo di; ecuGetDtc(di);
  Out o(buf, cap);
  o.f("{\"t\":\"dtc\",\"valid\":%d,\"rd\":%d,\"cl\":%d,\"rs\":%d,\"cur\":", di.valid ? 1 : 0,
      (int)ecuDtcStatus(), (int)ecuClearStatus(), (int)ecuResetStatus());
  dtcArr(o, di.cur);
  o.f(",\"his\":");
  dtcArr(o, di.hist);
  o.f("}");
  return o.n;
}

// ตาราง AF/INJ/IGT ส่งให้แอป : เหมือนหน้า AF MAP บนเกจทุกประการ
//  แถว  : 23 แถว RPM 1000..12000 ทุก 500 (1 แถว = รวมช่องละเอียด lo..lo+400 เหมือน mapRowRange ใน ui.cpp)
//  คอลัมน์ : จุด TPS จริงของเกจ (mapTps : 25 หรือ 29 จุดตามตระกูล ECU) ไม่รวมช่อง
constexpr int MAP_NR = (MAP_RPM_MAX / 500) - (MAP_RPM_MIN / 500) + 1, MAP_NC_MAX = MAP_COLS;
static inline int dispRpm(int i) { return 500 * (MAP_RPM_MIN / 500 + i); }
static size_t buildMap(char* buf, size_t cap) {
  int rr0[MAP_NR], rr1[MAP_NR];                                       // ช่วงแถวละเอียดของแต่ละแถวแสดงผล (เหมือน mapRowRange ใน ui.cpp)
  for (int i = 0; i < MAP_NR; i++) {
    const int lo = dispRpm(i);
    int r0 = lo <= MAP_RPM_MIN ? 0 : (lo - MAP_RPM_MIN) / MAP_RPM_STEP;
    int r1 = (lo + 500 - MAP_RPM_STEP - MAP_RPM_MIN) / MAP_RPM_STEP;
    if (r1 > MAP_ROWS - 1) r1 = MAP_ROWS - 1;
    if (r0 > r1) r0 = r1;
    rr0[i] = r0; rr1[i] = r1;
  }
  const int MAP_NC = mapCols() < MAP_NC_MAX ? mapCols() : MAP_NC_MAX;
  Out o(buf, cap);
  o.f("{\"t\":\"map\",\"cells\":%lu,\"pts\":%lu,\"rec\":%d,\"rows\":[", (unsigned long)mapCells(), (unsigned long)mapPoints(), mapReady() ? 1 : 0);
  for (int i = 0; i < MAP_NR; i++) o.f("%s%d", i ? "," : "", dispRpm(i));
  o.f("],\"cols\":[");
  for (int j = 0; j < MAP_NC; j++) o.f("%s%.1f", j ? "," : "", mapTps(j));
  const char* names[4] = {"afr", "inj", "igt", "n"};
  for (int k = 0; k < 4; k++) {                                       // คำนวณรวมช่องซ้ำต่อรอบ (ไม่ต้องเก็บอาร์เรย์ใหญ่ใน RAM)
    o.f("],\"%s\":[", names[k]);
    for (int i = 0; i < MAP_NR; i++)
      for (int j = 0; j < MAP_NC; j++) {
        MapAgg a; mapAggregate(rr0[i], rr1[i], j, j, a);
        const char* sp = (i || j) ? "," : "";
        if (k == 3) o.f("%s%d", sp, a.cnt ? 1 : 0);                   // แอปใช้แค่ว่า "มีข้อมูลหรือไม่"
        else if (!a.cnt) o.f("%s0", sp);
        else o.f("%s%.*f", sp, k == 1 ? 2 : 1, a.v[k]);
      }
  }
  o.f("]}");
  return o.n;
}

// ---------------- WebSocket : รับคำสั่งจากมือถือ (ข้อความธรรมดา) ----------------
static void sendTo(uint8_t num, size_t n) { if (n) g_ws.sendTXT(num, (const char*)g_tx, n); }

static void onText(uint8_t num, const char* s) {
  while (*s == ' ') s++;
  switch (s[0]) {
    case 'S': { float v = atof(s + 1); if (!(v >= 0 && v <= 400)) { g_kmhT = 0; } else { g_kmh = v; g_kmhT = millis() | 1; } } break;
    case 'Q': {
      const char* q = s + 1; while (*q == ' ') q++;
      if (*q == 'd')      sendTo(num, buildDtc(g_tx, sizeof g_tx));
      else if (*q == 'm') sendTo(num, buildMap(g_tx, sizeof g_tx));
      else if (*q == 's') sendTo(num, buildStatus(g_tx, sizeof g_tx));
      else if (*q == 't') sendTo(num, buildTheme(g_tx, sizeof g_tx));
    } break;
    case 'C': {
      const char* q = s + 1; while (*q == ' ') q++;
      if (*q == 'r' || *q == 'c' || *q == 'e' || *q == 'n' || *q == 't' || *q == 'x' || *q == 'k' || *q == 'p' || *q == 'q') postEv(EV_CMD, *q, 0);
    } break;
    case 'T': {                                           // "T <กลุ่ม> <โหมด> <ธีม>"  โหมด 0 ดั้งเดิม 1 สำเร็จรูป 2 กำหนดเอง
      int g = -1, m = 0, p = 0;
      if (sscanf(s + 1, " %d %d %d", &g, &m, &p) >= 2 && g >= 0 && g < 5) postEv(EV_THM, g, m * 16 + (p & 15));
    } break;
    case 'K': {                                           // "K <กลุ่ม> <บทบาท 0-11> <สี RGB565>"
      int g = -1, r = -1, c = 0;
      if (sscanf(s + 1, " %d %d %d", &g, &r, &c) == 3 && g >= 0 && g < 5 && r >= 0 && r < 12) postEv(EV_THC, g * 16 + r, (int16_t)(uint16_t)c);
    } break;
    case 'O': {                                           // "O 0|1" เปลี่ยนทิศจอ ; "O x" ยกเลิก
      const char* q = s + 1; while (*q == ' ') q++;
      if (*q == 'x') g_rotCancel = true;                   // ตั้งธงตรง ๆ เพราะระหว่างเช็คทัชคิวไม่ถูกอ่าน
      else if (*q == '0' || *q == '1') postEv(EV_ROT, *q - '0', 0);
    } break;
    case 'W': postEv(EV_THW, 0, 0); break;                 // บันทึกธีมลง flash
    case 'D': { const char* q = s + 1; while (*q == ' ') q++; postEv(*q == 'c' ? EV_DRAGCLR : EV_DRAG, 0, 0); } break;   // "D c" = ล้างรอบที่บันทึก                // หน้า DRAG : ARM / ยกเลิก / ล้างผล (เหมือนแตะหน้าจอเกจ)
    case 'G': { int pg = atoi(s + 1); if (pg >= 0 && pg < 32) postEv(EV_PAGE, pg, 0); } break;   // เด้งไปหน้านั้นบนเกจ
    case 'P': {
      char k[8]; int v = 0;
      if (sscanf(s + 1, " %7s %d", k, &v) >= 1)
        for (int i = 0; i < NKEYS; i++) if (!strcmp(k, KEYS[i])) { postEv(EV_SET, i, v); break; }
    } break;
    default: break;
  }
}
static void onWsEvent(uint8_t num, WStype_t type, uint8_t* p, size_t len) {
  switch (type) {
    case WStype_CONNECTED:
      g_ws.sendTXT(num, "{\"t\":\"hello\",\"v\":2}");
      g_clients = g_clients + 1;
      sendTo(num, buildStatus(g_tx, sizeof g_tx));
      sendTo(num, buildTheme(g_tx, sizeof g_tx));
      break;
    case WStype_DISCONNECTED:
      if (g_clients > 0) g_clients = g_clients - 1;
      if (g_clients == 0) g_kmhT = 0;
      break;
    case WStype_TEXT: {
      char buf[48]; size_t n = len < sizeof buf - 1 ? len : sizeof buf - 1;
      memcpy(buf, p, n); buf[n] = 0;
      onText(num, buf);
    } break;
    default: break;
  }
}


// ---------------- Flash ECU ผ่าน Wi-Fi (หน้า /flash) ----------------
static void cors() { g_http.sendHeader("Access-Control-Allow-Origin", "*"); g_http.sendHeader("Cache-Control", "no-store"); }
static const char* const FL_PHASE[] = {"idle", "prep", "erase", "write", "finish", "done", "error", "abort"};
static void jsonEsc(Out& o, const char* s) { for (; *s; s++) { if (*s == '"' || *s == '\\') o.f("\\%c", *s); else if ((uint8_t)*s >= 0x20) o.f("%c", *s); } }
static size_t buildFlash(char* buf, size_t cap) {
  FlashStatus s; flashGet(s);
  EcuData d; ecuGet(d);
  char id[12] = "--"; if (s.hasEcuId) snprintf(id, sizeof id, "%02X%02X%02X%02X%02X", s.ecuId[0], s.ecuId[1], s.ecuId[2], s.ecuId[3], s.ecuId[4]);
  else ecuIdHex(d, id, sizeof id);
  const int pct = s.phase >= FP_FINISH && s.phase != FP_ERROR && s.phase != FP_ABORT ? 100 : (s.blocksTotal ? (int)(s.blocksDone * 100UL / s.blocksTotal) : 0);
  UiInfo ui; uiGetInfo(ui);
  Out o(buf, cap);
  o.f("{\"lang\":%u,\"phase\":\"%s\",\"dry\":%d,\"loaded\":%d,\"size\":%lu,\"off\":%lu,\"base\":%lu,\"first\":%lu,\"last\":%lu,"
      "\"sum\":%u,\"crc\":\"%08lX\",\"blocks\":%u,\"done\":%u,\"retry\":%u,\"cur\":%lu,\"curck\":%u,\"pct\":%d,\"ms\":%lu,"
      "\"ecuSt\":%u,\"fid\":\"%s\",\"ecuId\":\"%s\",\"bat\":%.1f,\"rpm\":%u,\"online\":%d,\"arm\":%u,\"armSec\":%u,\"msg\":\"",
      (unsigned)ui.lang, FL_PHASE[s.phase < 8 ? s.phase : 0], s.dry ? 1 : 0, s.loaded ? 1 : 0, (unsigned long)s.fileSize, (unsigned long)s.startOff, (unsigned long)s.baseAddr,
      (unsigned long)s.firstAddr, (unsigned long)s.lastAddr, (unsigned)s.sum16, (unsigned long)s.crc32, (unsigned)s.blocksTotal, (unsigned)s.blocksDone,
      (unsigned)s.retries, (unsigned long)s.curAddr, (unsigned)s.curCk, pct, (unsigned long)s.elapsedMs, (unsigned)s.ecuStatus, s.fileId, id,
      d.batt, (unsigned)d.rpm, ecuState() == ECU_ONLINE ? 1 : 0, (unsigned)flashArmState(), (unsigned)(flashArmAgeMs() / 1000));
  jsonEsc(o, (flashArmState() && !flashActive() && !s.msg[0]) ? flashArmMsg() : s.msg);
  o.f("\"}");
  return o.n;
}
static int argInt(const char* k, int def) {                      // รับเลขฐาน 10 หรือ 0x..
  if (!g_http.hasArg(k)) return def;
  String v = g_http.arg(k); v.trim();
  if (!v.length()) return def;
  return (int)strtol(v.c_str(), nullptr, 0);
}
static void flashRoutes() {
  g_http.on("/flash", HTTP_GET, []() { g_http.sendHeader("Cache-Control", "no-cache"); g_http.send_P(200, "text/html", FLASH_HTML); });
  g_http.on("/tuner", HTTP_GET, []() { g_http.sendHeader("Cache-Control", "no-cache"); g_http.send_P(200, "text/html", TUNER_HTML); });   // หน้าจูนแมพ (เปิดจากเมนูตั้งค่า)
  g_http.on("/flash/status", HTTP_GET, []() { static char b[900]; buildFlash(b, sizeof b); cors(); g_http.send(200, "application/json", b); });
  g_http.on("/flash/info", HTTP_GET, []() {                      // วิเคราะห์ไฟล์ด้วย off/base ที่ระบุ (ว่าง = อัตโนมัติ) โดยไม่เริ่มแฟลช
    cors();
    if (flashActive()) { g_http.send(409, "application/json", "{\"err\":\"BUSY\"}"); return; }
    FlashStatus t; bool ok = flashAnalyze(argInt("off", -1), argInt("base", -1), t);
    char b[420];
    snprintf(b, sizeof b, "{\"ok\":%d,\"loaded\":%d,\"size\":%lu,\"off\":%lu,\"base\":%lu,\"first\":%lu,\"last\":%lu,\"sum\":%u,\"crc\":\"%08lX\",\"blocks\":%u,\"fid\":\"%s\"}",
             ok ? 1 : 0, t.loaded ? 1 : 0, (unsigned long)t.fileSize, (unsigned long)t.startOff, (unsigned long)t.baseAddr, (unsigned long)t.firstAddr,
             (unsigned long)t.lastAddr, (unsigned)t.sum16, (unsigned long)t.crc32, (unsigned)t.blocksTotal, t.fileId);
    g_http.send(200, "application/json", b);
  });
  g_http.on("/flash/upload", HTTP_OPTIONS, []() { cors(); g_http.sendHeader("Access-Control-Allow-Methods", "POST,GET,OPTIONS"); g_http.send(204); });
  g_http.on("/flash/upload", HTTP_POST, []() {
    cors();
    if (flashActive()) { g_http.send(409, "application/json", "{\"ok\":0,\"err\":\"BUSY\"}"); return; }
    g_http.send(200, "application/json", g_upOk ? "{\"ok\":1}" : "{\"ok\":0,\"err\":\"UPLOAD FAILED (TOO BIG / FS FULL?)\"}");
  }, []() {
    HTTPUpload& u = g_http.upload();
    if (u.status == UPLOAD_FILE_START)      { g_upOk = !flashActive() && flashFileBegin(); }
    else if (u.status == UPLOAD_FILE_WRITE) { if (g_upOk) g_upOk = flashFileWrite(u.buf, u.currentSize); }
    else if (u.status == UPLOAD_FILE_END)   { g_upOk = flashFileEnd(g_upOk && u.totalSize > 0); }
    else if (u.status == UPLOAD_FILE_ABORTED) { flashFileEnd(false); g_upOk = false; }
  });
  g_http.on("/flash/start", HTTP_POST, []() {
    cors();
    const char* err = "";
    if (!g_http.hasArg("confirm") || g_http.arg("confirm") != "FLASH") { g_http.send(400, "application/json", "{\"ok\":0,\"err\":\"NOT CONFIRMED\"}"); return; }
    bool ok = flashStart(argInt("off", -1), argInt("base", -1), argInt("dry", 0) != 0, &err);
    char b[96]; snprintf(b, sizeof b, "{\"ok\":%d,\"err\":\"%s\"}", ok ? 1 : 0, ok ? "" : err);
    g_http.send(ok ? 200 : 409, "application/json", b);
  });
  g_http.on("/flash/arm", HTTP_POST, []() {
    cors(); const char* err = nullptr;
    if (flashArm(&err)) g_http.send(200, "application/json", "{\"ok\":1}");
    else { char b[96]; snprintf(b, sizeof b, "{\"ok\":0,\"err\":\"%s\"}", err ? err : "ERR"); g_http.send(409, "application/json", b); }
  });
  g_http.on("/flash/disarm", HTTP_POST, []() { cors(); flashDisarm(); g_http.send(200, "application/json", "{\"ok\":1}"); });
  g_http.on("/flash/abort", HTTP_POST, []() { cors(); flashAbort(); g_http.send(200, "application/json", "{\"ok\":1}"); });
  g_http.on("/flash/ack", HTTP_POST, []() { cors(); flashAck(); g_http.send(200, "application/json", "{\"ok\":1}"); });
  g_http.on("/flash/delete", HTTP_POST, []() { cors(); flashFileDelete(); g_http.send(200, "application/json", "{\"ok\":1}"); });
}

// ---------------- การ์ด SD : เก็บไฟล์ .bin ของแฟลช ECU (/sd/*) ----------------
//  GET  /sd/list                         -> {"ok":1,"total":KB,"free":KB,"files":[{"n":"ชื่อ.bin","s":ไบต์}]} หรือ {"ok":0,"err":"NO SD CARD"}
//  POST /sd/upload  (multipart)          -> เก็บไฟล์ลง SD ; ตอบ {"ok":1,"name":"ชื่อที่เก็บจริง"} (ชื่อซ้ำ = ต่อ -2 ไม่ทับของเดิม)
//  POST /sd/load    name=<ไฟล์>          -> คัดลอกไฟล์จาก SD เข้าเกจ (/flash.bin) ให้ใช้ปุ่มแฟลชเดิมต่อ
//  POST /sd/delete  name=<ไฟล์>
//  POST /sd/rename  from=<ไฟล์>&to=<ชื่อใหม่>
//  ทุกคำสั่งปฏิเสธระหว่างแฟลช ECU (409) ; ระหว่างเข้าถึง SD ทัชของเกจหยุดอ่านชั่วคราว (ใช้บัสร่วมกัน)
static bool        g_sdUpOk = false;
static char        g_sdUpName[96] = "";
static const char* g_sdUpErr = "";
static void sdReply(int code, const char* err) {
  char b[110]; snprintf(b, sizeof b, "{\"ok\":0,\"err\":\"%s\"}", err ? err : "ERR");
  cors(); g_http.send(code, "application/json", b);
}
static void sdOkReply() { cors(); g_http.send(200, "application/json", "{\"ok\":1}"); }
static void sdRoutes() {
  g_http.on("/sd/list", HTTP_GET, []() {
    if (flashActive()) { sdReply(409, "BUSY (FLASHING ECU)"); return; }
    SdEntry* ents = (SdEntry*)calloc(SD_MAX_FILES, sizeof(SdEntry));   // ไม่วางบน stack (~4 KB จาก 8 KB)
    if (!ents) { sdReply(200, "SD ERROR"); return; }
    uint32_t tot = 0, fr = 0; const char* err = nullptr;
    String dirs; const String dir = g_http.arg("dir");
    const int n = sdList(ents, SD_MAX_FILES, &tot, &fr, &err, dir.c_str(),
      [](const char* n, const char* l, void* ctx) { String& d = *(String*)ctx; if (d.length() > 2000) return; if (d.length()) d += ','; d += "{\"n\":\""; d += n; d += "\",\"l\":\""; d += l; d += "\"}"; }, &dirs);
    if (n < 0) { free(ents); sdReply(200, err); return; }
    Out o(g_tx, sizeof g_tx);
    o.f("{\"ok\":1,\"total\":%lu,\"free\":%lu,\"files\":[", (unsigned long)tot, (unsigned long)fr);
    for (int i = 0; i < n; i++) { o.f("%s{\"n\":\"", i ? "," : ""); jsonEsc(o, ents[i].name); o.f("\",\"l\":\""); jsonEsc(o, ents[i].label); o.f("\",\"s\":%lu}", (unsigned long)ents[i].size); }
    o.f("],\"dirs\":[%s]}", dirs.c_str());
    free(ents);
    cors(); g_http.send(200, "application/json", g_tx);
  });
  g_http.on("/sd/upload", HTTP_OPTIONS, []() { cors(); g_http.sendHeader("Access-Control-Allow-Methods", "POST,GET,OPTIONS"); g_http.send(204); });
  g_http.on("/sd/upload", HTTP_POST, []() {
    cors();
    if (g_sdUpOk) { char b[128]; snprintf(b, sizeof b, "{\"ok\":1,\"name\":\"%s\"}", g_sdUpName); g_http.send(200, "application/json", b); }
    else sdReply(200, g_sdUpErr && g_sdUpErr[0] ? g_sdUpErr : "UPLOAD FAILED");
  }, []() {
    HTTPUpload& u = g_http.upload();
    if (u.status == UPLOAD_FILE_START) { g_sdUpErr = ""; g_sdUpName[0] = 0; g_sdUpOk = sdUploadBegin(u.filename.c_str(), g_sdUpName, sizeof g_sdUpName, &g_sdUpErr, g_http.arg("dir").c_str()); }
    else if (u.status == UPLOAD_FILE_WRITE) {
      if (g_sdUpOk && !sdUploadWrite(u.buf, u.currentSize)) { g_sdUpOk = false; g_sdUpErr = "WRITE FAILED (TOO BIG OR CARD FULL)"; }
    }
    else if (u.status == UPLOAD_FILE_END) {
      if (sdUploadActive()) { const bool ok = sdUploadEnd(g_sdUpOk && u.totalSize > 0); if (g_sdUpOk && !ok) g_sdUpErr = "EMPTY FILE"; g_sdUpOk = ok; }
    }
    else if (u.status == UPLOAD_FILE_ABORTED) { sdUploadEnd(false); g_sdUpOk = false; g_sdUpErr = "UPLOAD ABORTED"; }
  });
  // แอปจูน : เก็บ .bin/.xdf ลง /TUNER บนการ์ด (ไม่ปนกับรายการแฟลชจาก SD)
  g_http.on("/sd/tuner/upload", HTTP_OPTIONS, []() { cors(); g_http.sendHeader("Access-Control-Allow-Methods", "POST,OPTIONS"); g_http.send(204); });
  g_http.on("/sd/tuner/upload", HTTP_POST, []() {
    cors();
    if (g_sdUpOk) { char b[128]; snprintf(b, sizeof b, "{\"ok\":1,\"name\":\"%s\"}", g_sdUpName); g_http.send(200, "application/json", b); }
    else sdReply(200, g_sdUpErr && g_sdUpErr[0] ? g_sdUpErr : "UPLOAD FAILED");
    g_sdUpOk = false;
  }, []() {
    HTTPUpload& u = g_http.upload();
    if (u.status == UPLOAD_FILE_START) { g_sdUpErr = ""; g_sdUpName[0] = 0; g_sdUpOk = sdTunerUploadBegin(u.filename.c_str(), g_sdUpName, sizeof g_sdUpName, &g_sdUpErr, g_http.arg("dir").c_str()); }
    else if (u.status == UPLOAD_FILE_WRITE) {
      if (g_sdUpOk && !sdUploadWrite(u.buf, u.currentSize)) { g_sdUpOk = false; g_sdUpErr = "WRITE FAILED (TOO BIG OR CARD FULL)"; }
    }
    else if (u.status == UPLOAD_FILE_END) {
      if (sdUploadActive()) { const bool ok = sdUploadEnd(g_sdUpOk && u.totalSize > 0); if (g_sdUpOk && !ok) g_sdUpErr = "EMPTY FILE"; g_sdUpOk = ok; }
    }
    else if (u.status == UPLOAD_FILE_ABORTED) { sdUploadEnd(false); g_sdUpOk = false; g_sdUpErr = "UPLOAD ABORTED"; }
  });
  g_http.on("/sd/tuner/list", HTTP_GET, []() {
    struct Acc { String files, dirs; } acc; const char* err = nullptr; const String dir = g_http.arg("dir");
    const bool ok = sdTunerList([](const char* n, uint32_t s, void* ctx) {
      String& o = ((Acc*)ctx)->files;
      if (o.length() > 12000) return;                            // กันแรมหมด (~200 ไฟล์)
      if (o.length()) o += ',';
      o += "{\"n\":\""; o += n; o += "\",\"s\":"; o += String(s); o += '}';   // tunerName กัน " และ \ ไว้แล้ว
    }, &acc, &err, dir.c_str(), [](const char* n, const char* l, void* ctx) {
      String& d = ((Acc*)ctx)->dirs; if (d.length() > 2000) return;
      if (d.length()) d += ',';
      d += "{\"n\":\""; d += n; d += "\",\"l\":\""; d += l; d += "\"}";
    });
    if (!ok) { sdReply(200, err); return; }
    String out = "{\"ok\":1,\"files\":["; out += acc.files; out += "],\"dirs\":["; out += acc.dirs; out += "]}";
    cors(); g_http.send(200, "application/json", out);
  });
  g_http.on("/sd/mkdir", HTTP_POST, []() {
    const char* err = nullptr; char fin[48] = "";
    if (sdMakeDir(g_http.arg("dir").c_str(), g_http.arg("tuner") == "1", fin, sizeof fin, &err, g_http.arg("reuse") == "1")) {
      char o[80]; snprintf(o, sizeof o, "{\"ok\":1,\"name\":\"%s\"}", fin); cors(); g_http.send(200, "application/json", o);
    } else sdReply(200, err);
  });
  g_http.on("/sd/labeldir", HTTP_POST, []() {
    const char* err = nullptr;
    if (sdLabelDir(g_http.arg("dir").c_str(), g_http.arg("label").c_str(), g_http.arg("tuner") == "1", &err)) sdOkReply(); else sdReply(200, err);
  });
  g_http.on("/sd/rmdir", HTTP_POST, []() {
    const char* err = nullptr;
    if (sdRemoveDir(g_http.arg("dir").c_str(), g_http.arg("tuner") == "1", &err, g_http.arg("all") == "1")) sdOkReply(); else sdReply(200, err);
  });
  g_http.on("/sd/tuner/file", HTTP_GET, []() {
    const char* err = nullptr; String n = g_http.arg("name"); bool started = false;
    const bool ok = sdTunerRead(n.c_str(), [](const uint8_t* p, size_t len, uint32_t total, void* ctx) {
      bool& st = *(bool*)ctx;
      if (!st) { cors(); g_http.setContentLength(total); g_http.send(200, "application/octet-stream", ""); st = true; }
      g_http.sendContent((const char*)p, len);
      return g_http.client().connected() != 0;
    }, &started, &err);
    if (!ok && !started) sdReply(404, err);
  });
  g_http.on("/sd/tuner/delete", HTTP_POST, []() {
    const char* err = nullptr; String n = g_http.arg("name");
    if (sdTunerDelete(n.c_str(), &err)) sdOkReply(); else sdReply(200, err);
  });
  g_http.on("/sd/load", HTTP_POST, []() {
    if (flashActive()) { sdReply(409, "BUSY (FLASHING ECU)"); return; }
    const char* err = nullptr; String n = g_http.arg("name");
    if (sdLoadToGauge(n.c_str(), &err)) sdOkReply(); else sdReply(200, err);
  });
  g_http.on("/sd/delete", HTTP_POST, []() {
    if (flashActive()) { sdReply(409, "BUSY (FLASHING ECU)"); return; }
    const char* err = nullptr; String n = g_http.arg("name");
    if (sdDelete(n.c_str(), &err)) sdOkReply(); else sdReply(200, err);
  });
  g_http.on("/sd/rename", HTTP_POST, []() {
    if (flashActive()) { sdReply(409, "BUSY (FLASHING ECU)"); return; }
    const char* err = nullptr; String a = g_http.arg("from"), b = g_http.arg("to"); char fin[64] = "";
    if (sdRename(a.c_str(), b.c_str(), fin, sizeof fin, &err)) { char o[110]; snprintf(o, sizeof o, "{\"ok\":1,\"name\":\"%s\"}", fin); cors(); g_http.send(200, "application/json", o); }
    else sdReply(200, err);
  });
}

// ---------------- เปลี่ยนโลโก้หน้าบูตผ่านมือถือ (/logo/*) ----------------
//  มือถือย่อรูปเป็น RGB565 เต็มจอ (SCREEN_W x SCREEN_H x 2 ไบต์) แล้วส่งมาแบบ multipart ; เกจเก็บเป็นไฟล์ดิบใน LittleFS
static void logoRoutes() {
  g_http.on("/logo/status", HTTP_GET, []() {
    char b[160];
    snprintf(b, sizeof b, "{\"custom\":%d,\"w\":%d,\"h\":%d,\"bytes\":%u,\"free\":%u}",
             logoExists() ? 1 : 0, SCREEN_W, SCREEN_H, (unsigned)LOGO_BYTES, (unsigned)logoFreeBytes());
    cors(); g_http.send(200, "application/json", b);
  });
  g_http.on("/logo/raw", HTTP_GET, []() {                        // รูปที่ใช้อยู่ตอนนี้ (ของผู้ใช้ ถ้าไม่มี = รูปที่ฝังในเฟิร์มแวร์) เป็น RGB565 ดิบ
    cors();
    if (logoStream(g_http)) return;
    const uint8_t* d; size_t n;
    if (uiDefaultSplash(&d, &n)) { g_http.send_P(200, "application/octet-stream", (PGM_P)d, n); return; }
    g_http.send(404, "text/plain", "no logo");
  });
  g_http.on("/logo/upload", HTTP_OPTIONS, []() { cors(); g_http.sendHeader("Access-Control-Allow-Methods", "POST,GET,OPTIONS"); g_http.send(204); });
  g_http.on("/logo/upload", HTTP_POST, []() {
    cors();
    if (flashActive()) { g_http.send(409, "application/json", "{\"ok\":0,\"err\":\"BUSY (FLASHING ECU)\"}"); return; }
    g_http.send(200, "application/json", g_logoOk ? "{\"ok\":1}" : "{\"ok\":0,\"err\":\"UPLOAD FAILED (WRONG SIZE / FS FULL?)\"}");
  }, []() {
    HTTPUpload& u = g_http.upload();
    if (u.status == UPLOAD_FILE_START)        { g_logoOk = !flashActive() && logoUploadBegin(); }
    else if (u.status == UPLOAD_FILE_WRITE)   { if (g_logoOk) g_logoOk = logoUploadWrite(u.buf, u.currentSize); }
    else if (u.status == UPLOAD_FILE_END)     { g_logoOk = logoUploadEnd(g_logoOk); }
    else if (u.status == UPLOAD_FILE_ABORTED) { logoUploadEnd(false); g_logoOk = false; }
  });
  g_http.on("/logo/reset", HTTP_POST, []() {
    cors();
    if (flashActive()) { g_http.send(409, "application/json", "{\"ok\":0,\"err\":\"BUSY (FLASHING ECU)\"}"); return; }
    g_http.send(200, "application/json", logoDelete() ? "{\"ok\":1}" : "{\"ok\":0}");
  });
  g_http.on("/logo/show", HTTP_POST, []() {                      // ให้เกจโชว์หน้าบูตทันที (วาดที่ loop() ผ่านคิว)
    cors();
    if (flashActive()) { g_http.send(409, "application/json", "{\"ok\":0,\"err\":\"BUSY (FLASHING ECU)\"}"); return; }
    postEv(EV_CMD, 'l', 0);
    g_http.send(200, "application/json", "{\"ok\":1}");
  });
}

// ---------------- เปลี่ยนชื่อ / รหัสผ่าน Wi-Fi ของเกจผ่านมือถือ (/wifi/*) ----------------
//  POST /wifi/set    ssid=<ชื่อใหม่>&pass=<รหัสใหม่ 8-63 ตัว>&old=<รหัสปัจจุบัน>   -> เก็บลง flash แล้วรีสตาร์ท Wi-Fi ของเกจ (มือถือจะหลุดและต้องต่อชื่อใหม่)
//  POST /wifi/reset  old=<รหัสปัจจุบัน>                                             -> กลับเป็นค่าใน config.h
//  GET  /wifi/info                                                                  -> {"ssid":"..."}  (ไม่ส่งรหัสผ่านออกไป)
static bool wifiSsidOk(const String& v) {                       // 1-32 ไบต์ (UTF-8 ไทยตัวละ 3 ไบต์) และไม่มีอักขระควบคุม
  if (v.length() < 1 || v.length() > 32) return false;
  for (size_t i = 0; i < v.length(); i++) if ((uint8_t)v[i] < 0x20 || (uint8_t)v[i] == 0x7F) return false;
  return true;
}
static bool wifiPassOk(const String& v) {                       // WPA2 : ASCII 8-63 ตัว
  if (v.length() < 8 || v.length() > 63) return false;
  for (size_t i = 0; i < v.length(); i++) if ((uint8_t)v[i] < 0x20 || (uint8_t)v[i] > 0x7E) return false;
  return true;
}
static void wifiReply(int code, const char* err) {
  char b[80]; snprintf(b, sizeof b, "{\"ok\":%d,\"err\":\"%s\"}", code == 200 ? 1 : 0, err);
  cors(); g_http.send(code, "application/json", b);
}
static void wifiRoutes() {
  g_http.on("/wifi/info", HTTP_GET, []() {
    char e[72], b[120]; escJson(e, sizeof e, g_ssid);
    snprintf(b, sizeof b, "{\"ssid\":\"%s\"}", e);
    cors(); g_http.send(200, "application/json", b);
  });
  g_http.on("/wifi/set", HTTP_OPTIONS, []() { cors(); g_http.sendHeader("Access-Control-Allow-Methods", "POST,GET,OPTIONS"); g_http.send(204); });
  g_http.on("/wifi/set", HTTP_POST, []() {
    if (flashActive()) { wifiReply(409, "BUSY (FLASHING ECU)"); return; }
    if (g_apApplyAt)   { wifiReply(409, "BUSY"); return; }
    if (g_http.arg("old") != String(g_pass)) { wifiReply(403, "WRONG PASSWORD"); return; }
    String ss = g_http.arg("ssid"), pw = g_http.arg("pass");
    if (!wifiSsidOk(ss)) { wifiReply(400, "BAD SSID (1-32 BYTES)"); return; }
    if (!wifiPassOk(pw)) { wifiReply(400, "BAD PASSWORD (8-63 CHARS)"); return; }
    strlcpy(g_ssid, ss.c_str(), sizeof g_ssid);
    strlcpy(g_pass, pw.c_str(), sizeof g_pass);
    g_pref.putString("ssid", g_ssid);
    g_pref.putString("pass", g_pass);
    g_wifiRev = g_wifiRev + 1;
    g_apApplyAt = (millis() + 1500) | 1;                          // ตอบมือถือก่อน แล้วค่อยรีสตาร์ท Wi-Fi
    wifiReply(200, "");
  });
  g_http.on("/wifi/reset", HTTP_POST, []() {
    if (flashActive()) { wifiReply(409, "BUSY (FLASHING ECU)"); return; }
    if (g_apApplyAt)   { wifiReply(409, "BUSY"); return; }
    if (g_http.arg("old") != String(g_pass)) { wifiReply(403, "WRONG PASSWORD"); return; }
    g_pref.remove("ssid"); g_pref.remove("pass");
    strlcpy(g_ssid, MOBILE_SSID, sizeof g_ssid);
    strlcpy(g_pass, MOBILE_PASS, sizeof g_pass);
    g_wifiRev = g_wifiRev + 1;
    g_apApplyAt = (millis() + 1500) | 1;
    wifiReply(200, "");
  });
}

// ---------------- ดาวน์โหลดตาราง MAP เป็น CSV ผ่าน Wi-Fi ----------------
// Print ที่ส่งออกเป็น HTTP แบบ chunked ด้วยบัฟเฟอร์เล็ก (ไม่ต้องเก็บ CSV ทั้งก้อนใน RAM)
class HttpPrint : public Print {
  char b_[512]; size_t n_ = 0;
public:
  size_t write(uint8_t c) override { b_[n_++] = (char)c; if (n_ >= sizeof b_) flush(); return 1; }
  size_t write(const uint8_t* s, size_t l) override { for (size_t i = 0; i < l; i++) write(s[i]); return l; }
  void flush() override { if (n_) { g_http.sendContent(b_, n_); n_ = 0; } }
};
static void mapCsvRoute() {
  g_http.on("/map.csv", HTTP_GET, []() {
    if (!mapReady()) { g_http.send(503, "text/plain", "map not ready"); return; }
    g_http.sendHeader("Content-Disposition", "attachment; filename=afrmap.csv");
    g_http.sendHeader("Cache-Control", "no-cache");
    g_http.setContentLength(CONTENT_LENGTH_UNKNOWN);
    g_http.send(200, "text/csv", "");
    HttpPrint hp;
    mapDumpCsv(hp);
    hp.flush();
    g_http.sendContent("");                                        // จบ chunked
  });
}

// ---------------- เครือข่าย ----------------
static void netStart() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(g_ssid, g_pass, MOBILE_CH, 0, 2);          // สูงสุด 2 เครื่อง
  WiFi.setSleep(false);                                            // ลดหน่วงของ Wi-Fi
  g_http.on("/", HTTP_GET, []() { g_http.sendHeader("Cache-Control", "no-cache"); g_http.send_P(200, "text/html", INDEX_HTML); });
  flashRoutes();
  logoRoutes();
  sdRoutes();
  wifiRoutes();
  mapCsvRoute();
  g_http.onNotFound([]() { g_http.send(404, "text/plain", "not found"); });
  g_http.begin();
  g_ws.begin();
  g_ws.onEvent(onWsEvent);
  g_ws.enableHeartbeat(15000, 3000, 2);                            // ตัดมือถือที่หายเงียบ ๆ
  g_netUp = true;
  g_idleT = millis();
}
static void netStop() {
  g_clients = 0; g_kmhT = 0;
  if (sdUploadActive()) sdUploadEnd(false);                      // ปิด Wi-Fi กลางอัปโหลด : ปิดไฟล์ + คืนบัสให้ทัช
  g_ws.close();
  g_http.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_OFF);
  g_netUp = false;
}

static void netPump() {
  if (g_resetReq) {                                              // สั่งจากหน้าจอเกจ : ไม่ต้องใช้รหัส (ต้องมีตัวเกจอยู่ในมือ)
    g_resetReq = false;
    g_pref.remove("ssid"); g_pref.remove("pass");
    strlcpy(g_ssid, MOBILE_SSID, sizeof g_ssid);
    strlcpy(g_pass, MOBILE_PASS, sizeof g_pass);
    g_wifiRev = g_wifiRev + 1;
    if (g_netUp) g_apApplyAt = (millis() + 400) | 1;             // Wi-Fi เปิดอยู่ -> รีสตาร์ทด้วยชื่อ/รหัสเดิม ; ปิดอยู่ -> ใช้ค่าใหม่ตอนเปิดครั้งหน้า
  }
  { const bool want = g_enabled && !g_idleOff; if (want != g_netUp) { if (want) netStart(); else netStop(); } }
  if (!g_netUp) return;
  g_http.handleClient();
  sdUploadWatchdog();                                            // อัปโหลดไป SD เงียบเกิน 8 วิ = ยกเลิก (กันล็อกบัสค้างจนทัชไม่ตอบ)
  g_ws.loop();
#if WIFI_IDLE_OFF_MS > 0
  if (g_clients > 0 || WiFi.softAPgetStationNum() > 0 || g_apApplyAt) g_idleT = millis();   // มีมือถือต่ออยู่ (รวมที่เพิ่งต่อ Wi-Fi/กำลังโหลดหน้าเว็บ/แฟลช) = ไม่ปิด
  else if (millis() - g_idleT >= (uint32_t)WIFI_IDLE_OFF_MS) { g_idleOff = true; return; }   // ไม่มีใครต่อครบเวลา -> ปิด (รอบถัดไป netStop)
#endif
  if (g_apApplyAt && (int32_t)(millis() - g_apApplyAt) >= 0) {   // รีสตาร์ท Wi-Fi ของเกจด้วยชื่อ/รหัสใหม่ (มือถือที่ต่ออยู่จะหลุด)
    g_apApplyAt = 0;
    WiFi.softAPdisconnect(false);
    vTaskDelay(pdMS_TO_TICKS(200));
    WiFi.softAP(g_ssid, g_pass, MOBILE_CH, 0, 2);
    g_clients = 0; g_kmhT = 0;
  }
  if (g_clients > 0) {
    static uint32_t tLive = 0, tStat = 0;
    uint32_t now = millis();
    if (now - tLive >= 80) {                                       // ~12 ครั้ง/วินาที
      tLive = now;
      size_t n = buildLive(g_tx, sizeof g_tx);
      if (n) g_ws.broadcastTXT((const char*)g_tx, n);
    }
    if (now - tStat >= 1000) {
      tStat = now;
      size_t n = buildStatus(g_tx, sizeof g_tx);
      if (n) g_ws.broadcastTXT((const char*)g_tx, n);
    }
  }
}
static void netTask(void*) {
  for (;;) { netPump(); vTaskDelay(pdMS_TO_TICKS(5)); }
}

void mobileBegin() {
  g_pref.begin("mobile", false);
  g_enabled = g_pref.getBool("on", true);
  { String ss = g_pref.getString("ssid", ""), pw = g_pref.getString("pass", "");   // ชื่อ/รหัสที่ผู้ใช้ตั้งผ่านแอป (ถ้าไม่ครบ/ผิดรูปแบบ = ใช้ค่าใน config.h)
    if (wifiSsidOk(ss) && wifiPassOk(pw)) { strlcpy(g_ssid, ss.c_str(), sizeof g_ssid); strlcpy(g_pass, pw.c_str(), sizeof g_pass); } }
  g_evq = xQueueCreate(24, sizeof(Ev));
  xTaskCreatePinnedToCore(netTask, "mobile", 8192, nullptr, 1, nullptr, 0);   // core 0 (ร่วมกับ Wi-Fi) ความสำคัญต่ำกว่า task ECU
}

void mobileLoop(uint32_t now) {
  (void)now;
  if (!g_evq) return;
  Ev e;
  while (xQueueReceive(g_evq, &e, 0) == pdTRUE) {
    switch (e.t) {
      case EV_SET:
        if (e.a >= 0 && e.a < NKEYS) uiRemoteSet(KEYS[e.a], e.b);
        break;
      case EV_THM: uiThemeSetMode(e.a, e.b >> 4, e.b & 15); break;
      case EV_THC: uiThemeSetRole(e.a >> 4, e.a & 15, (uint16_t)e.b); break;
      case EV_THW: uiThemeSave(); break;
      case EV_ROT: {                                                   // ไม่เปลี่ยนขณะแฟลช ECU หรือรถวิ่ง
        EcuData d; ecuGet(d); float kmh = 0;
        if (flashActive() || (d.hasSpeed && d.speed > 3) || (mobileSpeed(kmh) && kmh > 3)) break;
        mapSave();                                                     // เก็บ Log AF MAP ก่อนรีสตาร์ท
        screenRotRequest(e.a != 0);
      } break;
      case EV_PAGE: uiGoto(e.a); break;
      case EV_DRAG: uiDragTap(); break;
      case EV_DRAGCLR: uiDragLogClear(); break;
      case EV_CMD:
        if (e.a == 'r') ecuReadDtc();
        else if (e.a == 'c') ecuClearDtc();
        else if (e.a == 'e') ecuResetEcu();
        else if (e.a == 'n') ecuReconnect();
        else if (e.a == 'l') uiPreviewSplash();
        else if (e.a == 'x') uiSpeedMaxReset();                       // ล้างความเร็วสูงสุด (ปุ่ม รีเซ็ต MAX ในหน้า GPS ของแอป)
        else if (e.a == 'p') uiTripReset();                            // แตะการ์ด TRIP หน้า R2 ในแอป
        else if (e.a == 'q') uiPeakRpmReset();                         // แตะหน้าปัด R2 ในแอป
        else if (e.a == 'k') uiPeakReset();                            // ล้างค่าพีคทั้งหมด (แตะหน้า R10 ในแอป)
        else if (e.a == 't') touchCalReset();                          // รีเซ็ตทัชกลับค่าโรงงาน (กรณีปรับแล้วกดไม่ตรงจนเข้าเมนูไม่ได้)
        break;
    }
  }
}
