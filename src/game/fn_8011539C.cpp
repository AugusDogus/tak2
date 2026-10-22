#include "port/types.h"
extern "C" char lbl_8035FAA4[];
extern "C" char lbl_8035FAB0[];
extern "C" int fn_80115264(char*);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_801161BC(char*, int);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0xf4)) r = false; return r; }
extern "C" void fn_8011539C(char* p) { if (!fn_80115264(p) || !On(PORT_F(GP(char), p, 0x80))) return; fn_801150F4(p, lbl_8035FAA4, 0, 1); fn_801150F4(p, lbl_8035FAB0, 0, 1); if (PORT_F(S32, p, 0x6368)) { fn_801161BC(p, 0); PORT_F(S32, p, 0x6368) = 0; } }
