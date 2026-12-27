#include "sdcard.h"
#include "config.h"
#include "flash.h"
#ifndef SD_HOST_TEST
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <esp_vfs_fat.h>
#include <driver/sdspi_host.h>
#include <driver/spi_common.h>
#include <sdmmc_cmd.h>
#include <ff.h>
#endif
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

// ============================================================
//  SD : บัส VSPI ร่วมกับทัช
//  ทัช (XPT2046) และช่อง SD ของบอร์ดใช้ host SPI เดียวกัน (VSPI) คนละชุดพิน จึงสลับเส้นทางพินทีละงาน :
//    ปกติ              = พินของทัช (25/39/32/33) -> main.cpp อ่านทัชได้ตามเดิม
//    ระหว่างงาน SD     = พินของ SD (18/19/23/5)  -> ถือตัวล็อก ทัชข้ามรอบอ่านไป (ไม่รอ ไม่ค้าง)
//  จบงานทุกครั้งต้องคืนบัสให้ทัช (release) แม้เกิดข้อผิดพลาด
// ============================================================
static SPIClass          g_bus(VSPI);
static SemaphoreHandle_t g_lock = nullptr;

SPIClass& sdBus() { return g_bus; }

static void busToTouch() {
  g_bus.end();                                                   // end() ก่อน begin() เสมอ : ไลบรารี SPI จะไม่ผูกพินใหม่ถ้า begin ซ้ำโดยไม่ end
  g_bus.begin(PIN_TOUCH_CLK, PIN_TOUCH_MISO, PIN_TOUCH_MOSI, PIN_TOUCH_CS);
}

void sdBegin() {
  if (!g_lock) g_lock = xSemaphoreCreateMutex();
  busToTouch();
}
bool sdBusTryLock(uint32_t ms) {
  if (!g_lock) return true;                                      // ยังไม่ได้เริ่ม (ก่อน sdBegin) : ไม่มีใครแย่งบัส
  return xSemaphoreTake(g_lock, pdMS_TO_TICKS(ms)) == pdTRUE;
}
void sdBusUnlock() { if (g_lock) xSemaphoreGive(g_lock); }


// ============================================================
//  ตัวอ่านการ์ด : ใช้ไดรเวอร์ SD-SPI ของ ESP-IDF (esp_vfs_fat_sdspi_mount) แทนไลบรารี SD ของ Arduino
//  เหตุผล : การ์ดบางใบ (เช่น การ์ด 64 MB รุ่นเก่า) เปิดตรวจ CRC ค้างไว้ ไลบรารี Arduino ส่ง CRC ปลอมในคำสั่งอ่านจึงถูกปฏิเสธ
//  ไดรเวอร์ IDF ส่ง CRC ถูกต้องทุกคำสั่ง · ไฟล์ทุกอย่างผ่าน stdio ใต้ /sdcard
// ============================================================
#ifdef SD_HOST_TEST
extern std::string g_root; extern bool g_cardPresent; extern bool g_noLFN;
static const char* sdBase() { return g_root.c_str(); }
static bool sdMountAt(uint32_t) { return g_cardPresent; }
static void sdUnmount() {}
static bool sdSpace(uint64_t* t, uint64_t* f) { *t = 64ull * 1024 * 1024; *f = 61ull * 1024 * 1024; return true; }
#else
static const char* sdBase() { return "/sdcard"; }
static sdmmc_card_t* g_card = nullptr;

// ตรวจเมื่อเมานต์ FAT ล้มเหลว : อ่านเซกเตอร์ตรง ๆ ผ่านไดรเวอร์ IDF แล้วพิมพ์ผล (บัสยังเปิดอยู่ตอนเรียก)
static void sdDiag(const sdmmc_host_t* hostIn, const sdspi_device_config_t* slot) {
  sdmmc_host_t host = *hostIn;
  sdspi_dev_handle_t h;
  if (sdspi_host_init() != ESP_OK) { Serial.println("[SD] diag: host init failed"); return; }
  if (sdspi_host_init_device(slot, &h) != ESP_OK) { Serial.println("[SD] diag: init_device failed"); sdspi_host_deinit(); return; }
  host.slot = h;
  static sdmmc_card_t card;
  esp_err_t r = sdmmc_card_init(&host, &card);
  Serial.printf("[SD] diag: card_init=%s  capacity=%lu sectors  sector_size=%d  ocr=0x%08lX\n", esp_err_to_name(r), (unsigned long)card.csd.capacity, (int)card.csd.sector_size, (unsigned long)card.ocr);
  if (r == ESP_OK) {
    static uint8_t b[512];
    r = sdmmc_read_sectors(&card, b, 0, 1);
    Serial.printf("[SD] diag: read LBA0=%s sig=%02X%02X  part1: type=0x%02X boot=0x%02X start=%lu size=%lu\n", esp_err_to_name(r), b[510], b[511], b[450], b[446],
      (unsigned long)(b[454] | b[455] << 8 | b[456] << 16 | (uint32_t)b[457] << 24), (unsigned long)(b[458] | b[459] << 8 | b[460] << 16 | (uint32_t)b[461] << 24));
    const uint32_t st = (uint32_t)(b[454] | b[455] << 8 | b[456] << 16 | (uint32_t)b[457] << 24);
    if (r == ESP_OK && st > 0) {
      static uint8_t v[512];
      r = sdmmc_read_sectors(&card, v, st, 1);
      char f16[6], f32[6]; memcpy(f16, v + 54, 5); f16[5] = 0; memcpy(f32, v + 82, 5); f32[5] = 0;
      for (char* c : {f16, f32}) for (; *c; c++) if ((uint8_t)*c < 32 || (uint8_t)*c > 126) *c = '.';
      Serial.printf("[SD] diag: read LBA%lu=%s sig=%02X%02X  bytes/sec=%u sec/clu=%u rsvd=%u fats=%u  fat16='%s' fat32='%s'\n", (unsigned long)st, esp_err_to_name(r), v[510], v[511],
        (unsigned)(v[11] | v[12] << 8), (unsigned)v[13], (unsigned)(v[14] | v[15] << 8), (unsigned)v[16], f16, f32);
    }
  }
  sdspi_host_remove_device(h); sdspi_host_deinit();
}
static bool sdMountAt(uint32_t hz) {
#ifdef SD_FORMAT_ONCE
  { static bool once = false; if (!once) { once = true; Serial.println("[SD] build: FORMAT mode ON (will format card if FAT unreadable)"); } }
#else
  { static bool once = false; if (!once) { once = true; Serial.println("[SD] build: normal mode (no format)"); } }
#endif
  g_bus.end();                                                   // คืนวงจร VSPI จากไลบรารี SPI ของ Arduino ให้ไดรเวอร์ IDF
  spi_bus_config_t bus = {};
  bus.mosi_io_num = PIN_SD_MOSI; bus.miso_io_num = PIN_SD_MISO; bus.sclk_io_num = PIN_SD_SCK;
  bus.quadwp_io_num = -1; bus.quadhd_io_num = -1; bus.max_transfer_sz = 4096;
  esp_err_t r = spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_CH_AUTO);
  if (r != ESP_OK) { Serial.printf("[SD] spi_bus_initialize: %s\n", esp_err_to_name(r)); return false; }
  sdmmc_host_t host = SDSPI_HOST_DEFAULT();
  host.slot = SPI3_HOST; host.max_freq_khz = (int)(hz / 1000);
  sdspi_device_config_t slot = SDSPI_DEVICE_CONFIG_DEFAULT();
  slot.gpio_cs = (gpio_num_t)PIN_SD_CS; slot.host_id = SPI3_HOST;
  esp_vfs_fat_mount_config_t mc = {};
#ifdef SD_FORMAT_ONCE
  mc.format_if_mount_failed = true;                              // env cyd_ili_sdformat เท่านั้น : ถ้าอ่าน FAT ไม่ได้ ให้ฟอร์แมตการ์ดใหม่ (ลบข้อมูลทั้งหมดในการ์ด)
#else
  mc.format_if_mount_failed = false;
#endif
  mc.max_files = 4; mc.allocation_unit_size = 0;
  r = esp_vfs_fat_sdspi_mount(sdBase(), &host, &slot, &mc, &g_card);
  if (r != ESP_OK) {
    Serial.printf("[SD] mount %lu Hz: %s (0x%X)\n", (unsigned long)hz, esp_err_to_name(r), (unsigned)r); g_card = nullptr;
    static uint32_t lastDiag = 0; if (hz == SD_HZ && millis() - lastDiag > 3000) { lastDiag = millis(); sdDiag(&host, &slot); }
    spi_bus_free(SPI3_HOST); return false;
  }
  return true;
}
static void sdUnmount() {
  if (g_card) { esp_vfs_fat_sdcard_unmount(sdBase(), g_card); g_card = nullptr; spi_bus_free(SPI3_HOST); }
}
static bool sdSpace(uint64_t* t, uint64_t* f) {
  FATFS* fs = nullptr; DWORD fc = 0;
  if (f_getfree("0:", &fc, &fs) != FR_OK || !fs) return false;
  *t = (uint64_t)(fs->n_fatent - 2) * fs->csize * 512ULL; *f = (uint64_t)fc * fs->csize * 512ULL;
  return true;
}
#endif

// ---------------- เข้า/ออกจากงาน SD ----------------
static bool g_mounted = false;
static bool acquire(uint32_t waitMs, const char** err) {
  if (!g_lock || !sdBusTryLock(waitMs)) { if (err) *err = "SD BUSY"; return false; }
  static const uint32_t SD_FREQS[3] = { SD_HZ, 4000000u, 1000000u };   // ลองช้าลงทีละขั้นก่อนยอมแพ้
  for (int i = 0; i < 3; i++) {
    if (sdMountAt(SD_FREQS[i])) { g_mounted = true; return true; }
  }
  busToTouch(); sdBusUnlock();                                   // ไม่มีการ์ด/อ่านไม่ได้ : คืนบัสให้ทัชทันที
  if (err) *err = "NO SD CARD";
  return false;
}
static void release() {
  if (g_mounted) { sdUnmount(); g_mounted = false; }
  busToTouch();
  sdBusUnlock();
}
struct Guard {
  bool ok;
  Guard(uint32_t waitMs, const char** err) : ok(acquire(waitMs, err)) {}
  ~Guard() { if (ok) release(); }
};

// ---------------- ไฟล์ (stdio ใต้จุดเมานต์) ----------------
static void fullPath(const char* p, char* out, size_t cap) { snprintf(out, cap, "%s%s", sdBase(), p); }   // p ขึ้นต้นด้วย '/'
static bool sdExists(const char* p) { char f[224]; fullPath(p, f, sizeof f); struct stat st; return stat(f, &st) == 0; }
static bool sdRemove(const char* p) { char f[224]; fullPath(p, f, sizeof f); return unlink(f) == 0; }
static bool sdRenameP(const char* a, const char* b) { char fa[224], fb[224]; fullPath(a, fa, sizeof fa); fullPath(b, fb, sizeof fb); return rename(fa, fb) == 0; }
static FILE* sdOpen(const char* p, const char* mode) {
  char f[224]; fullPath(p, f, sizeof f);
#ifdef SD_HOST_TEST
  if (g_noLFN && mode[0] == 'w' && strlen(strrchr(p, '/') + 1) > 12) return nullptr;   // จำลองการ์ดที่ไม่รองรับชื่อยาว
#endif
  return fopen(f, mode);
}

// ---------------- ชื่อไฟล์ ----------------
static bool extBin(const char* n) {
  const size_t L = strlen(n);
  return L > 4 && strcasecmp(n + L - 4, ".bin") == 0;
}
// ---------------- โฟลเดอร์ (ชั้นเดียว) ----------------
constexpr size_t DIR_MAX = 40;
static bool dirOk(const char* d) {
  const size_t L = d ? strlen(d) : 0;
  if (L < 1 || L > DIR_MAX || d[0] == '.') return false;
  for (size_t i = 0; i < L; i++) {
    const uint8_t c = (uint8_t)d[i];
    if (c < 0x20 || c == 0x7F || (c < 0x80 && strchr("/\\:*?\"<>|", c))) return false;
  }
  return true;
}
static void dirKey(const char* d, bool tuner, char* out, size_t cap) { snprintf(out, cap, "%s%s", tuner ? "TUNER/" : "", d); }   // คีย์ป้ายใน /NAMES.TXT
static bool reservedDir(const char* d) { return !strcasecmp(d, "TUNER") || !strcasecmp(d, "System Volume Information"); }
// "โฟลเดอร์/ไฟล์" -> คืนตำแหน่งชื่อไฟล์ ; nullptr = ชื่อโฟลเดอร์ใช้ไม่ได้
static const char* baseOf(const char* n, bool tuner) {
  if (!n) return nullptr;
  const char* s = strchr(n, '/');
  if (!s) return n;
  char d[DIR_MAX + 1];
  if ((size_t)(s - n) > DIR_MAX) return nullptr;
  memcpy(d, n, (size_t)(s - n)); d[s - n] = 0;
  return dirOk(d) && (tuner || !reservedDir(d)) ? s + 1 : nullptr;
}
static bool nameOk(const char* path) {                              // ชื่อที่รับจากแอป : ไม่มีเส้นทาง/อักขระต้องห้าม
  const char* n = baseOf(path, false);
  const size_t L = n ? strlen(n) : 0;
  if (L < 5 || L > 63 || n[0] == '.') return false;
  for (size_t i = 0; i < L; i++) {
    const uint8_t c = (uint8_t)n[i];
    if (c < 0x20 || c == 0x7F || (c < 0x80 && strchr("/\\:*?\"<>|", c))) return false;     // ชื่อ UTF-8 (ไทย) ที่มากับการ์ดเลือก/ลบ/เปลี่ยนชื่อได้
  }
  return extBin(n);
}
// ทำชื่อที่ผู้ใช้ตั้ง/ชื่อไฟล์ในมือถือให้ปลอดภัย : ตัดเส้นทาง, คง + % ฯลฯ เหมือนหน้าจูน (เฉพาะอักขระที่ FAT ห้าม/นอก ASCII เป็น '_'), ลงท้าย .bin, ไม่เกิน 63 ตัว (รวม .bin)
static void sanitize(const char* in, char* out, size_t cap) {
  if (!in) in = "";
  const char* b = in;
  for (const char* p = in; *p; p++) if (*p == '/' || *p == '\\') b = p + 1;
  while (*b == '.' || *b == ' ') b++;                            // ชื่อขึ้นต้นด้วยจุด เกจจะไม่แสดง
  size_t k = 0; bool lastU = false;
  for (const char* p = b; *p && k + 1 < cap && k < 59; p++) {
    const uint8_t c = (uint8_t)*p;
    const bool good = c >= 0x20 && c < 0x7F && !strchr("/\\:*?\"<>|", c);
    if (good) { out[k++] = (char)c; lastU = false; }
    else if (!lastU) { out[k++] = '_'; lastU = true; }
  }
  out[k] = 0;
  if (extBin(out)) k -= 4; else if (k >= 4 && !strcasecmp(out + k - 4, ".bin")) k -= 4;
  if (k == 0) { strlcpy(out, "FLASH", cap); k = 5; }
  out[k] = 0;
  strlcat(out, ".bin", cap);
}
static void pathOf(const char* name, char* out, size_t cap) { snprintf(out, cap, "/%s", name); }   // name = "ไฟล์" หรือ "โฟลเดอร์/ไฟล์"
static void uniqueName(char* name, size_t cap, const char* dir = "") {   // ไม่ทับไฟล์เดิม : ชื่อซ้ำ -> ต่อ -2, -3, ...
  char p[192]; snprintf(p, sizeof p, "%s%s/%s", dir[0] ? "/" : "", dir, name);
  if (!sdExists(p)) return;
  char base[64]; strlcpy(base, name, sizeof base); base[strlen(base) - 4] = 0;
  if (strlen(base) > 55) base[55] = 0;
  for (int i = 2; i < 100; i++) {
    snprintf(name, cap, "%s-%d.bin", base, i); snprintf(p, sizeof p, "%s%s/%s", dir[0] ? "/" : "", dir, name);
    if (!sdExists(p)) return;
  }
}
static void shortName(const char* name, int idx, char* out, size_t cap) {   // ชื่อ 8.3 สำรอง (กรณีการ์ด/ไลบรารีไม่รองรับชื่อยาว)
  char b[9]; size_t k = 0;
  for (const char* p = name; *p && *p != '.' && k < 6; p++) {
    char c = *p; if (c >= 'a' && c <= 'z') c -= 32;
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')) b[k++] = c;
  }
  if (k == 0) { b[0] = 'F'; k = 1; }
  b[k] = 0;
  snprintf(out, cap, "%s~%d.BIN", b, idx);
}



// ---------------- ป้ายชื่อ (ชื่อไทย/UTF-8 ที่แสดง) ----------------
//  ชื่อไฟล์จริงบนการ์ดเป็นอักษรอังกฤษเสมอ (ไลบรารีไฟล์อ่าน/เขียนชื่อไทยไม่ได้แน่นอน) ; ชื่อที่ผู้ใช้ตั้งเป็นไทยเก็บคู่กันใน /NAMES.TXT บรรทัดละ "ชื่อไฟล์<TAB>ป้ายชื่อ"
constexpr size_t LBL_MAX = 6144;
static bool hasHigh(const char* s) { for (; *s; s++) if ((uint8_t)*s >= 0x80) return true; return false; }
static void cleanLabel(const char* in, char* out, size_t cap) {          // ตัดเส้นทาง/อักขระควบคุม/TAB ; ตัดที่ขอบอักขระ UTF-8
  const char* b = in ? in : "";
  for (const char* p = b; *p; p++) if (*p == '/' || *p == '\\') b = p + 1;
  size_t k = 0;
  for (const char* p = b; *p && k + 1 < cap; p++) { const uint8_t c = (uint8_t)*p; if (c < 0x20 || c == 0x7F) continue; out[k++] = (char)c; }
  out[k] = 0;
  if (k >= 4 && !strcasecmp(out + k - 4, ".bin")) { out[k - 4] = 0; k -= 4; }       // ป้ายไม่ต้องมี .bin
  while (k > 0 && out[k - 1] == ' ') out[--k] = 0;
  { size_t i = k; while (i > 0 && ((uint8_t)out[i - 1] & 0xC0) == 0x80) i--;        // ท้ายสตริงถูกตัดกลางอักขระ UTF-8 -> ถอยออกทั้งอักขระ
    if (i > 0) { const uint8_t lead = (uint8_t)out[i - 1]; const size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : lead >= 0xC0 ? 2 : 1;
      if (k - (i - 1) < need) { k = i - 1; out[k] = 0; } } }
}
static char* g_lbl = nullptr; static size_t g_lblN = 0;
static void lblLoad() {                                            // อ่าน /NAMES.TXT ทั้งไฟล์เข้าบัฟเฟอร์ (ไม่มี = ว่าง)
  if (!g_lbl) g_lbl = (char*)malloc(LBL_MAX + 1);
  g_lblN = 0; if (!g_lbl) return;
  FILE* f = sdOpen("/NAMES.TXT", "rb");
  if (f) { g_lblN = fread(g_lbl, 1, LBL_MAX, f); fclose(f); }
  g_lbl[g_lblN] = 0;
}
static bool lblFind(const char* name, char* out, size_t cap) {      // หาป้ายของไฟล์ name (ไม่สนตัวพิมพ์)
  out[0] = 0; if (!g_lbl) return false;
  const size_t nl = strlen(name);
  for (char* p = g_lbl; *p;) {
    char* e = strchr(p, '\n'); const size_t len = e ? (size_t)(e - p) : strlen(p);
    char* tab = (char*)memchr(p, '\t', len);
    if (tab && (size_t)(tab - p) == nl && !strncasecmp(p, name, nl)) {
      size_t ll = len - (size_t)(tab - p) - 1; if (ll && tab[ll] == '\r') ll--;
      if (ll >= cap) ll = cap - 1; memcpy(out, tab + 1, ll); out[ll] = 0; return ll > 0;
    }
    if (!e) break; p = e + 1;
  }
  return false;
}
static bool lblSave(const char* name, const char* label) {         // ตั้ง/ลบ (label ว่าง) ป้ายของไฟล์ แล้วเขียน /NAMES.TXT ใหม่ทั้งไฟล์
  lblLoad(); if (!g_lbl) return false;
  static char out[LBL_MAX + 160]; size_t n = 0; const size_t nl = strlen(name);
  for (char* p = g_lbl; *p;) {
    char* e = strchr(p, '\n'); const size_t len = e ? (size_t)(e - p) : strlen(p);
    char* tab = (char*)memchr(p, '\t', len);
    const bool same = tab && (size_t)(tab - p) == nl && !strncasecmp(p, name, nl);
    if (!same && len > 0 && n + len + 1 < sizeof out) { memcpy(out + n, p, len); n += len; out[n++] = '\n'; }
    if (!e) break; p = e + 1;
  }
  if (label && label[0]) { const int w = snprintf(out + n, sizeof out - n, "%s\t%s\n", name, label); if (w > 0 && n + (size_t)w < sizeof out) n += (size_t)w; }
  if (n == 0) { sdRemove("/NAMES.TXT"); return true; }
  FILE* f = sdOpen("/NAMES.TXT", "wb"); if (!f) return false;
  const bool ok = fwrite(out, 1, n, f) == n; fclose(f); return ok;
}

// ---------------- รายการ / ลบ / เปลี่ยนชื่อ ----------------
int sdList(SdEntry* out, int maxN, uint32_t* totalKB, uint32_t* freeKB, const char** err,
           const char* dir, void (*dirCb)(const char*, const char*, void*), void* ctx, int* total) {
  static const char* e0; if (!err) err = &e0;
  Guard g(4000, err);
  if (!g.ok) return -1;
  uint64_t t = 0, f = 0; const bool okSp = sdSpace(&t, &f);
  if (totalKB) *totalKB = (uint32_t)(t / 1024ULL);
  if (freeKB)  *freeKB = (uint32_t)((okSp ? f : t) / 1024ULL);
  const bool sub = dir && dir[0];
  if (sub && (!dirOk(dir) || reservedDir(dir))) { *err = "BAD NAME"; return -1; }
  char root[192]; snprintf(root, sizeof root, "%s%s%s", sdBase(), sub ? "/" : "", sub ? dir : "");
  DIR* d = opendir(root);
  if (!d) { *err = sub ? "FOLDER NOT FOUND" : "SD READ ERROR"; return -1; }
  lblLoad();
  int n = 0, all = 0;
  while (struct dirent* e = readdir(d)) {
    const char* nm = e->d_name;
    if (nm[0] == '.') continue;
    char p[512]; snprintf(p, sizeof p, "%s/%s", root, nm);
    struct stat st; if (stat(p, &st) != 0) continue;
    if (S_ISDIR(st.st_mode)) { if (!sub && dirCb && dirOk(nm) && !reservedDir(nm)) { char lb[64]; lblFind(nm, lb, sizeof lb); dirCb(nm, lb, ctx); } continue; }
    if (!extBin(nm) || strlen(nm) >= sizeof out[0].name) continue;
    all++;
    // แทรกตามลำดับชื่อ (ไม่สนตัวพิมพ์) : ถ้าเกิน maxN จะเหลือ maxN ชื่อแรกเสมอ ; เวลาของไฟล์บน SD ไม่น่าเชื่อถือ เกจไม่มีนาฬิกา
    int j = n;
    while (j > 0 && strcasecmp(out[j - 1].name, nm) > 0) j--;
    if (j >= maxN) continue;
    const int move = (n < maxN ? n : maxN - 1) - j;
    if (move > 0) memmove(&out[j + 1], &out[j], (size_t)move * sizeof out[0]);
    char rel[192]; snprintf(rel, sizeof rel, "%s%s%.63s", sub ? dir : "", sub ? "/" : "", nm);
    strlcpy(out[j].name, nm, sizeof out[j].name); lblFind(rel, out[j].label, sizeof out[j].label); out[j].size = (uint32_t)st.st_size;
    if (n < maxN) n++;
  }
  closedir(d);
  if (total) *total = all;
  return n;
}

bool sdDelete(const char* name, const char** err) {
  static const char* e0; if (!err) err = &e0;
  if (!nameOk(name)) { *err = "BAD NAME"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[192]; pathOf(name, p, sizeof p);
  if (!sdExists(p)) { *err = "FILE NOT FOUND"; return false; }
  if (!sdRemove(p)) { *err = "DELETE FAILED"; return false; }
  lblSave(name, "");
  return true;
}

bool sdRename(const char* from, const char* to, char* finalName, size_t cap, const char** err) {
  static const char* e0; if (!err) err = &e0;
  const bool thai = hasHigh(to);                                  // ชื่อใหม่มีไทย/UTF-8 -> ไฟล์จริงใช้ชื่อ ASCII + เก็บชื่อไทยเป็นป้ายใน /NAMES.TXT
  char nn[64]; sanitize(to, nn, sizeof nn);
  if (!nameOk(from) || !nameOk(nn)) { *err = "BAD NAME"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char a[192], b[192]; pathOf(from, a, sizeof a);
  const char* base = baseOf(from, false);
  char dir[DIR_MAX + 1] = ""; if (base != from) { memcpy(dir, from, (size_t)(base - from - 1)); dir[base - from - 1] = 0; }
  char rel[192]; auto join = [&]() { snprintf(rel, sizeof rel, "%s%s%s", dir, dir[0] ? "/" : "", nn); pathOf(rel, b, sizeof b); };
  if (!sdExists(a)) { *err = "FILE NOT FOUND"; return false; }
  join();
  if (thai && strcmp(a, b) != 0 && sdExists(b)) { uniqueName(nn, sizeof nn, dir); join(); }   // ชื่อไทยล้วนกลายเป็น "_" ซ้ำกันได้ -> ต่อเลขให้
  if (strcmp(a, b) != 0 && sdExists(b)) { *err = "NAME ALREADY EXISTS"; return false; }
  if (strcmp(a, b) != 0 && !sdRenameP(a, b)) { *err = "RENAME FAILED"; return false; }
  lblSave(from, "");
  if (thai) { char lb[64]; cleanLabel(to, lb, sizeof lb); lblSave(rel, lb); }
  if (finalName && cap) strlcpy(finalName, nn, cap);
  return true;
}

// ---------------- เลือกไฟล์ -> คัดลอกเข้าเกจ ----------------
bool sdLoadToGauge(const char* name, const char** err) {
  static const char* e0; if (!err) err = &e0;
  if (!nameOk(name)) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[192]; pathOf(name, p, sizeof p);
  FILE* f = sdOpen(p, "rb");
  if (!f) { *err = "FILE NOT FOUND"; return false; }
  fseek(f, 0, SEEK_END); const long sz = ftell(f); fseek(f, 0, SEEK_SET);
  const uint32_t size = sz < 0 ? 0 : (uint32_t)sz;
  if (size == 0) { fclose(f); *err = "EMPTY FILE"; return false; }
  if (size > SD_FILE_MAX) { fclose(f); *err = "FILE TOO BIG (>512KB)"; return false; }
  if (!flashFileBegin()) { fclose(f); *err = "GAUGE STORAGE ERROR"; return false; }
  uint8_t buf[512]; uint32_t left = size; bool good = true;
  while (left && good) {
    const size_t want = left < sizeof buf ? left : sizeof buf;
    const size_t got = fread(buf, 1, want, f);
    if (got == 0) { good = false; break; }
    good = flashFileWrite(buf, got);
    left -= (uint32_t)got;
  }
  fclose(f);
  good = flashFileEnd(good) && good;                             // flashFileEnd วิเคราะห์ไฟล์ (บล็อก/เช็คซัม) ให้เอง
  if (!good) { *err = "COPY TO GAUGE FAILED"; return false; }
  FlashStatus st; flashGet(st);
  if (!st.loaded) { *err = "BAD FILE (NOT AN ECU ROM?)"; return false; }
  return true;
}

// ---------------- อัปโหลดจากมือถือ ----------------
static FILE*    g_upF = nullptr;
static bool     g_upOpen = false;
static uint32_t g_upN = 0, g_upT = 0;
static char     g_upPath[192];
static char     g_upLabel[64];                                   // ชื่อไทยเดิมของไฟล์ที่อัปโหลด (ว่าง = ไม่มี)

bool sdUploadActive() { return g_upOpen; }

// สร้างโฟลเดอร์ปลายทาง (ถ้ายังไม่มี) ; ต้องถือบัสอยู่แล้ว
static bool ensureDir(const char* path) { char f[224]; fullPath(path, f, sizeof f); mkdir(f, 0775); struct stat st; return stat(f, &st) == 0 && S_ISDIR(st.st_mode); }

bool sdUploadBegin(const char* wantedName, char* finalName, size_t cap, const char** err, const char* dir) {
  static const char* e0; if (!err) err = &e0;
  if (g_upOpen) sdUploadEnd(false);
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  if (!acquire(1500, err)) return false;
  if (!dir) dir = "";
  if (dir[0] && (!dirOk(dir) || reservedDir(dir))) { release(); *err = "BAD NAME"; return false; }
  char pre[DIR_MAX + 3] = ""; if (dir[0]) snprintf(pre, sizeof pre, "/%s", dir);
  if (dir[0] && !ensureDir(pre)) { release(); *err = "CANNOT CREATE FOLDER"; return false; }
  char nm[64]; sanitize(wantedName, nm, sizeof nm);
  uniqueName(nm, sizeof nm, dir);
  g_upLabel[0] = 0; if (hasHigh(wantedName)) cleanLabel(wantedName, g_upLabel, sizeof g_upLabel);
  snprintf(g_upPath, sizeof g_upPath, "%s/%s", pre, nm);
  g_upF = sdOpen(g_upPath, "wb");
  if (!g_upF) {                                                  // ชื่อยาวสร้างไม่ได้ (การ์ด/ไลบรารีไม่รองรับชื่อยาว) -> ลองชื่อ 8.3
    char sn[16]; bool made = false;
    for (int i = 1; i < 10 && !made; i++) {
      shortName(nm, i, sn, sizeof sn); snprintf(g_upPath, sizeof g_upPath, "%s/%s", pre, sn);
      if (sdExists(g_upPath)) continue;
      g_upF = sdOpen(g_upPath, "wb");
      if (g_upF) { strlcpy(nm, sn, sizeof nm); made = true; }
    }
  }
  if (!g_upF) { release(); *err = "CANNOT CREATE FILE"; return false; }
  g_upOpen = true; g_upN = 0; g_upT = millis();
  if (finalName && cap) strlcpy(finalName, nm, cap);
  return true;
}

// ชื่อไฟล์ของแอปจูน : คงให้เหมือนต้นฉบับ (เก็บ + % ช่องว่าง ฯลฯ) ; แทนด้วย '_' เฉพาะอักขระที่การ์ด FAT ห้าม และอักขระนอก ASCII
static void tunerStem(const char* in, char* out, size_t cap) {
  const char* b = in;
  for (const char* p = in; *p; p++) if (*p == '/' || *p == '\\') b = p + 1;
  while (*b == '.' || *b == ' ') b++;
  size_t k = 0; bool lastU = false;
  for (const char* p = b; *p && k + 1 < cap && k < 80; p++) {
    const uint8_t c = (uint8_t)*p;
    const bool good = c >= 0x20 && c < 0x7F && !strchr("/\\:*?\"<>|", c);
    if (good) { out[k++] = (char)c; lastU = false; }
    else if (!lastU) { out[k++] = '_'; lastU = true; }
  }
  out[k] = 0;
  if (k == 0) strlcpy(out, "FILE", cap);
}

// ไฟล์ของแอปจูน : เก็บใน /TUNER แยกจากชั้นนอกสุดที่เมนูแฟลชอ่าน ; ไม่แตะ /NAMES.TXT ; ชื่อซ้ำต่อ -2, -3 ไม่ทับของเดิม
bool sdTunerUploadBegin(const char* wantedName, char* finalName, size_t cap, const char** err, const char* sub) {
  static const char* e0; if (!err) err = &e0;
  if (g_upOpen) sdUploadEnd(false);
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  if (!sub) sub = "";
  if (sub[0] && !dirOk(sub)) { *err = "BAD NAME"; return false; }
  const char* in = wantedName ? wantedName : "";
  const size_t L = strlen(in);
  const char* ext = L > 4 && !strcasecmp(in + L - 4, ".xdf") ? ".xdf" : L > 4 && extBin(in) ? ".bin" : nullptr;
  if (!ext) { *err = "BAD NAME"; return false; }
  char stem[128]; strlcpy(stem, in, sizeof stem);
  if (L < sizeof stem) stem[L - 4] = 0;
  char base[96]; tunerStem(stem, base, sizeof base);
  if (!acquire(1500, err)) return false;
  ensureDir("/TUNER");
  char rel[64]; snprintf(rel, sizeof rel, "/TUNER%s%s", sub[0] ? "/" : "", sub);
  if (!ensureDir(rel)) { release(); *err = "CANNOT CREATE FOLDER"; return false; }
  char nm[96] = ""; g_upF = nullptr;
  for (int pass = 0; pass < 2 && !g_upF; pass++) {               // รอบ 0 ชื่อยาว ; รอบ 1 ชื่อ 8.3 (การ์ดที่ไม่รองรับชื่อยาว)
    for (int i = 1; i < 100; i++) {
      if (pass) { char sn[16]; shortName(base, i % 10, sn, sizeof sn); sn[strlen(sn) - 4] = 0; snprintf(nm, sizeof nm, "%s%s", sn, ext); }
      else if (i == 1) snprintf(nm, sizeof nm, "%s%s", base, ext);
      else snprintf(nm, sizeof nm, "%s-%d%s", base, i, ext);
      snprintf(g_upPath, sizeof g_upPath, "%s/%s", rel, nm);
      if (sdExists(g_upPath)) continue;
      g_upF = sdOpen(g_upPath, "wb");
      break;
    }
  }
  if (!g_upF) { release(); *err = "CANNOT CREATE FILE"; return false; }
  g_upLabel[0] = 0;
  g_upOpen = true; g_upN = 0; g_upT = millis();
  if (finalName && cap) strlcpy(finalName, nm, cap);
  return true;
}

// ชื่อไฟล์ใน /TUNER ที่รับจากแอป : .bin หรือ .xdf ไม่มีเส้นทาง/อักขระต้องห้าม
static bool tunerName(const char* path) {
  const char* n = baseOf(path, true);
  const size_t L = n ? strlen(n) : 0;
  if (L < 5 || L > 90 || n[0] == '.') return false;
  for (size_t i = 0; i < L; i++) {
    const uint8_t c = (uint8_t)n[i];
    if (c < 0x20 || c == 0x7F || (c < 0x80 && strchr("/\\:*?\"<>|", c))) return false;
  }
  return extBin(n) || !strcasecmp(n + L - 4, ".xdf");
}

bool sdTunerList(SdTunerItem cb, void* ctx, const char** err, const char* sub, void (*dirCb)(const char*, const char*, void*)) {
  static const char* e0; if (!err) err = &e0;
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  if (!sub) sub = "";
  if (sub[0] && !dirOk(sub)) { *err = "BAD NAME"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char rel[64]; snprintf(rel, sizeof rel, "/TUNER%s%s", sub[0] ? "/" : "", sub);
  char dir[224]; fullPath(rel, dir, sizeof dir);
  DIR* d = opendir(dir);
  if (!d) { if (!sub[0]) return true; *err = "FOLDER NOT FOUND"; return false; }
  lblLoad();   // ยังไม่มีโฟลเดอร์ = ยังไม่มีไฟล์
  while (struct dirent* e = readdir(d)) {
    if (e->d_name[0] == '.') continue;
    char p[512]; snprintf(p, sizeof p, "%s/%s", dir, e->d_name);
    struct stat st; if (stat(p, &st) != 0) continue;
    if (S_ISDIR(st.st_mode)) {
      if (!sub[0] && dirCb && dirOk(e->d_name)) { char key[64], lb[64]; dirKey(e->d_name, true, key, sizeof key); lblFind(key, lb, sizeof lb); dirCb(e->d_name, lb, ctx); }
      continue;
    }
    if (!tunerName(e->d_name)) continue;
    cb(e->d_name, (uint32_t)st.st_size, ctx);
  }
  closedir(d);
  return true;
}

bool sdTunerRead(const char* name, SdTunerChunk cb, void* ctx, const char** err) {
  static const char* e0; if (!err) err = &e0;
  if (!tunerName(name)) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[192]; snprintf(p, sizeof p, "/TUNER/%s", name);
  FILE* f = sdOpen(p, "rb");
  if (!f) { *err = "FILE NOT FOUND"; return false; }
  fseek(f, 0, SEEK_END); const long sz = ftell(f); fseek(f, 0, SEEK_SET);
  if (sz <= 0 || (uint32_t)sz > SD_FILE_MAX) { fclose(f); *err = "BAD FILE SIZE"; return false; }
  uint8_t buf[512]; uint32_t left = (uint32_t)sz; bool good = true;
  while (left && good) {
    const size_t got = fread(buf, 1, left < sizeof buf ? left : sizeof buf, f);
    if (got == 0) { *err = "SD READ ERROR"; good = false; break; }
    good = cb(buf, got, (uint32_t)sz, ctx);
    left -= (uint32_t)got;
  }
  fclose(f);
  return good;
}

bool sdTunerDelete(const char* name, const char** err) {
  static const char* e0; if (!err) err = &e0;
  if (!tunerName(name)) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[192]; snprintf(p, sizeof p, "/TUNER/%s", name);
  if (!sdExists(p)) { *err = "FILE NOT FOUND"; return false; }
  if (!sdRemove(p)) { *err = "DELETE FAILED"; return false; }
  return true;
}

// ---------------- สร้าง / ลบโฟลเดอร์ ----------------
static void dirLabel(const char* in, char* out, size_t cap) {      // ชื่อที่โชว์ : ตัดอักขระที่ทำให้ JSON/เส้นทางพัง
  char t[128]; size_t k = 0;
  for (const char* p = in ? in : ""; *p && k + 1 < sizeof t; p++) if (!strchr("/\\\"", *p)) t[k++] = *p;
  t[k] = 0; cleanLabel(t, out, cap);
}
bool sdMakeDir(const char* dir, bool tuner, char* finalName, size_t cap, const char** err, bool reuse) {
  static const char* e0; if (!err) err = &e0;
  char label[64]; dirLabel(dir, label, sizeof label);
  if (!label[0] || label[0] == '.') { *err = "BAD NAME"; return false; }
  const bool thai = hasHigh(label);                              // ไลบรารีไฟล์อ่าน/เขียนชื่อไทยได้ไม่แน่นอน -> โฟลเดอร์จริงใช้ ASCII + ป้ายไทย
  char stem[96]; tunerStem(label, stem, sizeof stem);
  if (strlen(stem) > DIR_MAX - 3) stem[DIR_MAX - 3] = 0;
  size_t k = strlen(stem); while (k > 0 && (stem[k - 1] == ' ' || stem[k - 1] == '.')) stem[--k] = 0;   // FAT ตัดท้ายทิ้งเอง
  if (!dirOk(stem)) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  if (tuner) ensureDir("/TUNER");
  lblLoad();
  char nm[DIR_MAX + 1], p[64], key[64], old[64];
  for (int i = 1; i < 100; i++) {
    if (i == 1) strlcpy(nm, stem, sizeof nm); else snprintf(nm, sizeof nm, "%.37s-%d", stem, i);
    if (!tuner && reservedDir(nm)) continue;
    snprintf(p, sizeof p, "%s/%s", tuner ? "/TUNER" : "", nm); dirKey(nm, tuner, key, sizeof key);
    if (!sdExists(p)) {
      if (!ensureDir(p)) { *err = "CANNOT CREATE FOLDER"; return false; }
      if (thai) lblSave(key, label);
      if (finalName && cap) strlcpy(finalName, nm, cap);
      return true;
    }
    lblFind(key, old, sizeof old);
    if (reuse && (thai ? !strcmp(old, label) : true)) { if (finalName && cap) strlcpy(finalName, nm, cap); return true; }
    if (!thai) { *err = "NAME ALREADY EXISTS"; return false; }
  }
  *err = "CANNOT CREATE FOLDER"; return false;
}
bool sdLabelDir(const char* dir, const char* label, bool tuner, const char** err) {
  static const char* e0; if (!err) err = &e0;
  if (!dirOk(dir) || (!tuner && reservedDir(dir))) { *err = "BAD NAME"; return false; }
  char lb[64]; dirLabel(label, lb, sizeof lb);
  if (!lb[0]) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[64], key[64]; snprintf(p, sizeof p, "%s/%s", tuner ? "/TUNER" : "", dir); dirKey(dir, tuner, key, sizeof key);
  if (!sdExists(p)) { *err = "FOLDER NOT FOUND"; return false; }
  if (!lblSave(key, strcmp(lb, dir) ? lb : "")) { *err = "RENAME FAILED"; return false; }
  return true;
}
bool sdRemoveDir(const char* dir, bool tuner, const char** err, bool all) {
  static const char* e0; if (!err) err = &e0;
  if (!dirOk(dir) || (!tuner && reservedDir(dir))) { *err = "BAD NAME"; return false; }
  if (flashActive()) { *err = "BUSY (FLASHING ECU)"; return false; }
  Guard g(4000, err);
  if (!g.ok) return false;
  char p[64], key[64]; snprintf(p, sizeof p, "%s/%s", tuner ? "/TUNER" : "", dir); dirKey(dir, tuner, key, sizeof key);
  char f[224]; fullPath(p, f, sizeof f);
  if (!sdExists(p)) { *err = "FOLDER NOT FOUND"; return false; }
  for (int i = 0; all && i < 500; i++) {                         // ลบทีละไฟล์ (เปิดรายการใหม่ทุกรอบ) ; โฟลเดอร์ย่อยไม่ลบ
    DIR* d = opendir(f); if (!d) break;
    char victim[512] = "", rel[384] = "", lk[400];
    while (struct dirent* e = readdir(d)) {
      snprintf(victim, sizeof victim, "%s/%s", f, e->d_name); struct stat st;
      if (stat(victim, &st) == 0 && !S_ISDIR(st.st_mode)) { snprintf(rel, sizeof rel, "%s/%s", p, e->d_name); break; }
    }
    closedir(d);
    if (!rel[0]) break;
    if (!sdRemove(rel)) { *err = "DELETE FAILED"; return false; }
    snprintf(lk, sizeof lk, "%s", rel + 1); lblSave(lk, "");
  }
  if (rmdir(f) != 0) { *err = "FOLDER NOT EMPTY"; return false; }
  lblSave(key, "");
  return true;
}

bool sdUploadWrite(const uint8_t* p, size_t n) {
  if (!g_upOpen) return false;
  if ((uint32_t)(g_upN + n) > SD_FILE_MAX) return false;
  if (fwrite(p, 1, n, g_upF) != n) return false;
  g_upN += (uint32_t)n; g_upT = millis();
  return true;
}

bool sdUploadEnd(bool ok) {
  if (!g_upOpen) return false;
  const bool closed = fclose(g_upF) == 0;                        // fclose ดันข้อมูลที่ค้างลงการ์ด ; ล้มเหลว = ไฟล์ไม่สมบูรณ์
  g_upF = nullptr;
  const bool good = ok && closed && g_upN > 0;
  if (!good) sdRemove(g_upPath);
  else if (g_upLabel[0]) lblSave(g_upPath + 1, g_upLabel);
  g_upOpen = false; g_upN = 0;
  release();
  return good;
}

void sdUploadWatchdog() {
  if (g_upOpen && (int32_t)(millis() - g_upT) > 8000) sdUploadEnd(false);
}
