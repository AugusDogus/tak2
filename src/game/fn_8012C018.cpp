#include "port/types.h"
extern "C" char lbl_8035FAB0[];
extern "C" char lbl_8035FAA4[];
extern "C" int fn_80119C38(char*, int);
extern "C" int fn_802ABEEC(char*, int);
extern "C" int fn_8011515C(char*, char*, int);
extern "C" int fn_8010F17C(char*);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_8012C1A4(char*);
extern "C" void fn_8012C018(char* p) { if (fn_80119C38(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x330), 9)) return; S16 k = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (k == 0x4301) return; if (k == 0x4305) return; if (!fn_8010F17C(PORT_F(GP(char), p, 0))) return; int a = fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035FAB0, 1); int b = fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035FAA4, 1); if (a) return; if (b) return; fn_801150F4(PORT_F(GP(char), p, 0), lbl_8035FAB0, 1, 1); fn_8012C1A4(p); }
