#include "port/types.h"
extern "C" void fn_80092DFC(char*);
extern "C" void fn_800DF9F0(char* p) { fn_80092DFC(p); char* a = p + 0x13c; PORT_F(F32, a, 4) = PORT_F(F32, a, 4) * PORT_F(F32, PORT_F(GP(char), p, 0x9a8), 0x3c); char* b = p + 0x148; PORT_F(F32, b, 4) = PORT_F(F32, b, 4) * PORT_F(F32, PORT_F(GP(char), p, 0x9a8), 0x3c); }
