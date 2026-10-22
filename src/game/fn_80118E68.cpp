#include "port/types.h"
extern "C" F32 lbl_8035FEDC[];
extern "C" void fn_801C9F5C(char*, int, int, float);
extern "C" void fn_80118E68(char* p, int a, unsigned f) { int b = 0; if (f & 1) b = 1; fn_801C9F5C(p + 0x6394, a, b, lbl_8035FEDC[0]); }
