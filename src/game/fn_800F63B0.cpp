#include "port/types.h"
extern "C" F32 lbl_8035ECB0[];
extern "C" F32 lbl_8035ECB4[];
extern "C" F32 lbl_8035ECB8[];
extern "C" const F32 lbl_80406F88;
extern "C" const F32 lbl_80406F68;
extern "C" const F32 lbl_80406F6C;
extern "C" const F32 lbl_80406F8C;
extern "C" void fn_800F63B0(char* p, float a, float b) { U32 f; if (a == lbl_8035ECB0[0]) { f = PORT_F(U32, p, 0x14); PORT_F(F32, p, 0xe0) = lbl_8035ECB0[0]; f &= ~0x200; } else { f = PORT_F(U32, p, 0x14); PORT_F(F32, p, 0xe0) = a * b + PORT_F(F32, p, 0xe0); f = (f | 0x200) & ~0x4000000; } PORT_F(U32, p, 0x14) = f; float d = PORT_F(F32, p, 0xe0) * lbl_80406F88; if (d > lbl_8035ECB4[0] || !(d >= lbl_8035ECB8[0])) d = lbl_8035ECB0[0]; while (d < -lbl_80406F68) d += lbl_80406F6C; while (d > lbl_80406F68) d -= lbl_80406F6C; PORT_F(F32, p, 0xe0) = d * lbl_80406F8C; }
// ppcdiff-run: PPC_ARGS=f1=0.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x43b40000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0xc3b40000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x42c80000
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0 PPC_POKE=a1+0xe0=0x45000000
