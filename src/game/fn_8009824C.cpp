#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_8009824C(char* p, int i) { float z = fn_802AB6B8(p, i); float y = fn_802AB6B8(p, i); float x = fn_802AB6B8(p, i); char* d = fn_802AB650(p, i) + 0x64; PORT_F(F32, d, 0) = x; PORT_F(F32, d, 4) = y; PORT_F(F32, d, 8) = z; }
