#pragma once
#include <Arduino.h>
#include <SPI.h>

// ============================================================
//  การ์ด SD : เก็บไฟล์ .bin ของแฟลช ECU (อัปโหลดจากมือถือ / ใส่จากคอมพิวเตอร์) แล้วเลือกโหลดเข้าเกจเพื่อแฟลช
//  - ใช้บัส VSPI ร่วมกับทัช : ทุกงาน SD ต้องถือตัวล็อกบัสไว้ (sdBusLock) ; ทัชอ่านผ่าน sdBusTryLock
//  - ไฟล์ที่เลือกแฟลชจะถูกคัดลอกเข้า LittleFS /flash.bin แล้วใช้ลำดับแฟลชเดิมทุกอย่าง (ระหว่างแฟลชไม่แตะ SD)
//  - ไม่มีการ์ด = ทุกฟังก์ชันคืนค่าผิดพลาด เกจทำงานตามปกติ (ยังอัปโหลดตรงเข้าเกจแบบเดิมได้)
// ============================================================
struct SdEntry { char name[64]; char label[64]; uint32_t size; };   // label = ชื่อที่โชว์ (ไทย/UTF-8) เก็บใน /NAMES.TXT ; ว่าง = ใช้ name

void sdBegin();                                  // เรียกใน setup() หลัง uiBegin : ผูกบัสเข้ากับทัช
SPIClass& sdBus();                               // บัส VSPI ที่ทัชใช้ (ส่งให้ XPT2046)
bool sdBusTryLock(uint32_t ms);                  // ทัช : ขอใช้บัส (ms = 0 ไม่รอ)
void sdBusUnlock();

// ---- งานแบบครบในตัว (ล็อก + mount + ทำงาน + unmount + คืนบัสให้ทัช) ----
// err = ข้อความผิดพลาดสั้น ๆ (อังกฤษ ตรงกับตารางแปลในแอป) หรือ nullptr
int  sdList(SdEntry* out, int maxN, uint32_t* totalKB, uint32_t* freeKB, const char** err,   // คืนจำนวนไฟล์ .bin ; < 0 = ผิดพลาด
            const char* dir = nullptr, void (*dirCb)(const char* name, const char* label, void* ctx) = nullptr, void* ctx = nullptr,   // dir = โฟลเดอร์ย่อย (ชั้นเดียว)
            int* total = nullptr);   // total = จำนวนไฟล์ .bin ทั้งหมด (อาจมากกว่า maxN)
bool sdDelete(const char* name, const char** err);
bool sdRename(const char* from, const char* to, char* finalName, size_t cap, const char** err);
bool sdLoadToGauge(const char* name, const char** err);                    // คัดลอกไฟล์ SD -> /flash.bin ในเกจ (แล้ววิเคราะห์ไฟล์)

// ---- อัปโหลดจากมือถือ (หลาย callback ต่อเนื่อง : ถือล็อกไว้จนจบ) ----
bool sdUploadBegin(const char* wantedName, char* finalName, size_t cap, const char** err, const char* dir = nullptr);
bool sdTunerUploadBegin(const char* wantedName, char* finalName, size_t cap, const char** err, const char* dir = nullptr);   // .bin/.xdf -> โฟลเดอร์ /TUNER (ไม่ขึ้นในเมนูแฟลชจาก SD)
// ---- ไฟล์ในโฟลเดอร์ /TUNER : แสดงรายการ / อ่าน / ลบ ----
typedef void (*SdTunerItem)(const char* name, uint32_t size, void* ctx);
typedef bool (*SdTunerChunk)(const uint8_t* p, size_t n, uint32_t total, void* ctx);
bool sdTunerList(SdTunerItem cb, void* ctx, const char** err, const char* dir = nullptr, void (*dirCb)(const char* name, const char* label, void* ctx) = nullptr);
bool sdTunerRead(const char* name, SdTunerChunk cb, void* ctx, const char** err);
bool sdTunerDelete(const char* name, const char** err);
// ---- โฟลเดอร์ (tuner = ใต้ /TUNER) ; ลบได้เฉพาะโฟลเดอร์ว่าง ----
bool sdMakeDir(const char* dir, bool tuner, char* finalName, size_t cap, const char** err, bool reuse = false);   // ชื่อไทย -> โฟลเดอร์ ASCII + ป้ายไทย ; reuse = มีอยู่แล้วใช้ต่อ
bool sdLabelDir(const char* dir, const char* label, bool tuner, const char** err);   // เปลี่ยนชื่อที่แสดง (ไม่ย้ายไฟล์)
bool sdRemoveDir(const char* dir, bool tuner, const char** err, bool all = false);   // all = ลบไฟล์ข้างในด้วย

bool sdUploadWrite(const uint8_t* p, size_t n);
bool sdUploadEnd(bool ok);                       // ปิดไฟล์ ลบถ้าไม่สำเร็จ คืนบัสให้ทัช
void sdUploadWatchdog();                         // เรียกเป็นระยะจาก task เครือข่าย : อัปโหลดเงียบเกิน 8 วิ = ยกเลิก (กันล็อกค้าง ทัชไม่ตอบ)
bool sdUploadActive();
