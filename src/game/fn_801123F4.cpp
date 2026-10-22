#include "port/types.h"
#include "game/vtab.h"
struct P3 { S32 x, y, z; };
struct V { char pad[4]; VS8(a) virtual void F(); };
extern "C" void fn_8010FA04(char*);
extern "C" void fn_801123F4(char* p) { if (!PORT_F(S32, p, 0x368)) return; fn_8010FA04(p); PORT_F(F32, p, 0x370) = PORT_F(F32, p, 0x36c); PORT_F(P3, p, 0x374) = PORT_F(P3, p, 0x34); F32* d = (F32*)(p + 0x380); F32* s = (F32*)(p + 0x40); d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8]; PORT_F(P3, p, 0x3a4) = PORT_F(P3, p, 0x64); PORT_F(P3, p, 0x3b0) = PORT_F(P3, p, 0x70); PORT_F(GP(V), p, 0x408)->F(); }
