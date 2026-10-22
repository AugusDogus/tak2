#include "port/types.h"
extern "C" char lbl_803C6F28[];
extern "C" S32 lbl_80405C5C;
extern "C" unsigned fn_80190E70(char*);
extern "C" void fn_80190CB4(char*, char*);
extern "C" void fn_8017969C(char* s) { char* b = lbl_803C6F28; unsigned n = fn_80190E70(s); n += fn_80190E70(b); if (n > 0x400) lbl_80405C5C = 1; if (!lbl_80405C5C) fn_80190CB4(b, s); }
