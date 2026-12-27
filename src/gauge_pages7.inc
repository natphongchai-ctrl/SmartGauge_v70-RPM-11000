// ============================================================
//  PAGE R1+ : การ์ด ECT / INJ / BATT / TRIP / A-F ฝั่งซ้าย + หน้าปัดรอบ (แถบ 44 ช่อง 0-11) + กรอบ TPS
//  พื้นหลังและสไปรต์อยู่ใน include/sg_page.h (สร้างด้วย tools/build_sg_page.py)
//  ไฟล์นี้ถูก #include จาก ui.cpp ต่อจาก gauge_pages6.inc (ใช้ระบบตัวเลข rv* ของ gauge_pages5.inc)
//  รอบพีค = g_pkRpm (แตะหน้าปัด = รีเซ็ต) ; มีพื้นกลางวัน/กลางคืน
//  TRIP นับจากความเร็ว (g_tripKm ใน gauge_pages3.inc) ; แตะการ์ด TRIP = รีเซ็ต ; ปิดเครื่องแล้วเริ่มใหม่
// ============================================================
static int sgLit = 0;              // จำนวนช่องรอบที่ติดอยู่
static int sgPtr = -1;             // ตำแหน่ง x ของเข็ม A/F ; -1 = ยังไม่วาด
static int sgPk = -1;               // ช่องรอบพีคบนวง ; -1 = ไม่มี
static int sgWord = -2;            // คำที่แสดง : -1 ไม่มี , 0 RICH 1 IDEAL 2 LEAN

static void sgSprite(const SgSprite& s, const uint8_t* bmp, uint16_t col, int x, int y, int w, int h, uint16_t* buf) {
  const int nb = (s.w + 1) / 2;
  for (int j = max(0, y - s.y); j < s.h && s.y + j < y + h; j++)
    for (int i = max(0, x - s.x); i < s.w && s.x + i < x + w; i++) {
      const uint8_t b = pgm_read_byte(bmp + s.off + j * nb + (i >> 1));
      const uint8_t a = (i & 1) ? (b & 15) : (b >> 4);
      if (!a) continue;
      uint16_t& d = buf[(s.y + j - y) * w + (s.x + i - x)];
      d = a >= 15 ? col : hpBlend(d, col, (uint8_t)((a * 32 + 7) / 15));
    }
}
// พื้นหลังของกรอบ (x,y,w,h) = ภาพ RLE + ช่องรอบที่ติด + คำ A/F + เข็ม A/F  (ตัวเลขสดวาดทับต่อโดย rvDraw)
static void sgCompose(int x, int y, int w, int h, uint16_t* buf) {
  for (int j = 0; j < h; j++) {
    const int py = y + j;
    uint16_t* out = buf + j * w;
    if (py < 0 || py >= SCREEN_H) { memset(out, 0, w * sizeof(uint16_t)); continue; }
    const uint16_t* rle = g_themeDay ? SG_RLED : SG_RLE;
    uint32_t r = (uint32_t)pgm_read_word(g_themeDay ? &SG_ROWD[py] : &SG_ROW[py]) * 2;
    int cx = 0, i = 0;
    while (i < w && cx < SCREEN_W) {
      const int n = pgm_read_word(&rle[r]); const uint16_t c = pgm_read_word(&rle[r + 1]); r += 2;
      cx += n;
      while (i < w && x + i < cx) out[i++] = c;
    }
    while (i < w) out[i++] = 0;
  }
  for (int i = 0; i < sgLit; i++)
    sgSprite(SG_SEG[i], SG_SEG_BMP, pgm_read_word(g_themeDay ? &SG_SEG_COLD[i] : &SG_SEG_COL[i]), x, y, w, h, buf);
  if (sgPk >= sgLit)                                  // ขีดค้างตำแหน่งรอบพีคบนวง 0-11
    sgSprite(SG_SEG[sgPk], SG_SEG_BMP, g_themeDay ? rgb565(17, 20, 26) : 0xFFFF, x, y, w, h, buf);
  if (sgWord >= 0) {
    static const uint16_t WC[3] = {rgb565(31, 160, 255), rgb565(53, 224, 106), rgb565(255, 80, 40)};
    static const uint16_t WD[3] = {rgb565(0, 92, 208), rgb565(0, 130, 48), rgb565(208, 36, 0)};   // กลางวัน : เข้มขึ้น
    sgSprite(SG_WORD[sgWord], SG_WORD_BMP, g_themeDay ? WD[sgWord] : WC[sgWord], x, y, w, h, buf);
  }
  if (sgPtr >= 0)                                     // เข็ม A/F : ขาว 4x15 ขอบดำ
    for (int py = 216; py < 233; py++)
      for (int px = sgPtr - 3; px < sgPtr + 3; px++) {
        if (px < x || px >= x + w || py < y || py >= y + h) continue;
        buf[(py - y) * w + (px - x)] = (px == sgPtr - 3 || px == sgPtr + 2 || py == 216 || py == 232) ? (g_themeDay ? 0xFFFF : 0x0000) : (g_themeDay ? 0x0000 : 0xFFFF);
      }
}
static void sgBlit(int x, int y, int w, int h) {      // วาดกรอบจากพื้นหลังขึ้นจอ (แถบละ 16 แถว)
  if (w <= 0 || h <= 0) return;
  static uint16_t line[SCREEN_W * 4];
  const int step = (SCREEN_W * 4) / w;
  for (int sy = 0; sy < h; sy += step) {
    const int rows = h - sy < step ? h - sy : step;
    sgCompose(x, y + sy, w, rows, line);
    rPush(x, y + sy, w, rows, line);
  }
}

static int sgLitNow() {                               // ช่องที่ i ติดเมื่อรอบเกิน i*250
  const int n = sRpm <= 0 ? 0 : (int)ceilf(sRpm / 250.0f);
  return n > 44 ? 44 : n;
}
static int sgPkNow() {                              // ช่องเดียวกับที่ติดตอนรอบถึงค่าพีค (g_pkRpm ใช้ร่วมกับหน้าอื่น)
  if (g_pkRpm <= 0) return -1;
  const int n = (int)ceilf(g_pkRpm / 250.0f);
  return (n > 44 ? 44 : n) - 1;
}
static int sgPtrNow() {                             // ให้เข็มตรงโซนสี : 10-12.5 (RICH) 12.5-16 (IDEAL) 16-20 (LEAN)
  const float a = rClamp(sAfr, 10.0f, 20.0f);
  const float x = a < 12.5f ? 11.0f + (a - 10.0f) * 36.0f / 2.5f : (a <= 16.0f ? 47.0f + (a - 12.5f) * 36.0f / 3.5f : 83.0f + (a - 16.0f) * 35.0f / 4.0f);
  return (int)lroundf(x);
}
static int sgWordNow() { return sAfr < 1.0f ? -1 : (sAfr < 12.5f ? 0 : (sAfr <= 16.0f ? 1 : 2)); }

static void sgUpdate(uint32_t now) {
  const int lit = sgLitNow();
  if (lit != sgLit) {
    const int a = min(lit, sgLit), b = max(lit, sgLit);
    sgLit = lit;
    for (int i = a; i < b; i++) sgBlit(SG_SEG[i].x, SG_SEG[i].y, SG_SEG[i].w, SG_SEG[i].h);
  }
  const int pk = sgPkNow();
  if (pk != sgPk) {
    const int old = sgPk; sgPk = pk;
    if (old >= 0) sgBlit(SG_SEG[old].x, SG_SEG[old].y, SG_SEG[old].w, SG_SEG[old].h);
    if (pk >= 0) sgBlit(SG_SEG[pk].x, SG_SEG[pk].y, SG_SEG[pk].w, SG_SEG[pk].h);
  }
  const int word = sgWordNow();
  if (word != sgWord) { sgWord = word; sgBlit(76, 197, 46, 16); }
  const int ptr = sgPtrNow();
  if (ptr != sgPtr) {
    const int old = sgPtr; sgPtr = ptr;
    sgBlit(old - 3, 216, 6, 17); sgBlit(ptr - 3, 216, 6, 17);
  }
  rvUpdate();
  hpShiftFlash(now);
}
static void sgEnter() {
  g_xImg = nullptr;                                   // nullptr = xBgCopy ใช้ sgCompose
  g_zScene = false;
  g_bgHook = xBgCopy;
  sgLit = sgLitNow(); sgPtr = sgPtrNow(); sgWord = sgWordNow(); sgPk = sgPkNow();
  sgBlit(0, 0, SCREEN_W, SCREEN_H);
  rvN = 0;
  const uint16_t W = g_themeDay ? rgb565(17, 20, 26) : 0xFFFF;   // สีตัวเลข
  //      ฟอนต์      ax(ขวา/กลาง) baseline จัด  ค่า       ตัวยาวสุด
  rvAdd(SGF_CARD,  89, 41, 2, RK_ECT,  3, W);
  rvAdd(SGF_CARD,  87, 88, 2, RK_INJ1, 4, W);
  rvAdd(SGF_CARD,  94, 135, 2, RK_BAT,  4, W);
  rvAdd(SGF_CARD,  86, 182, 2, RK_TRIP, 4, W);
  rvAdd(SGF_AF,    76, 211, 2, RK_AFR,  4, W);
  rvAdd(SGF_RPM,  225, 83, 1, RK_RPM,  6, W); rv[rvN - 1].trimBot = 2;
  rvAdd(SGF_SPD,  223, 123, 1, RK_SPD, 3, W); rv[rvN - 1].boxPx = 92; rv[rvN - 1].trimBot = 6;
  rvAdd(SGF_TPS,  262, 228, 2, RK_TPS, 3, W);
  rvAdd(SGF_PK,   225, 180, 1, RK_SGPK, 6, W);         // รอบพีค ในช่องว่างระหว่างเลข 0 กับ 11
  rvUpdate(true);
}
static bool sgTap(int x, int y) {
  if (hit(x, y, 4, 144, 110, 43)) g_tripKm = 0;       // แตะการ์ด TRIP = เริ่มนับใหม่
  if (hit(x, y, 140, 8, 170, 180)) g_pkRpm = 0;       // แตะหน้าปัด = รีเซ็ตรอบพีค
  return true;
}
