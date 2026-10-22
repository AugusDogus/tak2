#include "port/types.h"
extern "C" GP(char) lbl_80405788;
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_8026063C(char*, int);
extern "C" void fn_80097934(char* p, int i) { int f = fn_802AB650(p, i) != 0; fn_8026063C(lbl_80405788, f); }
