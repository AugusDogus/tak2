#include "port/types.h"
extern "C" char lbl_803640B8[];
extern "C" int fn_801C0BA4(char*, int, int, float, float);   // x, y (f1/f2) pass through from our caller (protoscan PASS, 2026-10-07)
extern "C" int fn_80151430(char* p, float x, float y) { return fn_801C0BA4(lbl_803640B8, PORT_F(S32, p, 0), 0, x, y); }
