#include "port/types.h"
extern "C" F32 lbl_8035B774[];
extern "C" void fn_8023AF58(char*, float);
extern "C" void fn_8020B464(char*, int, int, int);
extern "C" void fn_800B1F78(char* p, int id, int b, int c) { if (id == 0xc0039) { fn_8023AF58(p, lbl_8035B774[0]); PORT_F(S32, p, 0x604) = 1; } fn_8020B464(p, id, b, c); }
