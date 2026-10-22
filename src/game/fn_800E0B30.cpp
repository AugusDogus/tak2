#include "port/types.h"
extern "C" void fn_800E144C(char*, F32*);
extern "C" void fn_800E0B30(char* p, F32* v) { if (v[0] < -PORT_F(F32, PORT_F(GP(char), p, 0x9a8), 0x24)) fn_800E144C(p, v); }
