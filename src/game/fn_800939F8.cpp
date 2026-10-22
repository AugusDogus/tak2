#include "port/types.h"
extern "C" char* fn_800863A8(char*, int);
extern "C" void fn_80084C54(char*);
extern "C" void fn_80084C18(char*);
extern "C" void fn_800939F8(char* p, int v) { PORT_F(S32, p, 0x780) = v; char* q = fn_800863A8(p + 0x5cc, 1); if (q) { if (v) fn_80084C54(q); else fn_80084C18(q); } }
