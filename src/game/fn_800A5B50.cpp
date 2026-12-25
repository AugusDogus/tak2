#include "port/types.h"
extern "C" void fn_800A3208(char*);
extern "C" void fn_80209BA4(char*);
extern "C" void Bone__UpdateTransform(char*);
extern "C" void fn_800A5B50(char* p) { if (PORT_F(S32, p, 0x768) < 0) { fn_800A3208(p); fn_80209BA4(p); Bone__UpdateTransform(PORT_F(GP(char), PORT_F(GP(char), p, 0x80), 0xc)); } }
