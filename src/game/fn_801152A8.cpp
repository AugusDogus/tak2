#include "port/types.h"
extern "C" char lbl_8035FA94[];
extern "C" int fn_80115264(char*);
extern "C" int fn_8011515C(char*, char*, int);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0xf4)) r = false; return r; }
extern "C" int fn_801152A8(char* p) { if (!fn_80115264(p) || !On(PORT_F(GP(char), p, 0x80))) return 0; return fn_8011515C(p, lbl_8035FA94, 1); }
