#include "port/types.h"
extern "C" char lbl_8036A348[];
extern "C" S32 lbl_80358730[];
extern "C" char lbl_80358740[];
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA3F4(char*);
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" int fn_8018E650(char*, const char*, ...);
extern "C" int fn_801D5974(char*, char*, int);
extern "C" void fn_801D59D4(char*);
extern "C" void fn_801CA53C(char*, char*, int);
extern "C" char* fn_800994A0(char* p, int n) { char* t = p + 0x1c; fn_801CA3F4(p); PORT_F(GP(char), p, 0x18) = lbl_8036A348; Memset(t, 0, 0x1cc); __builtin_memcpy((S32*)(p + 0xec), lbl_80358730, 13); char buf[256]; fn_8018E650(buf, lbl_80358740, n); if (fn_801D5974(t, buf, 0)) { fn_801D59D4(t); fn_801CA53C(lbl_803D5340, p, 0x80000); } return p; }
