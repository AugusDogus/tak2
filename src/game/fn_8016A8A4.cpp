// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
extern "C" int fn_802C1648(char*, F32*, Vec3f*);
extern "C" void fn_802C2FD8(char*, F32*, Vec3f*, U8*, U8*);
extern "C" void fn_80167064(char*, int, F32*, Vec3f*);
extern "C" void fn_8016A8A4(char* p, int k, char* s) { F32 a[4]; Vec3f n; U8 b0, b1; if (!fn_802C1648(s, a, &n)) return; fn_802C2FD8(s, a, &n, &b0, &b1); if (k == PORT_F(S32, s, 0x18)) fn_80167064(PORT_F(GP(char), p, 0xf0), b1, a, &n); else { Vec3f m(-n.x, -n.y, -n.z); fn_80167064(PORT_F(GP(char), p, 0xf0), b0, a, &m); } }
