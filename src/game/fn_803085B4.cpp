#include "port/types.h"
extern "C" void WaterMesh__SetCellImpulse(char* p, int x, int y, float v) { if (x < 0) return; if (x >= PORT_F(S32, p, 0x94)) return; if (y < 0) return; if (y >= PORT_F(S32, p, 0x98)) return; char* e = PORT_F(GP(char), p, 0x90) + (x + y * PORT_F(S32, p, 0x94)) * 0xe0; if (PORT_F(U32, e, 0x48) & 1) return; PORT_F(F32, e, 0xd0) = v; }
