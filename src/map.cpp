#include "map.h"
#include "config.h"
#include "ecu.h"
#include <LittleFS.h>
#include <esp_heap_caps.h>
#include <esp_system.h>

static const float TPS_K03[] = {
  0, 0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f, 4, 5, 6, 8, 10, 12, 14, 16, 18.7f, 21.1f, 26.5f, 32, 39, 45, 51, 60.5f, 72.5f
};
static const float TPS_STD[] = {
  0, 0.5f, 1, 1.5f, 2, 2.5f, 3, 4, 5, 6, 7, 8, 10, 12.5f, 15, 17.5f, 20, 22.4f, 25, 27.5f, 30, 34.9f, 39.8f, 45, 50, 54.9f, 59.9f, 66, 72.5f
};
static_assert(sizeof TPS_K03 / sizeof(float) <= MAP_COLS && sizeof TPS_STD / sizeof(float) == MAP_COLS, "TPS axis size");
#define MAP_AXIS_FILE "/mapaxis.txt"      // จำตารางล่าสุด (ใช้ตอนยังไม่ได้ต่อ ECU)
static bool g_k03 = false, g_dirty = false;
int   mapCols()     { return g_k03 ? (int)(sizeof TPS_K03 / sizeof(float)) : MAP_COLS; }
float mapTps(int c) { const int n = mapCols(); c = c < 0 ? 0 : (c >= n ? n - 1 : c); return g_k03 ? TPS_K03[c] : TPS_STD[c]; }
static const char* mapPath() { return g_k03 ? "/afrmap_k03.bin" : "/afrmap_std.bin"; }

constexpr size_t MAP_N = (size_t)MAP_ROWS * MAP_COLS;

static uint8_t *aAfr = nullptr;   // AFR x10        (0.1 A/F)
static uint8_t *aInj = nullptr;   // INJ ms x16     (0.0625 ms)
static uint8_t *aIgt = nullptr;   // (spark+20) x4  (0.25 deg, -20..43.75)
static uint8_t *aCnt = nullptr;   // จำนวนตัวอย่าง (อิ่มตัวที่ 255)
static uint32_t g_pts = 0, g_cells = 0, g_recSeq = 0;
static int g_lastR = -1, g_lastC = -1;

// เวอร์ชันไฟล์ผูกกับสูตร AFR: เปลี่ยน AFR_MODE (หรืออัปเดตสูตร) -> ไฟล์เก่าถูกทิ้ง ไม่ให้ค่าคนละสเกลปนกัน
static inline uint8_t mapFileVer() { return (uint8_t)(10 + ecuAfrMode()); }   // ตามสูตรที่เลือกอยู่ตอนนี้ (เปลี่ยนสูตร -> ไฟล์เก่าใช้ไม่ได้)

struct MapHdr {
  char magic[4];
  uint8_t ver, pad;
  uint16_t rows, cols;
  uint32_t pts, cells;
};

static void* alloc8(size_t n) { return heap_caps_calloc(n, 1, MALLOC_CAP_8BIT); }

bool mapReady() { return aCnt != nullptr; }

bool mapBegin() {
  aAfr = (uint8_t*)alloc8(MAP_N); aInj = (uint8_t*)alloc8(MAP_N);
  aIgt = (uint8_t*)alloc8(MAP_N); aCnt = (uint8_t*)alloc8(MAP_N);
  if (!aAfr || !aInj || !aIgt || !aCnt) {
    free(aAfr); free(aInj); free(aIgt); free(aCnt);
    aAfr = aInj = aIgt = aCnt = nullptr;
    return false;
  }
  if (LittleFS.begin(true) && LittleFS.exists(MAP_AXIS_FILE)) { File f = LittleFS.open(MAP_AXIS_FILE, "r"); if (f) { g_k03 = f.read() == 'K'; f.close(); } }
  mapLoad();
  return true;
}

// เฉลี่ยแบบเคลื่อนที่ + ปัดเศษแบบสุ่ม (ไม่เอนเอียง) เพื่อให้เก็บ 1 ไบต์ได้โดยค่าไม่ค้าง
static uint8_t blend(uint8_t old, float x, uint8_t n) {
  float w = 1.0f / (float)(n < MAP_AVG_WINDOW ? n + 1 : MAP_AVG_WINDOW);
  float v = (float)old + (x - (float)old) * w;
  if (v < 0) v = 0; if (v > 255) v = 255;
  int iv = (int)v;
  float fr = v - (float)iv;
  if ((float)(esp_random() & 0xFFFF) < fr * 65536.0f) iv++;
  return (uint8_t)(iv > 255 ? 255 : iv);
}

int mapRowOfRpm(float rpm) {
  if (rpm < MAP_RPM_MIN - MAP_RPM_STEP / 2 || rpm >= MAP_RPM_MAX + MAP_RPM_STEP / 2) return -1;
  int r = (int)((rpm - MAP_RPM_MIN + MAP_RPM_STEP / 2) / MAP_RPM_STEP);
  return r < 0 ? 0 : (r >= MAP_ROWS ? MAP_ROWS - 1 : r);
}
int mapColOfTps(float tps) {
  int best = 0; float bd = fabsf(tps - mapTps(0));
  for (int i = 1; i < mapCols(); i++) {           // หาจุดแกน TPS ที่ใกล้ที่สุด
    float d = fabsf(tps - mapTps(i));
    if (d < bd) { bd = d; best = i; }
  }
  return best;
}

bool mapRecord(const EcuData& d) {
  if (!aCnt) return false;
  int r = mapRowOfRpm((float)d.rpm);
  if (r < 0) return false;
  if (d.afr < 8.0f || d.afr > 25.0f) return false;
  int c = mapColOfTps(d.tpsPct);
  size_t i = (size_t)r * MAP_COLS + c;
  uint8_t n = aCnt[i];
  aAfr[i] = blend(aAfr[i], d.afr * 10.0f, n);
  aInj[i] = blend(aInj[i], d.injMs * 16.0f, n);
  aIgt[i] = blend(aIgt[i], (d.spark + 20.0f) * 4.0f, n);
  if (n == 0) g_cells++;
  if (n < 255) aCnt[i] = n + 1;
  g_pts++; g_recSeq++; g_dirty = true;
  g_lastR = r; g_lastC = c;
  return true;
}

void mapAggregate(int r0, int r1, int c0, int c1, MapAgg& o) {
  o = MapAgg();
  if (!aCnt) return;
  float s0 = 0, s1 = 0, s2 = 0; uint32_t w = 0;
  for (int r = r0; r <= r1; r++) {
    size_t base = (size_t)r * MAP_COLS;
    for (int c = c0; c <= c1; c++) {
      size_t i = base + c; uint8_t n = aCnt[i];
      if (!n) continue;
      s0 += (float)aAfr[i] * n; s1 += (float)aInj[i] * n; s2 += (float)aIgt[i] * n; w += n;
    }
  }
  if (!w) return;
  o.cnt = w > 65535 ? 65535 : (uint16_t)w;
  o.v[0] = s0 / w / 10.0f;
  o.v[1] = s1 / w / 16.0f;
  o.v[2] = s2 / w / 4.0f - 20.0f;
}

uint32_t mapPoints() { return g_pts; }
uint32_t mapCells()  { return g_cells; }
int mapLastRow() { return g_lastR; }
int mapLastCol() { return g_lastC; }
uint32_t mapRecSeq() { return g_recSeq; }

void mapClear(bool removeFile) {
  if (aCnt) { memset(aAfr, 0, MAP_N); memset(aInj, 0, MAP_N); memset(aIgt, 0, MAP_N); memset(aCnt, 0, MAP_N); }
  g_pts = g_cells = 0; g_lastR = g_lastC = -1; g_recSeq++; g_dirty = false;
  if (removeFile && LittleFS.begin(true)) LittleFS.remove(mapPath());
}

bool mapSave() {
  if (!aCnt || !LittleFS.begin(true)) return false;
  File f = LittleFS.open(mapPath(), "w");
  if (!f) return false;
  MapHdr h = {{'N', 'S', 'M', '2'}, mapFileVer(), 0, (uint16_t)MAP_ROWS, (uint16_t)mapCols(), g_pts, g_cells};
  bool ok = f.write((const uint8_t*)&h, sizeof h) == sizeof h;
  ok = ok && f.write(aAfr, MAP_N) == MAP_N;
  ok = ok && f.write(aInj, MAP_N) == MAP_N;
  ok = ok && f.write(aIgt, MAP_N) == MAP_N;
  ok = ok && f.write(aCnt, MAP_N) == MAP_N;
  f.close();
  if (ok) g_dirty = false;
  return ok;
}

bool mapLoad() {
  if (!aCnt || !LittleFS.begin(true)) return false;
  if (!LittleFS.exists(mapPath())) return false;
  File f = LittleFS.open(mapPath(), "r");
  if (!f) return false;
  MapHdr h;
  bool ok = f.read((uint8_t*)&h, sizeof h) == sizeof h
         && memcmp(h.magic, "NSM2", 4) == 0 && h.ver == mapFileVer() && h.rows == MAP_ROWS && h.cols == mapCols();
  ok = ok && f.read(aAfr, MAP_N) == MAP_N;
  ok = ok && f.read(aInj, MAP_N) == MAP_N;
  ok = ok && f.read(aIgt, MAP_N) == MAP_N;
  ok = ok && f.read(aCnt, MAP_N) == MAP_N;
  f.close();
  if (!ok) { mapClear(false); return false; }
  g_pts = h.pts; g_cells = 0;
  for (size_t i = 0; i < MAP_N; i++) if (aCnt[i]) g_cells++;
  g_recSeq++; g_dirty = false;
  return true;
}

void mapSetAxis(bool k03) {
  if (k03 == g_k03 || !aCnt) return;
  if (g_dirty) mapSave();                                        // เก็บข้อมูลของตารางเดิมก่อน
  g_k03 = k03;
  mapClear(false); mapLoad();
  if (LittleFS.begin(true)) { File f = LittleFS.open(MAP_AXIS_FILE, "w"); if (f) { f.write((uint8_t)(k03 ? 'K' : 'S')); f.close(); } }
}

void mapDumpCsv(Print& p) {
  if (!aCnt) return;
  p.println("rpm,tps,afr,inj_ms,igt_deg,count");
  for (int r = 0; r < MAP_ROWS; r++) {
    for (int c = 0; c < mapCols(); c++) {
      size_t i = (size_t)r * MAP_COLS + c;
      if (!aCnt[i]) continue;
      p.printf("%d,%.1f,%.1f,%.2f,%.2f,%u\n", MAP_RPM_MIN + r * MAP_RPM_STEP, mapTps(c),
               aAfr[i] / 10.0f, aInj[i] / 16.0f, aIgt[i] / 4.0f - 20.0f, (unsigned)aCnt[i]);
    }
    delay(1);
  }
}
