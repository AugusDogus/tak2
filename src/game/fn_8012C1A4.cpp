#include "port/types.h"
extern "C" char lbl_8035FAA4[];
extern "C" int fn_8010F17C(char*);
extern "C" int fn_802ABEEC(char*, int);
extern "C" int fn_8011515C(char*, char*, int);
extern "C" void fn_8012E60C(char*);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8012C1A4(char* p) { if (!fn_8010F17C(PORT_F(GP(char), p, 0))) return; short s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (s == 0x4100 || s == 0x4400) return; fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 1); if (fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035FAA4, 1)) return; fn_8012E60C(p); fn_801187FC(PORT_F(GP(char), p, 0), 0x400, 0, 1, 1, 1); }
