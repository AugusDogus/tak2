#include "port/types.h"
extern "C" F32 lbl_80361990[];
extern "C" float fn_802AB6B8(char*, int);
extern "C" int fn_80119BE8(char*, int);
extern "C" void fn_80138B84(char* p, int i) { char* c = PORT_F(GP(char), p, 0x128); float b = PORT_F(F32, c, 0x30); float q = PORT_F(F32, c, 0x2c); float a = PORT_F(F32, c, 0x28); float v = fn_802AB6B8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), i); if (!(__builtin_fabsf(v) >= lbl_80361990[0])) PORT_F(F32, p, 0x28ec) = v; char* g = PORT_F(GP(char), p, 0); float r = q / a; float d = v - PORT_F(F32, p, 0x28ec); if (PORT_F(S32, g, 0x210) > 2) return; if (PORT_F(S32, p, 0x280c)) return; if (PORT_F(S32, p, 0x2810)) return; if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), g, 0x80), 0xf0), 0xa) != 0x300) return; if (!fn_80119BE8(PORT_F(GP(char), g, 0x330), 4)) return; if (d <= r) return; if (PORT_F(F32, p, 0x28ec) > q) return; F32* y = (F32*)(PORT_F(GP(char), p, 0) + 0x64); y[1] = y[1] + b; PORT_F(F32, p, 0x28ec) = v; }

// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92600000,0x92600210=0,0x9250280c=0,0x92502810=0,0x92600080=0x92700000,0x927000f0=0x92800000,0x92800008=0x300,0x92500128=0x92900000,0x92900028=0x3f800000,0x9290002c=0x40000000,0x92900030=0x3f000000,0x925028ec=0,0x92600068=0 PPC_RETF=fn_802AB6B8=5.0 PPC_RET=fn_80119BE8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500000=0x92600000,0x92600210=3
