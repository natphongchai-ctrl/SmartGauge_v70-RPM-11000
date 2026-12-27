#pragma once
#include <Arduino.h>
// กลับหัวหน้าจอ 180° : เปลี่ยนทิศ -> รีสตาร์ท -> เช็คทัช 5 จุด 1 ครั้ง -> บันทึก
void screenRotLoad();                 // เรียกใน setup() ก่อน uiBegin()
bool screenRotFlipped();              // ทิศที่จอใช้อยู่ตอนนี้
bool screenRotPending();              // รอเช็คทัชอยู่
void screenRotRequest(bool flip);     // เปลี่ยนทิศ (รีสตาร์ท)
void screenRotCommit();               // เช็คทัชผ่าน
void screenRotRevert();               // ยกเลิก/หมดเวลา : กลับทิศเดิม (รีสตาร์ท)
