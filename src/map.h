#pragma once
#include <Arduino.h>
#include "ecu.h"

// ============================================================
//  AFR / INJ / IGT map recorder   (NAT ssk Remap)
//  กริด:  RPM 1200-12000 ทุก 100 rpm  x  TPS 2 ชุดตามตระกูล ECU
//  ECU K03 (25 จุด) / รุ่นอื่น (29 จุด) ; ค่าจริงจาก ECU จะถูกปัดเข้าจุดที่ใกล้ที่สุด
//  1 ช่อง = ค่าเฉลี่ยเคลื่อนที่ของ AFR / INJ / IGT + จำนวนตัวอย่าง
// ============================================================
constexpr int MAP_RPM_MIN  = 1200;
constexpr int MAP_RPM_MAX  = 12000;
constexpr int MAP_RPM_STEP = 100;
constexpr int MAP_ROWS     = (MAP_RPM_MAX - MAP_RPM_MIN) / MAP_RPM_STEP + 1;   // 109
constexpr int MAP_COLS     = 29;                                               // จำนวนคอลัมน์มากสุด (ใช้จองหน่วยความจำ)
int   mapCols();                           // จำนวนจุด TPS ของตารางที่ใช้อยู่
float mapTps(int col);                     // ค่าองศา TPS ของคอลัมน์
void  mapSetAxis(bool k03);                // สลับตาราง TPS (ข้อมูลบันทึกเก็บแยกไฟล์ ไม่ปนกัน)
constexpr int MAP_AVG_WINDOW = 16;     // ช่องที่มีตัวอย่างเกินนี้จะเฉลี่ยแบบถ่วงน้ำหนักล่าสุด 1/16

struct MapAgg { uint16_t cnt = 0; float v[3] = {0, 0, 0}; };   // v: AFR, INJ ms, IGT deg

bool     mapBegin();                       // จองหน่วยความจำ + โหลดไฟล์ที่เคยบันทึก
bool     mapReady();
bool     mapRecord(const EcuData& d);      // true = ตัวอย่างนี้ถูกบันทึกลงช่อง
bool     mapSave();                        // เขียนลง flash (LittleFS)
bool     mapLoad();
void     mapClear(bool removeFile);
uint32_t mapPoints();                      // จำนวนตัวอย่างทั้งหมด
uint32_t mapCells();                       // จำนวนช่องที่มีข้อมูล
int      mapLastRow();
int      mapLastCol();
uint32_t mapRecSeq();                      // เพิ่มทุกครั้งที่บันทึกสำเร็จ
void     mapAggregate(int r0, int r1, int c0, int c1, MapAgg& out);
int      mapRowOfRpm(float rpm);           // -1 ถ้านอกช่วง
int      mapColOfTps(float tpsPct);
void     mapDumpCsv(Print& p);             // ส่งเฉพาะช่องที่มีข้อมูลออก Serial เป็น CSV
