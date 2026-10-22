#include "port/types.h"
extern "C" F32 lbl_8035F398[];
extern "C" void fn_80106A3C(char* p) { char* q = PORT_F(GP(char), p, 0x10); PORT_F(S32, p, 0x60) = 1; float k = lbl_8035F398[0]; float v = PORT_F(F32, q, 0x68); PORT_F(F32, p, 0x64) = k; PORT_F(F32, p, 0x68) = v; }
