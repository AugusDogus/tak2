#include "port/types.h"
extern "C" char lbl_803C6F28[];
extern "C" S32 lbl_80405C5C;
extern "C" unsigned strlen(char*);
extern "C" int strcat(char*, char*);
extern "C" void fn_8017969C(char* s) { char* b = lbl_803C6F28; unsigned n = strlen(s); n += strlen(b); if (n > 0x400) lbl_80405C5C = 1; if (!lbl_80405C5C) strcat(b, s); }
