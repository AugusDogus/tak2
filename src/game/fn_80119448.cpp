#include "port/types.h"
extern "C" void fn_802A4D0C(char*, int);
extern "C" void fn_80119448(char* p) { char* q = PORT_F(GP(char), p, 0x6748); if (q) fn_802A4D0C(q, 1); }
