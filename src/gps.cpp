#include "gps.h"
#include "config.h"

// ตัวแปรที่ task เครือข่าย (core 0) อ่าน / loop() (core 1) เขียน : ใช้ volatile ชนิดเล็ก ๆ พอ
static volatile uint32_t g_tAny = 0;     // เวลารับประโยคล่าสุด (ถูกต้อง)
static volatile uint32_t g_tFix = 0;     // เวลารับ RMC ที่มี fix ล่าสุด
static volatile float    g_kmh  = 0;
static volatile uint8_t  g_sats = 0;
static volatile uint32_t g_rmcN = 0;    // จำนวนประโยค RMC ที่ checksum ถูกต้อง (ใช้วัดอัตราอัปเดตจริง)
static volatile float    g_rate = 0;     // อัตราอัปเดตที่วัดได้ (Hz)

static char    g_line[100];
static uint8_t g_n = 0;
static bool    g_over = false;

static int hexv(char c) { return c >= '0' && c <= '9' ? c - '0' : (c >= 'A' && c <= 'F' ? c - 'A' + 10 : (c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1)); }

// แยกฟิลด์ที่คั่นด้วย ',' (แก้ buffer ตรง ๆ) ; คืนจำนวนฟิลด์
static int splitFields(char* s, char** f, int maxf) {
  int n = 0; f[n++] = s;
  for (char* p = s; *p && n < maxf; p++) if (*p == ',') { *p = 0; f[n++] = p + 1; }
  return n;
}

static void parseLine(char* s) {          // s = "$GPRMC,....*CS" (ไม่มี CR/LF)
  if (s[0] != '$') return;
  char* star = strchr(s, '*');
  if (!star || !star[1] || !star[2]) return;
  uint8_t cs = 0; for (char* p = s + 1; p < star; p++) cs ^= (uint8_t)*p;
  int h = hexv(star[1]), l = hexv(star[2]);
  if (h < 0 || l < 0 || cs != (uint8_t)(h * 16 + l)) return;        // checksum ไม่ผ่าน -> ทิ้ง
  *star = 0;
  char* f[16]; int nf = splitFields(s + 1, f, 16);
  if (nf < 1 || strlen(f[0]) < 5) return;
  const char* id = f[0] + 2;                                        // ข้าม talker (GP / GN / GL ...)
  g_tAny = millis() | 1;
  if (!strncmp(id, "RMC", 3) && nf >= 8) {
    g_rmcN++;
    const bool okMode = !(nf > 12 && f[12][0] == 'N');              // ฟิลด์ mode (NMEA 2.3+) : N = ไม่ถูกต้อง
    if (f[2][0] == 'A' && okMode) {                                 // A = ข้อมูลถูกต้อง (มี fix)
      float kn = atof(f[7]), kmh = kn * 1.852f;
      const uint32_t now = millis();
      // ---- กรองความเร็วหลอกตอนจอดนิ่ง ----
      // GPS ที่สัญญาณไม่ดี (ใต้หลังคา/ใกล้ตึก/ดาวน้อย) จะรายงานความเร็วเพี้ยน 3-10 km/h ทั้งที่รถไม่ขยับ
      // จึงใช้ตัวล็อกสถานะ : "จอดนิ่ง" -> แสดง 0 จนกว่าความเร็วจะเกิน GPS_MOVE_ENTER_KMH ต่อเนื่อง >= GPS_MOVE_CONFIRM_MS
      //                      "วิ่งอยู่" -> แสดงค่าจริง จนกว่าความเร็วจะต่ำกว่า GPS_STOP_KMH ต่อเนื่อง >= GPS_STOP_HOLD_MS
      static bool moving = false;
      static uint32_t tAbove = 0, tBelow = 0;
      if (!moving) {
        if (kmh >= GPS_MOVE_ENTER_KMH) {
          if (!tAbove) tAbove = now | 1;
          if ((int32_t)(now - tAbove) >= (int32_t)GPS_MOVE_CONFIRM_MS) { moving = true; tBelow = 0; }
        } else tAbove = 0;
        if (!moving) kmh = 0;
      } else {
        if (kmh < GPS_STOP_KMH) {
          if (!tBelow) tBelow = now | 1;
          if ((int32_t)(now - tBelow) >= (int32_t)GPS_STOP_HOLD_MS) { moving = false; tAbove = 0; kmh = 0; }
        } else tBelow = 0;
        if (kmh < 1.5f) kmh = 0;
      }
      g_kmh = kmh; g_tFix = now | 1;
    } else g_tFix = 0;
  } else if (!strncmp(id, "GGA", 3) && nf >= 8) {
    g_sats = (uint8_t)constrain(atoi(f[7]), 0, 99);
  }
}

// ---------- ตั้งค่าโมดูลผ่าน UBX (ใช้เมื่อต่อสาย PIN_GPS_TX) ----------
static void ubxSend(uint8_t cls, uint8_t id, const uint8_t* pl, uint16_t len) {
  uint8_t hdr[6] = {0xB5, 0x62, cls, id, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t a = 0, b = 0;
  auto ck = [&](uint8_t x) { a += x; b += a; };
  for (int i = 2; i < 6; i++) ck(hdr[i]);
  for (uint16_t i = 0; i < len; i++) ck(pl[i]);
  Serial1.write(hdr, 6);
  if (len) Serial1.write(pl, len);
  Serial1.write(a); Serial1.write(b);
}

// ตั้งอัตราคำนวณตำแหน่ง + ลดประโยค NMEA ให้พอดีกับ 9600 baud
//   RMC ทุกรอบ (ความเร็ว) ; GGA ทุก ๆ 5 รอบ (นับดาว ~1 Hz) ; GSA/GSV/GLL/VTG ปิด
static void gpsConfigure() {
  uint16_t ms = 1000 / constrain(GPS_RATE_HZ, 1, 5);
  uint8_t rate[6] = {(uint8_t)(ms & 0xFF), (uint8_t)(ms >> 8), 0x01, 0x00, 0x01, 0x00};   // UBX-CFG-RATE
  ubxSend(0x06, 0x08, rate, 6);
  const uint8_t msgs[][2] = {{0x00, 0}, {0x01, 0}, {0x02, 0}, {0x03, 0}, {0x04, 1}, {0x05, 0}};
  for (auto& m : msgs) {                                            // UBX-CFG-MSG (รุ่น 3 ไบต์ = พอร์ตปัจจุบัน)
    uint8_t r = m[1];
    if (m[0] == 0x00) r = (uint8_t)constrain(GPS_RATE_HZ, 1, 5);    // GGA ออกทุก N รอบ = ~1 Hz
    uint8_t pl[3] = {0xF0, m[0], r};
    ubxSend(0x06, 0x01, pl, 3);
  }
}

static uint32_t g_tBoot = 0;
static uint8_t  g_cfgSent = 0;

void gpsBegin() {
  Serial1.setRxBufferSize(1024);                                    // กันล้นตอนหน้าจอวาดนาน ๆ
  Serial1.begin(GPS_BAUD, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);      // PIN_GPS_TX = -1 -> รับอย่างเดียว
  g_tBoot = millis();
#if PIN_GPS_TX >= 0
  gpsConfigure(); g_cfgSent = 1;
#endif
}

void gpsLoop() {
#if PIN_GPS_TX >= 0
  // โมดูลอาจบูตช้ากว่า ESP32 : ส่งคำสั่งซ้ำที่ ~1.5 วินาทีและ ~4 วินาที (ไม่บล็อก)
  if (g_cfgSent == 1 && millis() - g_tBoot > 1500) { gpsConfigure(); g_cfgSent = 2; }
  else if (g_cfgSent == 2 && millis() - g_tBoot > 4000) { gpsConfigure(); g_cfgSent = 3; }
#endif
  {                                                                 // วัดอัตราอัปเดตจริง : เก็บตัวอย่างทุก ~1 วินาที แล้วหาค่าเฉลี่ยในช่วง ~3 วินาที (กันค่ากระโดด 4/6)
    static uint32_t tLast = 0, tS[4], nS[4];
    static uint8_t cnt = 0, wp = 0;
    static bool init = false;
    const uint32_t now = millis();
    if (!init) { init = true; tLast = now; tS[0] = now; nS[0] = g_rmcN; cnt = 1; wp = 1; }
    else if (now - tLast >= 1000) {
      tLast = now;
      tS[wp] = now; nS[wp] = g_rmcN; wp = (wp + 1) & 3; if (cnt < 4) cnt++;
      const uint8_t newest = (wp + 3) & 3, oldest = (wp + 4 - cnt) & 3;
      const uint32_t dt = tS[newest] - tS[oldest];
      if (dt) g_rate = (float)(nS[newest] - nS[oldest]) * 1000.0f / (float)dt;
#if GPS_DEBUG
      Serial.printf("[GPS] rate=%.1f Hz  fix=%d  sats=%u\n", g_rate, gpsFix() ? 1 : 0, gpsSats());
#endif
    }
  }
  int guard = 256;
  while (guard-- > 0 && Serial1.available()) {
    char c = (char)Serial1.read();
    if (c == '\n' || c == '\r') {
      if (g_n && !g_over) { g_line[g_n] = 0; parseLine(g_line); }
      g_n = 0; g_over = false;
    } else if (g_n < sizeof g_line - 1) g_line[g_n++] = c;
    else g_over = true;                                             // บรรทัดยาวผิดปกติ -> ทิ้ง
  }
}

static bool fresh(uint32_t t) { return t && (int32_t)(millis() - t) <= 3000; }
bool    gpsSeen()  { return fresh(g_tAny); }
bool    gpsFix()   { return fresh(g_tFix); }
bool    gpsSpeed(float& kmh) { if (!fresh(g_tFix)) return false; kmh = g_kmh; return true; }
uint32_t gpsSpeedStamp() { return fresh(g_tFix) ? g_tFix : 0; }
uint8_t gpsSats()  { return gpsSeen() ? g_sats : 0; }
float   gpsRateHz() { return gpsSeen() ? g_rate : 0; }
