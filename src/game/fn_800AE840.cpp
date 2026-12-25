#include "port/types.h"
extern "C" void fn_80209BA4(char*);
extern "C" void Bone__UpdateTransform(char*);
extern "C" void fn_800AE22C(char*);
extern "C" void fn_800AE840(char* p) { if (PORT_F(S32, p, 0x4c8) < 0) { fn_80209BA4(p); Bone__UpdateTransform(PORT_F(GP(char), PORT_F(GP(char), p, 0x80), 0xc)); fn_800AE22C(p); } }
