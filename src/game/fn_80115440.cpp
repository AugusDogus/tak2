#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" int fn_801152A8(char*);
extern "C" int fn_8011551C(char*);
extern "C" void fn_8023BD50(char*, int, int);
extern "C" int fn_80115264(char*);
extern "C" char* fn_8023B9D0(char*, int);
extern "C" void fn_802AE24C(char*);
extern "C" void fn_80115440(char* p, int k, int f) { int r = fn_801152A8(p); int idx; switch (k) { case 3: if (!f && r) f = 1; idx = fn_8011551C(p); break; case 0x24: idx = PORT_F(U8, p, 0x6325); break; case 0x54: idx = PORT_F(S32, lbl_80404EDC, 0x54b8) == 1 ? (int)PORT_F(U8, p, 0x6326) : 0xff; break; default: idx = 0xff; break; } if (idx != 0xff) { fn_8023BD50(p, idx, f); if (fn_80115264(p)) fn_802AE24C(fn_8023B9D0(p, idx)); } }
