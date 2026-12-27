// ตัวจำลองบนคอมพิวเตอร์ : คอมไพล์ src/gauge_pages7.inc จริง แล้ววาดหน้า R1+ ลงเฟรมบัฟเฟอร์ -> PPM  (ไม่ต้องใช้ ESP32)
// awk '/^\/\/  R1 : เกจกลม/{exit} !/#include/' src/gauge_pages5.inc > /tmp/sim_sg_rv.inc
// g++ -I/tmp -std=c++17 -O1 -Itools/sim_stub -Iinclude -Isrc tools/sim_sg.cpp -o /tmp/sim_sg && /tmp/sim_sg out.ppm
#include "Arduino.h"
#include <string>
#include <cstring>
#include "sg_page.h"
constexpr int SCREEN_W = 320, SCREEN_H = 240; constexpr float RPM_REDLINE = 8500.0f;
constexpr uint16_t rgb565(int r, int g, int b) { return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)); }
static uint16_t FB[SCREEN_W * SCREEN_H];
struct TFT { bool sw = false; void setSwapBytes(bool s) { sw = s; }
  void pushImage(int x, int y, int w, int h, const uint16_t* d) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int px = x + i, py = y + j; if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H) FB[py * SCREEN_W + px] = d[j * w + i]; } } } tft;
struct EcuData { bool hasIat = false, hasMap = true, hasSpeed = true; float mapKpa = 101, iatC = 36, stft = 1, o2V = 0.5f, speed = 86, injMs = 2.45f, spark = 18.5f; } D;
static float sRpm = 6850, sEot = 88, sBatt = 14.2f, sAfr = 14.2f, sTps = 35;
static bool g_themeDay = false; static bool g_tempAct = false; constexpr float EOT_CRIT = 120;
static uint16_t C_TXT = rgb565(245, 248, 255), C_DIM = rgb565(120, 120, 120), K_RED = rgb565(250, 3, 14), K_CYAN = rgb565(0, 200, 255), K_YEL = rgb565(255, 220, 0), K_ORG = rgb565(254, 144, 2);
static uint16_t colRpm(float r) { return r >= 8500 ? K_RED : (r >= 8000 ? K_ORG : C_TXT); }
static float tpsShown() { return sTps; }
static void fmtInt(char* b, size_t n, float v) { snprintf(b, n, "%d", (int)(v + (v >= 0 ? 0.5f : -0.5f))); }
static void fmtSpeed(char* b, size_t n) { if (D.hasSpeed) fmtInt(b, n, D.speed); else snprintf(b, n, "--"); }
static float hpRpmFrac() { float f = sRpm / 12000.0f; return f < 0 ? 0 : (f > 1 ? 1 : f); }
static void hpShiftFlash(uint32_t) {}
static inline uint16_t hpBlend(uint16_t bg, uint16_t fg, uint8_t a5) {
  uint32_t b = ((uint32_t)bg | ((uint32_t)bg << 16)) & 0x07E0F81FUL, f = ((uint32_t)fg | ((uint32_t)fg << 16)) & 0x07E0F81FUL;
  uint32_t r = (((f - b) * a5) >> 5) + b; r &= 0x07E0F81FUL; return (uint16_t)((r & 0xFFFF) | (r >> 16)); }
#include "num_font.h"
static const uint16_t* g_xImg = nullptr;
static void sgCompose(int, int, int, int, uint16_t*);
static void xBgCopy(int x, int y, int w, int h, uint16_t* buf) { if (!g_xImg) { sgCompose(x, y, w, h, buf); return; } for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int px = x + i, py = y + j; buf[j * w + i] = (px < 0 || px >= SCREEN_W || py < 0 || py >= SCREEN_H) ? 0 : pgm_read_word(&g_xImg[py * SCREEN_W + px]); } }
static void xBgShow(const uint16_t* img) { g_xImg = img; memcpy(FB, img, sizeof FB); }
static float g_tripKm = 0, g_dgMax = 0, g_pkRpm = 0, g_pkEct = 0, g_pkMap = 0, g_pkIgn = -99, g_minBat = 99;
static bool g_zScene = false; static void (*g_bgHook)(int, int, int, int, uint16_t*) = nullptr;
static bool hit(int px, int py, int x, int y, int w, int h) { return px >= x && px < x + w && py >= y && py < y + h; }
static void xLeave() {}
#include "bg_r1.h"
#include "r_font.h"
#include "sim_sg_rv.inc"   // = ส่วนระบบตัวเลขของ gauge_pages5.inc (ดูวิธีสร้างด้านบน)
static void dragFmt(uint8_t, char* b, size_t n) { if (n) b[0] = 0; }
static uint16_t dragCol(uint8_t, uint16_t c) { return c; }
#include "gauge_pages7.inc"
static void dump(const char* path) { FILE* f = fopen(path, "wb"); fprintf(f, "P6\n320 240\n255\n"); for (int i = 0; i < 320 * 240; i++) { uint16_t c = FB[i]; fputc(((c >> 11) & 31) * 255 / 31, f); fputc(((c >> 5) & 63) * 255 / 63, f); fputc((c & 31) * 255 / 31, f); } fclose(f); }
int main(int, char** argv) {
  sRpm = 6580; sEot = 92; sBatt = 14.2f; sAfr = 13.1f; sTps = 34; D.injMs = 3.2f; D.speed = 83;
  g_pkRpm = 9850; sgEnter(); dump(argv[1]);
  // วาดเพิ่มทีละส่วนหลายค่า แล้วเทียบกับวาดใหม่ทั้งหน้า
  const float t[][7] = {{11000, 125, 9.8f, 19.9f, 100, 188, 4.25f}, {0, 5, 12.0f, 0, 0, 0, 0}, {8600, 88, 14.2f, 17.0f, 72, 101, 12.5f}, {1400, 61, 12.1f, 11.0f, 3, 7, 1.9f}};
  int bad = 0;
  for (auto& v : t) {
    sRpm = v[0]; sEot = v[1]; sBatt = v[2]; sAfr = v[3]; sTps = v[4]; D.speed = v[5]; D.injMs = v[6]; g_tripKm = v[5];
    sgUpdate(0);
    static uint16_t inc[SCREEN_W * SCREEN_H]; memcpy(inc, FB, sizeof FB);
    sgEnter();
    int n = 0; for (int i = 0; i < SCREEN_W * SCREEN_H; i++) n += inc[i] != FB[i];
    printf("rpm %.0f diff %d\n", v[0], n); bad += n;
  }
  sRpm = 9800; sEot = 118; sAfr = 17.2f; sTps = 72; D.speed = 128; sBatt = 13.9f; g_tripKm = 123.4f; sgEnter();
  dump((std::string(argv[1]) + ".hi").c_str());
  // กลางวัน
  g_themeDay = true; C_TXT = rgb565(17, 20, 26); sRpm = 6580; sEot = 92; sBatt = 14.2f; sAfr = 13.1f; sTps = 34; D.speed = 83; D.injMs = 3.2f; g_tripKm = 0; g_pkRpm = 9850; sgEnter();
  dump((std::string(argv[1]) + ".day").c_str());
  sRpm = 10800; g_pkRpm = 10800; sgUpdate(0); sRpm = 3000; sgUpdate(0);
  { static uint16_t inc[SCREEN_W * SCREEN_H]; memcpy(inc, FB, sizeof FB); sgEnter(); int n = 0; for (int i = 0; i < SCREEN_W * SCREEN_H; i++) n += inc[i] != FB[i]; printf("day diff %d\n", n); bad += n; }
  return bad ? 1 : 0; }
