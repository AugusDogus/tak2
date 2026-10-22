#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_80239D48(char*);
extern "C" void fn_80239D10(char*);
extern "C" void fn_8009833C(char* p, int i) { int r = fn_802AB650(p, i); char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0xc8), 0xa0); if (q) { if (r) fn_80239D48(q); else fn_80239D10(q); } }
