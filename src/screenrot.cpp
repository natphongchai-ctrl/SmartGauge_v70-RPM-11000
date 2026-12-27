#include "screenrot.h"
#include "config.h"
#include <Preferences.h>
static bool s_cur = (SCREEN_ROTATION == 3);
static int  s_pend = -1;              // -1 = ไม่มี, 0/1 = ทิศที่รอเช็คทัช

static void store() {
  Preferences p;
  if (!p.begin("rot", false)) return;
  p.putBool("cur", s_cur); p.putChar("pend", (int8_t)s_pend); p.end();
}
void screenRotLoad() {
  Preferences p;
  if (!p.begin("rot", true)) return;
  s_cur = p.getBool("cur", s_cur); s_pend = p.getChar("pend", -1); p.end();
}
bool screenRotPending() { return s_pend >= 0; }
bool screenRotFlipped() { return s_pend >= 0 ? s_pend == 1 : s_cur; }
void screenRotRequest(bool flip) {
  if (screenRotPending() || flip == s_cur) return;
  s_pend = flip ? 1 : 0; store(); delay(100); ESP.restart();
}
void screenRotCommit() { if (s_pend < 0) return; s_cur = s_pend == 1; s_pend = -1; store(); }
void screenRotRevert() { if (s_pend < 0) return; s_pend = -1; store(); delay(100); ESP.restart(); }
