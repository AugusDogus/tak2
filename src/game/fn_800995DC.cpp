#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" F32 lbl_80358748[];
extern "C" void ts_Advance(char*, int, int);
extern "C" void fn_800995DC(char* p) { ts_Advance(p + 0x1c, 3, (U16)(int)(lbl_803D5278[0] * lbl_80358748[0])); }
