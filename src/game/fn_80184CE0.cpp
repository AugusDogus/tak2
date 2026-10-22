#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct V { VS8(a) VS3(b) virtual int F(char*, V3*, int); };
extern "C" void fn_80184CE0(char* p) { V* o = PORT_F(GP(V), p, 0xbc); if (o) { V3 n; F32* s = (F32*)(p + 0xe4); n.y = -s[1]; n.x = -s[0]; n.z = -s[2]; PORT_F(S32, p, 0x880) = o->F(p + 0xd8, &n, PORT_F(S32, p, 0x138)); } if (PORT_F(U8, p, 0x44) & 8) PORT_F(S32, p, 0x880) = -1; }
