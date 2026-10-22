#include "port/types.h"
extern "C" F32 lbl_8035B604[];
extern "C" void fn_800AF930(char*, int);
extern "C" void fn_800AE500(char*);
extern "C" void fn_800AE4B4(char* p, int x) { char* q = p + 0x410; if (PORT_F(F32, q, 0x60) == lbl_8035B604[0]) { fn_800AF930(q, x); fn_800AE500(p); } }
