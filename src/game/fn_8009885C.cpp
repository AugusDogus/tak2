#include "port/types.h"
extern "C" void* Memset(void*, int, unsigned long) asm("memset");
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_8009885C(char* p, int i) { char* r = fn_802AB650(p, i); if (!r) return; if (PORT_F(S32, r, 0x10) && PORT_F(GP(char), r, 0)) Memset(PORT_F(GP(char), r, 0), 0, PORT_F(S32, r, 8) << 2); PORT_F(S32, r, 4) = 0; if (r) { if (PORT_F(GP(char), r, 0)) delete PORT_F(GP(char), r, 0); delete r; } }
