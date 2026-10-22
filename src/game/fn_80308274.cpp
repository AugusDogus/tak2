// ppcdiff-run: PPC_ARGS=a2=1,a3=1 PPC_POKE=a5+0=5,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000,a4+0xd0=0x3e800000,a1+0xac=0x81000000,0x8100002c=0x82000000,0x81000024=0,0x82000008=0x3e000000,a1+0x94=2
// ppcdiff-run: PPC_ARGS=a2=1,a3=1 PPC_POKE=a5+0=4,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000,a4+0xd0=0x3e800000,a1+0xac=0x81000000,0x8100002c=0x82000000,0x81000024=0,0x82000008=0x3e000000,a1+0x94=2
// ppcdiff-run: PPC_ARGS=a2=1,a3=1 PPC_POKE=a5+0=3,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000,a4+0xd0=0x3e800000,a1+0xac=0x81000000,0x8100002c=0x82000000,0x81000024=0,0x82000008=0x3e000000,a1+0x94=2
// ppcdiff-run: PPC_POKE=a5+0=3,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000
// ppcdiff-run: PPC_POKE=a5+0=4,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000
// ppcdiff-run: PPC_POKE=a5+0=5,a5+0x48=0,a5+0x4c=0x3f800000,a5+0x50=0x40000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" void fn_80308274(char* p, int x, int y, char* e, char* cfg, F32* out) { char* m = PORT_F(GP(char), p, 0xac); float v = PORT_F(F32, e, 0xd0) + PORT_F(F32, PORT_F(GP(char), m, 0x2c) + (x + y * PORT_F(S32, p, 0x94)) * PORT_F(S32, m, 0x24), 8); int k = PORT_F(S32, cfg, 0); float c, lo; if (k == 3) { lo = PORT_F(F32, cfg, 0x48); c = Clamp(v, lo, PORT_F(F32, cfg, 0x4c)); } else if (k == 4) { lo = PORT_F(F32, cfg, 0x48); c = Clamp(-v, lo, PORT_F(F32, cfg, 0x4c)); } else { lo = PORT_F(F32, cfg, 0x48); if (k == 5) c = Clamp(__builtin_fabsf(v), lo, PORT_F(F32, cfg, 0x4c)); } float r = (c - lo) * PORT_F(F32, cfg, 0x50); out[1] = r; out[0] = r; }
