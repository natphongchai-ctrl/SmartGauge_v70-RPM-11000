// ตัวจำลองบนคอมพิวเตอร์ : ทดสอบการ "แตะเลือกค่า" ของหน้า R5 R6 R7 R8 R11 (src/gauge_pages6.inc จริง)
//   g++ -std=c++17 -O1 -Itools/sim_stub -Iinclude -Isrc tools/sim_slots.cpp -o /tmp/sim_slots
//   /tmp/sim_slots test                       -> ชุดทดสอบอัตโนมัติ (กติกาเลือกค่า / จำค่า / พิกัดสัมผัส)
//   /tmp/sim_slots shot R11 out.ppm [night|day] [แตะ x,y ...]   -> วาดหน้า แล้วแตะตามพิกัด (พิกเซลจอ 320x240) แล้วบันทึกภาพ
#include "Arduino.h"
#include <string>
#include <map>
#include <vector>
constexpr int SCREEN_W = 320, SCREEN_H = 240; constexpr float RPM_REDLINE = 8500.0f, RPM_MAX = 12000.0f; constexpr bool SCREEN_INVERT = false;
constexpr uint16_t rgb565(int r, int g, int b) { return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)); }
static uint16_t FB[SCREEN_W * SCREEN_H];
enum { TL_DATUM, TR_DATUM, MC_DATUM };
struct TFT { bool sw = false; void setSwapBytes(bool s) { sw = s; } void invertDisplay(bool) {} void fillCircle(int, int, int, uint16_t) {}
  void setTextDatum(int) {} void setTextSize(int) {} void setTextColor(uint16_t, uint16_t = 0) {} void drawString(const char*, int, int, int = 0) {}
  void pushImage(int x, int y, int w, int h, const uint16_t* d) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int px = x + i, py = y + j; if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) FB[py * SCREEN_W + px] = d[j * w + i]; } } } tft;
struct Preferences {                                         // NVS จำลองในหน่วยความจำ
  std::map<std::string, std::vector<uint8_t>> m;
  size_t getBytesLength(const char* k) { auto i = m.find(k); return i == m.end() ? 0 : i->second.size(); }
  size_t getBytes(const char* k, void* b, size_t n) { auto i = m.find(k); if (i == m.end()) return 0; memcpy(b, i->second.data(), n < i->second.size() ? n : i->second.size()); return i->second.size(); }
  size_t putBytes(const char* k, const void* b, size_t n) { m[k].assign((const uint8_t*)b, (const uint8_t*)b + n); return n; }
  uint16_t getUShort(const char* k, uint16_t d) { auto i = m.find(k); return i == m.end() ? d : (uint16_t)(i->second[0] | (i->second[1] << 8)); }
  void putUShort(const char* k, uint16_t v) { uint8_t t[2] = {(uint8_t)v, (uint8_t)(v >> 8)}; putBytes(k, t, 2); }
} prefs;
template <class T> static T constrain(T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }
struct EcuData { bool hasMap = true, hasSpeed = true, hasIat = true; float mapKpa = 101, speed = 124, injMs = 2.0f, spark = 10.8f, iatC = 41, stft = 1.021f, ltft = 1.0f, o2V = 0.78f; } D;
enum EcuState { ECU_OFF, ECU_ONLINE }; static EcuState ST = ECU_ONLINE;
static float sRpm = 6850, sEot = 88, sBatt = 14.2f, sAfr = 13.6f, sTps = 68;
static bool g_themeDay = false, g_tempAct = false, g_shiftAct = false; constexpr float EOT_CRIT = 120;
static uint16_t C_TXT = rgb565(245, 248, 255), C_DIM = rgb565(120, 120, 120), K_RED = rgb565(250, 3, 14), K_CYAN = rgb565(0, 200, 255), K_YEL = rgb565(255, 220, 0), K_ORG = rgb565(254, 144, 2), C_BG = 0;
static uint16_t colRpm(float r) { return r >= 8500 ? K_RED : (r >= 8000 ? K_ORG : C_TXT); }
static float tpsShown() { return sTps; }
static void fmtInt(char* b, size_t n, float v) { snprintf(b, n, "%d", (int)(v + (v >= 0 ? 0.5f : -0.5f))); }
static void fmtSpeed(char* b, size_t n) { if (D.hasSpeed) fmtInt(b, n, D.speed); else snprintf(b, n, "--"); }
static uint32_t alertPeriod(int) { return 200; }
static void (*g_bgHook)(int, int, int, int, uint16_t*) = nullptr;
static void skCompose(int, int, int, int, uint16_t*) {}
static void txt(int, int, const char*, int, uint16_t, uint16_t, int) {}
static float gpsRateHz() { return 1.0f; }
#include "num_font.h"
#include "gauge_pages3.inc"
#include "gauge_pages4.inc"
#define DRAG_AUTO_ARM 0
#define DRAG_START_KMH 3.0f
#define DRAG_STOP_KMH 1.5f
struct UiDrag { uint8_t st; bool gps; float el, dist, res[4], trap, best; };
static uint8_t g_spdUsed = 0; static uint32_t gpsSpeedStamp() { return 0; } static uint32_t mobileSpeedStamp() { return 0; } static bool gpsSeen() { return false; } static int gpsSats() { return 0; }
#include "gauge_pages5.inc"
#include "gauge_pages6.inc"
static void dump(const char* path) { FILE* f = fopen(path, "wb"); fprintf(f, "P6\n320 240\n255\n"); for (int i = 0; i < 320 * 240; i++) { uint16_t c = FB[i]; fputc(((c >> 11) & 31) * 255 / 31, f); fputc(((c >> 5) & 63) * 255 / 63, f); fputc((c & 31) * 255 / 31, f); } fclose(f); }
struct Pg { const char* name; void (*enter)(); bool (*tap)(int, int); int zp; };
static const Pg PG[] = {{"R5", r6Enter, r6Tap, ZP_R5}, {"R6", r7Enter, r7Tap, ZP_R6}, {"R7", r8Enter, r8Tap, ZP_R7}, {"R8", r9Enter, r9Tap, ZP_R8}, {"R11", r12Enter, r12Tap, ZP_R11}};
static const char* ZN[ZI_N] = {"RPM", "SPD", "TPS", "AFR", "ECT", "IAT", "MAP", "BAT", "INJ", "IGN", "TRIM", "O2", "PKR", "PKS", "PKE", "MINB", "PKM", "PKI"};
static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static void center(int pg, int i, int& x, int& y) { float sx, sy; zSlotXY(pg, i, sx, sy); const ZPg& g = ZPG[pg]; x = (int)((sx + g.tx + g.tw * 0.5f) * ZU); y = (int)((sy + g.ty + g.th * 0.5f) * ZU); }
static int runTests() {
  // 1) ค่าเริ่มต้นถูกต้องทุกหน้า (ไม่ซ้ำ ไม่ใช่ตัวหลักของหน้า)
  zSlotDefaults();
  for (int p = 0; p < ZP_N; p++) CHECK(zSlotPageOk(p), "default page %d invalid", p);
  // 2) แตะวนครบ : ทุกหน้า ทุกช่อง แตะ 60 ครั้ง ต้องไม่ซ้ำกันในหน้า ไม่เจอค่าที่ตัดออก และไม่ค้าง
  for (const Pg& p : PG) {
    zSlotDefaults(); p.enter();
    if (p.zp == ZP_R11) {   // R11 : ยกเลิกแตะเลือกค่าแล้ว -> แตะทุกช่อง ค่าต้องไม่เปลี่ยน
      for (int i = 0; i < 12; i++) { int x, y; center(p.zp, i, x, y); for (int k = 0; k < 5; k++) p.tap(x, y); }
      for (int i = 0; i < 12; i++) CHECK(zSlotItem(ZP_R11, i) == ZSLOT_DEF[12 + i], "R11 slot %d changed by tap", i);
      continue;
    }
    for (int i = 0; i < ZPG[p.zp].n; i++) {
      int x, y; center(p.zp, i, x, y);
      CHECK(zSlotAt(p.zp, x, y) == i, "%s slot %d centre maps to %d", p.name, i, zSlotAt(p.zp, x, y));
      std::vector<int> seen;
      for (int k = 0; k < 60; k++) {
        const uint8_t before = zSlotItem(p.zp, i);
        p.tap(x, y);
        CHECK(zSlotPageOk(p.zp), "%s invalid after tap slot %d step %d", p.name, i, k);
        if (zSlotItem(p.zp, i) == before) { CHECK(false, "%s slot %d stuck at %s", p.name, i, ZN[before]); break; }
        seen.push_back(zSlotItem(p.zp, i));
      }
      printf("%s slot %d cycle: ", p.name, i); for (size_t k = 0; k < 20 && k < seen.size(); k++) printf("%s ", ZN[seen[k]]); printf("...\n");
    }
  }
  // 3) ไม่มีข้อมูล (ไม่มี GPS/MAP/IAT) : ข้าม SPD / MAP / IAT / PKM
  zSlotDefaults(); D.hasSpeed = D.hasMap = D.hasIat = false;
  { zSlotDefaults(); int x, y; center(ZP_R8, 1, x, y);
    for (int k = 0; k < 40; k++) { r9Tap(x, y); const uint8_t it = zSlotItem(ZP_R8, 1); CHECK(it != ZI_PKM && it != ZI_SPD && it != ZI_IAT && it != ZI_MAP, "offered unavailable %s", ZN[it]); } }
  D.hasSpeed = D.hasMap = D.hasIat = true;
  // 4) จำค่าข้ามการรีสตาร์ต
  zSlotDefaults(); r9Enter();
  { int x, y; center(ZP_R8, 1, x, y); r9Tap(x, y); }
  uint8_t saved[sizeof g_zSlot]; memcpy(saved, g_zSlot, sizeof saved);
  memset(g_zSlot, 0xEE, sizeof g_zSlot); zSlotLoad();
  CHECK(!memcmp(saved, g_zSlot, sizeof saved), "persist mismatch");
  CHECK(zSlotItem(ZP_R8, 1) != ZSLOT_DEF[9 + 1], "slot change lost");
  // 5) ข้อมูลใน flash เสียหาย -> กลับค่าเริ่มต้นเฉพาะหน้านั้น (หน้าอื่นคงค่า)
  { uint8_t bad[sizeof g_zSlot]; memcpy(bad, saved, sizeof bad); bad[ZPG[ZP_R6].base] = 99; bad[ZPG[ZP_R8].base + 1] = bad[ZPG[ZP_R8].base]; prefs.putBytes("zsl", bad, sizeof bad); zSlotLoad();
    for (int i = 0; i < 3; i++) { CHECK(zSlotItem(ZP_R6, i) == ZSLOT_DEF[3 + i], "R6 not reset"); CHECK(zSlotItem(ZP_R8, i) == ZSLOT_DEF[9 + i], "R8 not reset"); }
    for (int i = 0; i < 12; i++) CHECK(zSlotItem(ZP_R11, i) == ZSLOT_DEF[12 + i], "R11 must stay default"); }
  prefs.putBytes("zsl", "abc", 3); zSlotLoad(); CHECK(!memcmp(g_zSlot, ZSLOT_DEF, sizeof g_zSlot), "wrong-size blob not ignored");
  // 6) แตะนอกช่อง (บนสุดของหน้า) ไม่เปลี่ยนค่า
  zSlotDefaults(); r12Enter(); { const uint8_t a = zSlotItem(ZP_R11, 0); r12Tap(2, 2); CHECK(zSlotItem(ZP_R11, 0) == a, "tap outside changed"); }
  zSlotDefaults(); r9Enter(); { uint8_t a[3]; for (int i = 0; i < 3; i++) a[i] = zSlotItem(ZP_R8, i); r9Tap(160, 60); for (int i = 0; i < 3; i++) CHECK(a[i] == zSlotItem(ZP_R8, i), "R8 tap on gauge changed slot"); }
  // 7) แตะป้าย MAX ในการ์ด R5 = รีเซ็ตความเร็วสูงสุด (ไม่เปลี่ยนค่า) ; แตะที่อื่นในการ์ด = เปลี่ยนค่า
  zSlotDefaults(); g_dgMax = 150; r6Enter();
  { int bx = -1, by = -1, bw = 0, bh = 0; for (int i = 0; i < rvN; i++) if (rv[i].id == RK_PKSL) zRvBox(rv[i], bx, by, bw, bh);
    CHECK(bx >= 0, "PKSL missing in default R5");
    r6Tap(bx + bw / 2, by + bh / 2); CHECK(g_dgMax == 0, "MAX tap did not reset"); CHECK(zSlotItem(ZP_R5, 0) == ZI_SPD, "MAX tap changed slot");
    int x, y; center(ZP_R5, 0, x, y); r6Tap(x, y); CHECK(zSlotItem(ZP_R5, 0) != ZI_SPD, "card tap did not change");
    int has = 0; for (int i = 0; i < rvN; i++) has |= rv[i].id == RK_PKSL; CHECK(!has, "PKSL should vanish when SPD card replaced"); }
  // 8) ช่องไม่ทับกัน และอยู่ในจอ
  for (const Pg& p : PG) { const ZPg& g = ZPG[p.zp];
    for (int i = 0; i < g.n; i++) { float x, y; zSlotXY(p.zp, i, x, y);
      CHECK((x + g.tx) < 1280 && (x + g.tx + g.tw) > 0 && (y + g.ty) < 960 && (y + g.ty + g.th) > 0, "%s slot %d zone off-screen", p.name, i);   // โซนล้นขอบจอได้ (ไม่มีผล) แต่ต้องมีส่วนอยู่ในจอ
      for (int j = i + 1; j < g.n; j++) { float x2, y2; zSlotXY(p.zp, j, x2, y2);
        const bool ov = (x + g.tx) < (x2 + g.tx + g.tw) && (x2 + g.tx) < (x + g.tx + g.tw) && (y + g.ty) < (y2 + g.ty + g.th) && (y2 + g.ty) < (y + g.ty + g.th);
        CHECK(!ov, "%s zones %d/%d overlap", p.name, i, j); } } }
  // 9) กรอบล้างตัวเลขของช่องที่แตะเลือกได้ ต้องไม่ทับ "หมึก" ของตัวเลขอื่นในหน้า (ทุกหน้า ทุกช่อง ทุกค่าที่เลือกได้ ด้วยข้อความกว้างสุด)
  { int pairs = 0;
    for (const Pg& p : PG) { const ZPg& g = ZPG[p.zp];
      for (int i = 0; i < g.n; i++) for (uint8_t a = 0; a < ZI_N; a++) {
        if ((g.ex >> a) & 1) continue;
        zSlotDefaults(); g_zSlot[g.base + i] = a;                  // บังคับค่า (ไม่สนว่าซ้ำกับช่องอื่น : ตรวจกรอบอย่างเดียว)
        p.enter();
        auto ink = [&](int k, int& x0, int& x1, int& y0, int& y1) {   // กรอบหมึกจริงของตัวเลข k (พิกเซล) จากขอบ bitmap ของตัวอักษร
          const RVal& v = rv[k]; char t[16]; const char* sx = t; rvFmt(v.id, t, sizeof t);
          if (v.boxPx) for (int z = 0; z < ZI_N; z++) if (ZITEMS[z].rk == v.id) sx = ZITEMS[z].widest;
          NfGlyph gl; int w4 = 0, ymin = 99, ymax = -99; for (const char* c = sx; *c; c++) { const int gi = v.ix(*c); if (gi < 0) continue; memcpy_P(&gl, &v.f->g[gi], sizeof gl); w4 += gl.adv; ymin = std::min(ymin, (int)gl.yo); ymax = std::max(ymax, gl.yo + gl.h); }
          y0 = v.base + ymin; y1 = v.base + ymax;
          const int axq = (int)lroundf(v.ax * 4.0f); const int pen = v.al == 0 ? axq : (v.al == 1 ? axq - w4 / 2 : axq - w4);
          x0 = (pen + 2) >> 2; x1 = x0 + (w4 + 3) / 4;
        };
        // rvUpdate/zRv วาดตามลำดับ rv[] : กล่องล้างของตัวที่วาดทีหลัง ต้องไม่ทับ "หมึก" (พื้นที่ตัวเลขจริง) ของตัวที่วาดก่อน
        for (int a1 = 0; a1 < rvN; a1++) for (int b1 = 0; b1 < a1; b1++) {
          if (!rv[a1].boxPx && !rv[b1].boxPx) continue;
          int bx, by, bw, bh; zRvBox(rv[a1], bx, by, bw, bh);
          int i0, i1, iy0, iy1; ink(b1, i0, i1, iy0, iy1); pairs++;
          const bool hx = bx < i1 && i0 < bx + bw, hy = by < iy1 && iy0 < by + bh;
          CHECK(!(hx && hy), "%s slot %d item %s: clear box of #%d [%d,%d)x[%d,%d) clips ink of #%d [%d,%d)x[%d,%d)", p.name, i, ZN[a], a1, bx, bx + bw, by, by + bh, b1, i0, i1, iy0, iy1); } } }
    printf("overlap check: %d pairs\n", pairs); }
  // 10) ตัวเลขกว้างสุดของทุกค่าต้องอยู่ในกรอบของช่องตัวเองทุกหน้า (ยกเว้นเลขรอบ 6 ตัว "10,200+" ในหน้า R11 : ช่องแคบ ตัดหัวเลขเหมือนเดิม)
  for (const Pg& p : PG) { const ZPg& g = ZPG[p.zp];
    for (int i = 0; i < g.n; i++) for (uint8_t a = 0; a < ZI_N; a++) {
      if ((g.ex >> a) & 1) continue;
      zSlotDefaults(); g_zSlot[g.base + i] = a; p.enter();
      for (int k = 0; k < rvN; k++) { if (!rv[k].boxPx || rv[k].id != ZITEMS[a].rk) continue;
        int bx, by, bw, bh; zRvBox(rv[k], bx, by, bw, bh);
        NfGlyph gl; int w4 = 0; for (const char* c = ZITEMS[a].widest; *c; c++) { const int gi = rv[k].ix(*c); if (gi < 0) continue; memcpy_P(&gl, &rv[k].f->g[gi], sizeof gl); w4 += gl.adv; }
        const int x1 = (((int)lroundf(rv[k].ax * 4.0f)) + 2) >> 2, x0 = x1 - (w4 + 3) / 4;
        const bool known = p.zp == ZP_R11 && (a == ZI_RPM || a == ZI_PKR);
        if (!(x0 >= bx && x1 <= bx + bw)) { if (known) printf("note: %s slot %d %s 6-char value clipped by %d px (known limit)\n", p.name, i, ZN[a], bx - x0); else CHECK(false, "%s slot %d item %s wider than own box", p.name, i, ZN[a]); }
        break; } } }
  zSlotDefaults();
  printf(fails ? "\n%d FAILED\n" : "\nALL PASS\n", fails);
  return fails ? 1 : 0;
}
int main(int argc, char** argv) {
  std::string cmd = argc > 1 ? argv[1] : "test";
  g_pkRpm = 8420; g_dgMax = 187; g_pkEct = 96; g_pkMap = 212; g_pkIgn = 32.0f; g_minBat = 12.4f;
  if (cmd == "test") return runTests();
  // shot <หน้า> <out.ppm> [night|day] [x,y ...]
  std::string pg = argv[2];
  if (argc > 4 && std::string(argv[4]) == "day") { g_themeDay = true; C_TXT = rgb565(14, 22, 40); }
  const Pg* P = nullptr; for (const Pg& p : PG) if (pg == p.name) P = &p;
  if (!P) { fprintf(stderr, "page?\n"); return 2; }
  if (const char* e = getenv("ZSLOTS")) { zSlotDefaults(); int k = 0; for (const char* s = e; *s && k < 24; k++) { g_zSlot[k] = (uint8_t)atoi(s); while (*s && *s != ',') s++; if (*s) s++; } }
  else zSlotDefaults();
  if (const char* e = getenv("ZRPM")) sRpm = atof(e);                 // ค่าทดสอบกรณีกว้างสุด
  if (const char* e = getenv("ZSPARK")) D.spark = atof(e);
  if (const char* e = getenv("ZPKRPM")) g_pkRpm = atof(e);
  P->enter();
  for (int a = 5; a < argc; a++) { int x, y; if (sscanf(argv[a], "%d,%d", &x, &y) == 2) P->tap(x, y); }
  dump(argv[3]); return 0;
}
