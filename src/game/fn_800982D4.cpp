#include "port/types.h"
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_802AB5A4(char*, int, float);
extern "C" void fn_800982D4(char* p, int i) { char* v = fn_802AB650(p, i); char* q = v + 0x64; fn_802AB5A4(p, i, PORT_F(F32, q, 8)); fn_802AB5A4(p, i, PORT_F(F32, q, 4)); fn_802AB5A4(p, i, PORT_F(F32, v, 0x64)); }
